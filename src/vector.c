#include "draw_dsc.h"
#include "../stubs/lv_vector_arginfo.h"

zend_class_entry *phplv_ce_lv_fpoint_t;
zend_class_entry *phplv_ce_lv_grad_stop_t;
zend_class_entry *phplv_ce_lv_matrix_t;
zend_class_entry *phplv_ce_lv_vector_path_t;
zend_class_entry *phplv_ce_lv_draw_vector_dsc_t;

PHPLV_HANDLE_METHODS(lv_vector_path_t)
PHPLV_HANDLE_METHODS(lv_draw_vector_dsc_t)

static bool phplv_fpoint_in(zval *obj, lv_fpoint_t *out)
{
	double x, y;

	if (!phplv_prop_double(obj, "x", &x) || !phplv_prop_double(obj, "y", &y)) {
		return false;
	}
	out->x = (float) x;
	out->y = (float) y;
	return true;
}

static void phplv_fpoint_out(zval *obj, const lv_fpoint_t *in)
{
	phplv_set_double(obj, "x", in->x);
	phplv_set_double(obj, "y", in->y);
}

/* lv_matrix_t: the C struct inside the PHP object, zeroed by new. */
typedef struct {
	lv_matrix_t matrix;
	zend_object std;
} phplv_matrix;

static zend_object_handlers phplv_matrix_handlers;

static void phplv_matrix_sync(zend_object *obj);

static zend_object *phplv_matrix_create(zend_class_entry *ce)
{
	phplv_matrix *intern = zend_object_alloc(sizeof(phplv_matrix), ce);

	memset(&intern->matrix, 0, sizeof(intern->matrix));
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = &phplv_matrix_handlers;
	phplv_matrix_sync(&intern->std);
	return &intern->std;
}

static lv_matrix_t *phplv_matrix_ptr(zval *obj)
{
	return &((phplv_matrix *) ((char *) Z_OBJ_P(obj) - XtOffsetOf(phplv_matrix, std)))->matrix;
}

static lv_matrix_t *phplv_matrix_of(zend_object *obj)
{
	return &((phplv_matrix *) ((char *) obj - XtOffsetOf(phplv_matrix, std)))->matrix;
}

/* $m: the struct's field, m[3][3], as a list of nine floats in its own order. The struct is what LVGL reads;
 * the declared property is brought up to date from it whenever PHP looks at the object's properties. */
static void phplv_matrix_m_out(const lv_matrix_t *matrix, zval *out)
{
	array_init_size(out, 9);
	for (int i = 0; i < 9; i++) {
		add_next_index_double(out, matrix->m[i / 3][i % 3]);
	}
}

static void phplv_matrix_sync(zend_object *obj)
{
	zval m;
	zend_string *name = zend_string_init("m", 1, 0);

	phplv_matrix_m_out(phplv_matrix_of(obj), &m);
	zend_std_write_property(obj, name, &m, NULL);
	zval_ptr_dtor(&m);
	zend_string_release(name);
}

static zval *phplv_matrix_read_property(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	if (zend_string_equals_literal(name, "m")) {
		phplv_matrix_m_out(phplv_matrix_of(obj), rv);
		return rv;
	}
	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

/* An assigned list is copied as structs.md copies lists: the first nine values, each as a float, zero past
 * the list. The property's array type is PHP's own check. $m is written with no cache slot: a filled slot lets
 * the VM write the declared property directly on the next assignment and never reach this handler. */
static zval *phplv_matrix_write_property(zend_object *obj, zend_string *name, zval *value, void **cache_slot)
{
	if (!zend_string_equals_literal(name, "m")) {
		return zend_std_write_property(obj, name, value, cache_slot);
	}

	zval *written = zend_std_write_property(obj, name, value, NULL);

	if (!EG(exception) && Z_TYPE_P(value) == IS_ARRAY) {
		lv_matrix_t m;
		zval *item;
		uint32_t n = 0;

		memset(&m, 0, sizeof(m));
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(value), item) {
			if (n == 9) {
				break;
			}
			m.m[n / 3][n % 3] = (float) zval_get_double(item);
			n++;
		} ZEND_HASH_FOREACH_END();
		*phplv_matrix_of(obj) = m;
	}
	return written;
}

static zval *phplv_matrix_get_property_ptr_ptr(zend_object *obj, zend_string *name, int type, void **cache_slot)
{
	if (zend_string_equals_literal(name, "m")) {
		return NULL;
	}
	return zend_std_get_property_ptr_ptr(obj, name, type, cache_slot);
}

static HashTable *phplv_matrix_get_properties(zend_object *obj)
{
	phplv_matrix_sync(obj);
	return zend_std_get_properties(obj);
}

/* The stops LVGL reads, (uint16_t) count of them, from a list of lv_grad_stop_t into a zeroed C array the
 * caller frees: stops past the list are zero. NULL, with a TypeError, for an element of another class. */
static lv_grad_stop_t *phplv_grad_stops_in(HashTable *stops, zend_long count, uint32_t arg_num)
{
	uint16_t wanted = (uint16_t) count;
	lv_grad_stop_t *out = ecalloc((size_t) wanted + 1, sizeof(lv_grad_stop_t));
	zval *item, *color;
	zend_long opa, frac;
	uint32_t n = 0;

	ZEND_HASH_FOREACH_VAL(stops, item) {
		if (n == wanted) {
			break;
		}
		ZVAL_DEREF(item);
		if (Z_TYPE_P(item) != IS_OBJECT || Z_OBJCE_P(item) != phplv_ce_lv_grad_stop_t) {
			efree(out);
			zend_argument_type_error(arg_num, "must be a list of lv_grad_stop_t");
			return NULL;
		}
		if ((color = phplv_prop_object(item, "color", phplv_ce_lv_color_t)) == NULL
			|| !phplv_color_in(color, &out[n].color)
			|| !phplv_prop_long(item, "opa", &opa) || !phplv_prop_long(item, "frac", &frac)) {
			efree(out);
			return NULL;
		}
		out[n].opa = (lv_opa_t) opa;
		out[n].frac = (uint8_t) frac;
		n++;
	} ZEND_HASH_FOREACH_END();
	return out;
}

ZEND_FUNCTION(lv_matrix_identity)
{
	zval *matrix;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_matrix_identity(phplv_matrix_ptr(matrix));
}

ZEND_FUNCTION(lv_matrix_translate)
{
	zval *matrix;
	double tx;
	double ty;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_DOUBLE(tx)
		Z_PARAM_DOUBLE(ty)
	ZEND_PARSE_PARAMETERS_END();

	lv_matrix_translate(phplv_matrix_ptr(matrix), (float) tx, (float) ty);
}

ZEND_FUNCTION(lv_matrix_scale)
{
	zval *matrix;
	double scale_x;
	double scale_y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_DOUBLE(scale_x)
		Z_PARAM_DOUBLE(scale_y)
	ZEND_PARSE_PARAMETERS_END();

	lv_matrix_scale(phplv_matrix_ptr(matrix), (float) scale_x, (float) scale_y);
}

ZEND_FUNCTION(lv_matrix_rotate)
{
	zval *matrix;
	double degree;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_DOUBLE(degree)
	ZEND_PARSE_PARAMETERS_END();

	lv_matrix_rotate(phplv_matrix_ptr(matrix), (float) degree);
}

ZEND_FUNCTION(lv_matrix_skew)
{
	zval *matrix;
	double skew_x;
	double skew_y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_DOUBLE(skew_x)
		Z_PARAM_DOUBLE(skew_y)
	ZEND_PARSE_PARAMETERS_END();

	lv_matrix_skew(phplv_matrix_ptr(matrix), (float) skew_x, (float) skew_y);
}

ZEND_FUNCTION(lv_matrix_multiply)
{
	zval *matrix;
	zval *mul;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(mul, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_matrix_multiply(phplv_matrix_ptr(matrix), phplv_matrix_ptr(mul));
}

ZEND_FUNCTION(lv_matrix_inverse)
{
	zval *matrix;
	zval *m;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(m, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_BOOL(lv_matrix_inverse(phplv_matrix_ptr(matrix), phplv_matrix_ptr(m)));
}

ZEND_FUNCTION(lv_matrix_transform_precise_point)
{
	zval *matrix;
	zval *point;
	lv_point_precise_t c_point;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(point, phplv_ce_lv_point_precise_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_precise_in(point, &c_point)) {
		RETURN_THROWS();
	}
	{
		lv_point_precise_t r = lv_matrix_transform_precise_point(phplv_matrix_ptr(matrix), &c_point);

		phplv_point_precise_new(return_value, &r);
	}
}

ZEND_FUNCTION(lv_matrix_transform_area)
{
	zval *matrix;
	zval *area;
	lv_area_t c_area;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area, &c_area)) {
		RETURN_THROWS();
	}
	{
		lv_area_t r = lv_matrix_transform_area(phplv_matrix_ptr(matrix), &c_area);

		phplv_area_new(return_value, &r);
	}
}

ZEND_FUNCTION(lv_matrix_is_identity)
{
	zval *matrix;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_BOOL(lv_matrix_is_identity(phplv_matrix_ptr(matrix)));
}

ZEND_FUNCTION(lv_matrix_is_identity_or_translation)
{
	zval *matrix;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_BOOL(lv_matrix_is_identity_or_translation(phplv_matrix_ptr(matrix)));
}

ZEND_FUNCTION(lv_matrix_transpose)
{
	zval *src;
	zval *dst;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(src, phplv_ce_lv_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(dst, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_matrix_transpose(phplv_matrix_ptr(src), phplv_matrix_ptr(dst));
}

ZEND_FUNCTION(lv_matrix_transform_point)
{
	zval *matrix;
	zval *point;
	lv_fpoint_t c_point;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(point, phplv_ce_lv_fpoint_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_fpoint_in(point, &c_point)) {
		RETURN_THROWS();
	}
	lv_matrix_transform_point(phplv_matrix_ptr(matrix), &c_point);
	phplv_fpoint_out(point, &c_point);
}

ZEND_FUNCTION(lv_matrix_transform_path)
{
	zval *matrix;
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	lv_matrix_transform_path(phplv_matrix_ptr(matrix), c_path);
}

ZEND_FUNCTION(lv_vector_path_create)
{
	zend_long quality;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(quality)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_vector_path_create((lv_vector_path_quality_t) quality), phplv_ce_lv_vector_path_t);
}

ZEND_FUNCTION(lv_vector_path_copy)
{
	zval *target_path = NULL;
	lv_vector_path_t *c_target_path = NULL;
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(target_path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
	ZEND_PARSE_PARAMETERS_END();

	c_target_path = phplv_handle_ptr(target_path);
	c_path = phplv_handle_ptr(path);
	lv_vector_path_copy(c_target_path, c_path);
}

ZEND_FUNCTION(lv_vector_path_clear)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	lv_vector_path_clear(c_path);
}

ZEND_FUNCTION(lv_vector_path_move_to)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *p;
	lv_fpoint_t c_p;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(p, phplv_ce_lv_fpoint_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_fpoint_in(p, &c_p)) {
		RETURN_THROWS();
	}
	lv_vector_path_move_to(c_path, &c_p);
}

ZEND_FUNCTION(lv_vector_path_line_to)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *p;
	lv_fpoint_t c_p;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(p, phplv_ce_lv_fpoint_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_fpoint_in(p, &c_p)) {
		RETURN_THROWS();
	}
	lv_vector_path_line_to(c_path, &c_p);
}

ZEND_FUNCTION(lv_vector_path_quad_to)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *p1;
	lv_fpoint_t c_p1;
	zval *p2;
	lv_fpoint_t c_p2;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(p1, phplv_ce_lv_fpoint_t)
		Z_PARAM_OBJECT_OF_CLASS(p2, phplv_ce_lv_fpoint_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_fpoint_in(p1, &c_p1)) {
		RETURN_THROWS();
	}
	if (!phplv_fpoint_in(p2, &c_p2)) {
		RETURN_THROWS();
	}
	lv_vector_path_quad_to(c_path, &c_p1, &c_p2);
}

ZEND_FUNCTION(lv_vector_path_cubic_to)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *p1;
	lv_fpoint_t c_p1;
	zval *p2;
	lv_fpoint_t c_p2;
	zval *p3;
	lv_fpoint_t c_p3;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(p1, phplv_ce_lv_fpoint_t)
		Z_PARAM_OBJECT_OF_CLASS(p2, phplv_ce_lv_fpoint_t)
		Z_PARAM_OBJECT_OF_CLASS(p3, phplv_ce_lv_fpoint_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_fpoint_in(p1, &c_p1)) {
		RETURN_THROWS();
	}
	if (!phplv_fpoint_in(p2, &c_p2)) {
		RETURN_THROWS();
	}
	if (!phplv_fpoint_in(p3, &c_p3)) {
		RETURN_THROWS();
	}
	lv_vector_path_cubic_to(c_path, &c_p1, &c_p2, &c_p3);
}

ZEND_FUNCTION(lv_vector_path_arc_to)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	double radius_x;
	double radius_y;
	double rotate_angle;
	bool large_arc;
	bool clockwise;
	zval *p;
	lv_fpoint_t c_p;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_DOUBLE(radius_x)
		Z_PARAM_DOUBLE(radius_y)
		Z_PARAM_DOUBLE(rotate_angle)
		Z_PARAM_BOOL(large_arc)
		Z_PARAM_BOOL(clockwise)
		Z_PARAM_OBJECT_OF_CLASS(p, phplv_ce_lv_fpoint_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_fpoint_in(p, &c_p)) {
		RETURN_THROWS();
	}
	lv_vector_path_arc_to(c_path, (float) radius_x, (float) radius_y, (float) rotate_angle, large_arc, clockwise, &c_p);
}

ZEND_FUNCTION(lv_vector_path_close)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	lv_vector_path_close(c_path);
}

ZEND_FUNCTION(lv_vector_path_get_bounding)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *area;
	lv_area_t c_area;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_area_in(area, &c_area)) {
		RETURN_THROWS();
	}
	lv_vector_path_get_bounding(c_path, &c_area);
	phplv_area_out(area, &c_area);
}

ZEND_FUNCTION(lv_vector_path_append_rectangle)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	double x;
	double y;
	double w;
	double h;
	double rx;
	double ry;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
		Z_PARAM_DOUBLE(w)
		Z_PARAM_DOUBLE(h)
		Z_PARAM_DOUBLE(rx)
		Z_PARAM_DOUBLE(ry)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	lv_vector_path_append_rectangle(c_path, (float) x, (float) y, (float) w, (float) h, (float) rx, (float) ry);
}

ZEND_FUNCTION(lv_vector_path_append_rect)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *rect;
	lv_area_t c_rect;
	double rx;
	double ry;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(rect, phplv_ce_lv_area_t)
		Z_PARAM_DOUBLE(rx)
		Z_PARAM_DOUBLE(ry)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_area_in(rect, &c_rect)) {
		RETURN_THROWS();
	}
	lv_vector_path_append_rect(c_path, &c_rect, (float) rx, (float) ry);
}

ZEND_FUNCTION(lv_vector_path_append_circle)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *c;
	lv_fpoint_t c_c;
	double rx;
	double ry;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_fpoint_t)
		Z_PARAM_DOUBLE(rx)
		Z_PARAM_DOUBLE(ry)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_fpoint_in(c, &c_c)) {
		RETURN_THROWS();
	}
	lv_vector_path_append_circle(c_path, &c_c, (float) rx, (float) ry);
}

ZEND_FUNCTION(lv_vector_path_append_arc)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *c;
	lv_fpoint_t c_c;
	double radius;
	double start_angle;
	double sweep;
	bool pie;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_fpoint_t)
		Z_PARAM_DOUBLE(radius)
		Z_PARAM_DOUBLE(start_angle)
		Z_PARAM_DOUBLE(sweep)
		Z_PARAM_BOOL(pie)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	if (!phplv_fpoint_in(c, &c_c)) {
		RETURN_THROWS();
	}
	lv_vector_path_append_arc(c_path, &c_c, (float) radius, (float) start_angle, (float) sweep, pie);
}

ZEND_FUNCTION(lv_vector_path_append_path)
{
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;
	zval *subpath = NULL;
	lv_vector_path_t *c_subpath = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
		Z_PARAM_OBJECT_OF_CLASS(subpath, phplv_ce_lv_vector_path_t)
	ZEND_PARSE_PARAMETERS_END();

	c_path = phplv_handle_ptr(path);
	c_subpath = phplv_handle_ptr(subpath);
	lv_vector_path_append_path(c_path, c_subpath);
}

ZEND_FUNCTION(lv_draw_vector_dsc_create)
{
	zval *layer = NULL;
	lv_layer_t *c_layer = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
	ZEND_PARSE_PARAMETERS_END();

	c_layer = phplv_handle_ptr(layer);
	phplv_box(return_value, lv_draw_vector_dsc_create(c_layer), phplv_ce_lv_draw_vector_dsc_t);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_color32)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *color;
	lv_color32_t c_color;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	if (!phplv_color32_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_set_fill_color32(c_dsc, c_color);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_color)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *color;
	lv_color_t c_color;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_set_fill_color(c_dsc, c_color);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_opa)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long opa;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(opa)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_fill_opa(c_dsc, (lv_opa_t) opa);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_linear_gradient)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double x1;
	double y1;
	double x2;
	double y2;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(x1)
		Z_PARAM_DOUBLE(y1)
		Z_PARAM_DOUBLE(x2)
		Z_PARAM_DOUBLE(y2)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_fill_linear_gradient(c_dsc, (float) x1, (float) y1, (float) x2, (float) y2);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_radial_gradient)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double cx;
	double cy;
	double radius;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(cx)
		Z_PARAM_DOUBLE(cy)
		Z_PARAM_DOUBLE(radius)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_fill_radial_gradient(c_dsc, (float) cx, (float) cy, (float) radius);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_gradient_spread)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long spread;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(spread)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_fill_gradient_spread(c_dsc, (lv_vector_gradient_spread_t) spread);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_transform)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_fill_transform(c_dsc, phplv_matrix_ptr(matrix));
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_color32)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *color;
	lv_color32_t c_color;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	if (!phplv_color32_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_set_stroke_color32(c_dsc, c_color);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_color)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *color;
	lv_color_t c_color;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_set_stroke_color(c_dsc, c_color);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_opa)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long opa;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(opa)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_opa(c_dsc, (lv_opa_t) opa);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_linear_gradient)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double x1;
	double y1;
	double x2;
	double y2;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(x1)
		Z_PARAM_DOUBLE(y1)
		Z_PARAM_DOUBLE(x2)
		Z_PARAM_DOUBLE(y2)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_linear_gradient(c_dsc, (float) x1, (float) y1, (float) x2, (float) y2);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_radial_gradient)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double cx;
	double cy;
	double radius;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(cx)
		Z_PARAM_DOUBLE(cy)
		Z_PARAM_DOUBLE(radius)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_radial_gradient(c_dsc, (float) cx, (float) cy, (float) radius);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_gradient_spread)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long spread;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(spread)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_gradient_spread(c_dsc, (lv_vector_gradient_spread_t) spread);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_transform)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_transform(c_dsc, phplv_matrix_ptr(matrix));
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_transform)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *matrix;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(matrix, phplv_ce_lv_matrix_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_transform(c_dsc, phplv_matrix_ptr(matrix));
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_blend_mode)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long blend;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(blend)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_blend_mode(c_dsc, (lv_vector_blend_t) blend);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_rule)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long rule;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(rule)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_fill_rule(c_dsc, (lv_vector_fill_t) rule);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_units)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long units;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(units)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_fill_units(c_dsc, (lv_vector_fill_units_t) units);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_width)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double width;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(width)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_width(c_dsc, (float) width);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_cap)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long cap;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(cap)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_cap(c_dsc, (lv_vector_stroke_cap_t) cap);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_join)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long join;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(join)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_join(c_dsc, (lv_vector_stroke_join_t) join);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_miter_limit)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zend_long miter_limit;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_LONG(miter_limit)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_set_stroke_miter_limit(c_dsc, (uint16_t) miter_limit);
}

ZEND_FUNCTION(lv_draw_vector_dsc_identity)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_identity(c_dsc);
}

ZEND_FUNCTION(lv_draw_vector_dsc_scale)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double scale_x;
	double scale_y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(scale_x)
		Z_PARAM_DOUBLE(scale_y)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_scale(c_dsc, (float) scale_x, (float) scale_y);
}

ZEND_FUNCTION(lv_draw_vector_dsc_rotate)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double degree;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(degree)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_rotate(c_dsc, (float) degree);
}

ZEND_FUNCTION(lv_draw_vector_dsc_translate)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double tx;
	double ty;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(tx)
		Z_PARAM_DOUBLE(ty)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_translate(c_dsc, (float) tx, (float) ty);
}

ZEND_FUNCTION(lv_draw_vector_dsc_skew)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	double skew_x;
	double skew_y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_DOUBLE(skew_x)
		Z_PARAM_DOUBLE(skew_y)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_skew(c_dsc, (float) skew_x, (float) skew_y);
}

ZEND_FUNCTION(lv_draw_vector_dsc_add_path)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *path = NULL;
	lv_vector_path_t *c_path = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	c_path = phplv_handle_ptr(path);
	lv_draw_vector_dsc_add_path(c_dsc, c_path);
}

ZEND_FUNCTION(lv_draw_vector_dsc_clear_area)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;
	zval *rect;
	lv_area_t c_rect;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(rect, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	if (!phplv_area_in(rect, &c_rect)) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_clear_area(c_dsc, &c_rect);
}

ZEND_FUNCTION(lv_draw_vector)
{
	zval *dsc = NULL;
	lv_draw_vector_dsc_t *c_dsc = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dsc = phplv_handle_ptr(dsc);
	PHPLV_THORVG_LOCK();
	lv_draw_vector(c_dsc);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_vector_path_delete)
{
	zval *path;
	lv_vector_path_t *p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(path, phplv_ce_lv_vector_path_t)
	ZEND_PARSE_PARAMETERS_END();

	p = phplv_handle_ptr(path);
	lv_vector_path_delete(p);
	phplv_release(Z_OBJ_P(path));
}

ZEND_FUNCTION(lv_draw_vector_dsc_delete)
{
	zval *dsc;
	lv_draw_vector_dsc_t *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(dsc);
	lv_draw_vector_dsc_delete(d);
	phplv_release(Z_OBJ_P(dsc));
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_image)
{
	zval *dsc, *img_dsc;
	lv_draw_vector_dsc_t *d;
	lv_draw_image_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(img_dsc, phplv_ce_lv_draw_image_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(dsc);
	lv_draw_image_dsc_init(&c);
	if (!phplv_draw_image_dsc_in(img_dsc, &c)) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_set_fill_image(d, &c);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_gradient_color_stops)
{
	zval *dsc;
	HashTable *stops;
	zend_long count;
	lv_draw_vector_dsc_t *d;
	lv_grad_stop_t *c;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_ARRAY_HT(stops)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(dsc);
	if ((c = phplv_grad_stops_in(stops, count, 2)) == NULL) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_set_fill_gradient_color_stops(d, c, (uint16_t) count);
	efree(c);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_gradient_color_stops)
{
	zval *dsc;
	HashTable *stops;
	zend_long count;
	lv_draw_vector_dsc_t *d;
	lv_grad_stop_t *c;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_ARRAY_HT(stops)
		Z_PARAM_LONG(count)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(dsc);
	if ((c = phplv_grad_stops_in(stops, count, 2)) == NULL) {
		RETURN_THROWS();
	}
	lv_draw_vector_dsc_set_stroke_gradient_color_stops(d, c, (uint16_t) count);
	efree(c);
}

ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_dash)
{
	zval *dsc, *item;
	HashTable *dash_pattern = NULL;
	zend_long dash_count;
	lv_draw_vector_dsc_t *d;
	float *c = NULL;
	uint32_t n = 0;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_vector_dsc_t)
		Z_PARAM_ARRAY_HT_OR_NULL(dash_pattern)
		Z_PARAM_LONG(dash_count)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(dsc);
	/* LVGL copies (uint16_t) dash_count floats from the pattern, zero past the list here; a NULL pattern
	 * clears the dash and reads nothing. */
	if (dash_pattern != NULL) {
		c = ecalloc((size_t) (uint16_t) dash_count + 1, sizeof(float));
		ZEND_HASH_FOREACH_VAL(dash_pattern, item) {
			if (n == (uint16_t) dash_count) {
				break;
			}
			c[n++] = (float) zval_get_double(item);
		} ZEND_HASH_FOREACH_END();
	}
	lv_draw_vector_dsc_set_stroke_dash(d, c, (uint16_t) dash_count);
	if (c != NULL) {
		efree(c);
	}
}

void phplv_register_vector(int module_number)
{
	phplv_ce_lv_fpoint_t = register_class_lv_fpoint_t();
	phplv_struct_setup(phplv_ce_lv_fpoint_t);
	phplv_ce_lv_grad_stop_t = register_class_lv_grad_stop_t();
	phplv_struct_setup(phplv_ce_lv_grad_stop_t);
	phplv_ce_lv_matrix_t = register_class_lv_matrix_t();
	memcpy(&phplv_matrix_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	phplv_matrix_handlers.offset = XtOffsetOf(phplv_matrix, std);
	phplv_matrix_handlers.clone_obj = NULL;
	phplv_matrix_handlers.read_property = phplv_matrix_read_property;
	phplv_matrix_handlers.write_property = phplv_matrix_write_property;
	phplv_matrix_handlers.get_property_ptr_ptr = phplv_matrix_get_property_ptr_ptr;
	phplv_matrix_handlers.get_properties = phplv_matrix_get_properties;
	phplv_ce_lv_matrix_t->create_object = phplv_matrix_create;
	phplv_ce_lv_matrix_t->default_object_handlers = &phplv_matrix_handlers;
	phplv_ce_lv_matrix_t->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
	phplv_ce_lv_vector_path_t = register_class_lv_vector_path_t();
	phplv_handle_setup(phplv_ce_lv_vector_path_t);
	phplv_ce_lv_draw_vector_dsc_t = register_class_lv_draw_vector_dsc_t();
	phplv_handle_setup(phplv_ce_lv_draw_vector_dsc_t);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

/*
 * Binding addition: a path's segments, read from memory at two addresses, appended to an lv_vector_path_t
 * by LVGL's own move, line, quad, cubic and close calls in one PHP call. $kinds holds one byte a segment
 * (M, L, Q, C or Z); $numbers holds the doubles they take (2, 2, 4, 6, 0), at most $count. Everything is
 * checked before the path is touched: a refused call leaves it as it was. The addresses and sizes are the
 * caller's word, as for every buffer this extension takes; the helper reads $segments bytes and no more
 * than $count doubles from them.
 */
ZEND_FUNCTION(lv_vector_path_append_segments)
{
	zval *path_zv;
	zend_long l_kinds, l_segments, l_numbers, l_count;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(path_zv, phplv_ce_lv_vector_path_t)
		Z_PARAM_LONG(l_kinds)
		Z_PARAM_LONG(l_segments)
		Z_PARAM_LONG(l_numbers)
		Z_PARAM_LONG(l_count)
	ZEND_PARSE_PARAMETERS_END();

	lv_vector_path_t *path = phplv_handle_ptr(path_zv);
	const unsigned char *kinds = (const unsigned char *) (uintptr_t) l_kinds;
	const double *numbers = (const double *) (uintptr_t) l_numbers;
	size_t segments = (size_t) l_segments, count = (size_t) l_count, used = 0;

	/* First pass: every segment a known kind whose numbers fall within the $count given. */
	for (size_t i = 0; i < segments; i++) {
		size_t takes;
		switch (kinds[i]) {
			case 'M': case 'L': takes = 2; break;
			case 'Q': takes = 4; break;
			case 'C': takes = 6; break;
			case 'Z': takes = 0; break;
			default: takes = SIZE_MAX; break;
		}
		if (takes > count - used && !PHPLV_PROBE_OFF("lvgl-path-memory")) {
			zend_argument_value_error(5, "must hold the numbers the kinds M, L, Q, C and Z take: segment %zu, byte %u, does not fit in the %zu given", i, (unsigned) kinds[i], count); /* binding:lvgl-path-memory */
			RETURN_THROWS();
		}
		if (takes == SIZE_MAX) {
			takes = 0;
		}
		used += takes;
	}
	/* Second pass: LVGL's own calls, one a segment, in C. */
	used = 0;
	for (size_t i = 0; i < segments; i++) {
		lv_fpoint_t a, b, c;
		const double *n = numbers + used;
		switch (kinds[i]) {
			case 'M':
				a.x = (float) n[0]; a.y = (float) n[1];
				lv_vector_path_move_to(path, &a);
				used += 2;
				break;
			case 'L':
				a.x = (float) n[0]; a.y = (float) n[1];
				lv_vector_path_line_to(path, &a);
				used += 2;
				break;
			case 'Q':
				a.x = (float) n[0]; a.y = (float) n[1]; b.x = (float) n[2]; b.y = (float) n[3];
				lv_vector_path_quad_to(path, &a, &b);
				used += 4;
				break;
			case 'C':
				a.x = (float) n[0]; a.y = (float) n[1]; b.x = (float) n[2]; b.y = (float) n[3];
				c.x = (float) n[4]; c.y = (float) n[5];
				lv_vector_path_cubic_to(path, &a, &b, &c);
				used += 6;
				break;
			case 'Z':
				lv_vector_path_close(path);
				break;
			default:
				used += 6;
				break;
		}
	}
}
