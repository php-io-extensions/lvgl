#include "runtime.h"
#include "../stubs/lv_area_arginfo.h"

zend_class_entry *phplv_ce_lv_area_t;
zend_class_entry *phplv_ce_lv_point_t;
zend_class_entry *phplv_ce_lv_point_precise_t;

bool phplv_area_in(zval *obj, lv_area_t *out)
{
	zend_long x1, y1, x2, y2;

	if (!phplv_prop_long(obj, "x1", &x1) || !phplv_prop_long(obj, "y1", &y1)
		|| !phplv_prop_long(obj, "x2", &x2) || !phplv_prop_long(obj, "y2", &y2)) {
		return false;
	}
	out->x1 = (int32_t) x1;
	out->y1 = (int32_t) y1;
	out->x2 = (int32_t) x2;
	out->y2 = (int32_t) y2;
	return true;
}

void phplv_area_out(zval *obj, const lv_area_t *in)
{
	phplv_set_long(obj, "x1", in->x1);
	phplv_set_long(obj, "y1", in->y1);
	phplv_set_long(obj, "x2", in->x2);
	phplv_set_long(obj, "y2", in->y2);
}

void phplv_area_new(zval *rv, const lv_area_t *in)
{
	object_init_ex(rv, phplv_ce_lv_area_t);
	phplv_area_out(rv, in);
}

bool phplv_point_in(zval *obj, lv_point_t *out)
{
	zend_long x, y;

	if (!phplv_prop_long(obj, "x", &x) || !phplv_prop_long(obj, "y", &y)) {
		return false;
	}
	out->x = (int32_t) x;
	out->y = (int32_t) y;
	return true;
}

void phplv_point_out(zval *obj, const lv_point_t *in)
{
	phplv_set_long(obj, "x", in->x);
	phplv_set_long(obj, "y", in->y);
}

void phplv_point_new(zval *rv, const lv_point_t *in)
{
	object_init_ex(rv, phplv_ce_lv_point_t);
	phplv_point_out(rv, in);
}

bool phplv_point_precise_in(zval *obj, lv_point_precise_t *out)
{
	double x, y;

	if (!phplv_prop_double(obj, "x", &x) || !phplv_prop_double(obj, "y", &y)) {
		return false;
	}
	out->x = (lv_value_precise_t) x;
	out->y = (lv_value_precise_t) y;
	return true;
}

void phplv_point_precise_out(zval *obj, const lv_point_precise_t *in)
{
	phplv_set_double(obj, "x", in->x);
	phplv_set_double(obj, "y", in->y);
}

void phplv_point_precise_new(zval *rv, const lv_point_precise_t *in)
{
	object_init_ex(rv, phplv_ce_lv_point_precise_t);
	phplv_point_precise_out(rv, in);
}

ZEND_FUNCTION(lv_area_set)
{
	zval *area_p;
	lv_area_t c_area_p;
	zend_long x1;
	zend_long y1;
	zend_long x2;
	zend_long y2;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(area_p, phplv_ce_lv_area_t)
		Z_PARAM_LONG(x1)
		Z_PARAM_LONG(y1)
		Z_PARAM_LONG(x2)
		Z_PARAM_LONG(y2)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area_p, &c_area_p)) {
		RETURN_THROWS();
	}
	lv_area_set(&c_area_p, (int32_t) x1, (int32_t) y1, (int32_t) x2, (int32_t) y2);
	phplv_area_out(area_p, &c_area_p);
}

ZEND_FUNCTION(lv_area_get_width)
{
	zval *area_p;
	lv_area_t c_area_p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(area_p, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area_p, &c_area_p)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_area_get_width(&c_area_p));
}

ZEND_FUNCTION(lv_area_get_height)
{
	zval *area_p;
	lv_area_t c_area_p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(area_p, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area_p, &c_area_p)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_area_get_height(&c_area_p));
}

ZEND_FUNCTION(lv_area_set_width)
{
	zval *area_p;
	lv_area_t c_area_p;
	zend_long w;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(area_p, phplv_ce_lv_area_t)
		Z_PARAM_LONG(w)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area_p, &c_area_p)) {
		RETURN_THROWS();
	}
	lv_area_set_width(&c_area_p, (int32_t) w);
	phplv_area_out(area_p, &c_area_p);
}

ZEND_FUNCTION(lv_area_set_height)
{
	zval *area_p;
	lv_area_t c_area_p;
	zend_long h;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(area_p, phplv_ce_lv_area_t)
		Z_PARAM_LONG(h)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area_p, &c_area_p)) {
		RETURN_THROWS();
	}
	lv_area_set_height(&c_area_p, (int32_t) h);
	phplv_area_out(area_p, &c_area_p);
}

ZEND_FUNCTION(lv_area_get_size)
{
	zval *area_p;
	lv_area_t c_area_p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(area_p, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area_p, &c_area_p)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_area_get_size(&c_area_p));
}

ZEND_FUNCTION(lv_area_increase)
{
	zval *area;
	lv_area_t c_area;
	zend_long w_extra;
	zend_long h_extra;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
		Z_PARAM_LONG(w_extra)
		Z_PARAM_LONG(h_extra)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area, &c_area)) {
		RETURN_THROWS();
	}
	lv_area_increase(&c_area, (int32_t) w_extra, (int32_t) h_extra);
	phplv_area_out(area, &c_area);
}

ZEND_FUNCTION(lv_area_move)
{
	zval *area;
	lv_area_t c_area;
	zend_long x_ofs;
	zend_long y_ofs;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
		Z_PARAM_LONG(x_ofs)
		Z_PARAM_LONG(y_ofs)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(area, &c_area)) {
		RETURN_THROWS();
	}
	lv_area_move(&c_area, (int32_t) x_ofs, (int32_t) y_ofs);
	phplv_area_out(area, &c_area);
}

ZEND_FUNCTION(lv_area_align)
{
	zval *base;
	lv_area_t c_base;
	zval *to_align;
	lv_area_t c_to_align;
	zend_long align;
	zend_long ofs_x;
	zend_long ofs_y;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(base, phplv_ce_lv_area_t)
		Z_PARAM_OBJECT_OF_CLASS(to_align, phplv_ce_lv_area_t)
		Z_PARAM_LONG(align)
		Z_PARAM_LONG(ofs_x)
		Z_PARAM_LONG(ofs_y)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(base, &c_base)) {
		RETURN_THROWS();
	}
	if (!phplv_area_in(to_align, &c_to_align)) {
		RETURN_THROWS();
	}
	lv_area_align(&c_base, &c_to_align, (lv_align_t) align, (int32_t) ofs_x, (int32_t) ofs_y);
	phplv_area_out(to_align, &c_to_align);
}

ZEND_FUNCTION(lv_point_transform)
{
	zval *point;
	lv_point_t c_point;
	zend_long angle;
	zend_long scale_x;
	zend_long scale_y;
	zval *pivot;
	lv_point_t c_pivot;
	bool zoom_first;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(point, phplv_ce_lv_point_t)
		Z_PARAM_LONG(angle)
		Z_PARAM_LONG(scale_x)
		Z_PARAM_LONG(scale_y)
		Z_PARAM_OBJECT_OF_CLASS(pivot, phplv_ce_lv_point_t)
		Z_PARAM_BOOL(zoom_first)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_in(point, &c_point)) {
		RETURN_THROWS();
	}
	if (!phplv_point_in(pivot, &c_pivot)) {
		RETURN_THROWS();
	}
	lv_point_transform(&c_point, (int32_t) angle, (int32_t) scale_x, (int32_t) scale_y, &c_pivot, zoom_first);
	phplv_point_out(point, &c_point);
}

ZEND_FUNCTION(lv_point_from_precise)
{
	zval *p;
	lv_point_precise_t c_p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(p, phplv_ce_lv_point_precise_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_precise_in(p, &c_p)) {
		RETURN_THROWS();
	}
	{
		lv_point_t r = lv_point_from_precise(&c_p);

		phplv_point_new(return_value, &r);
	}
}

ZEND_FUNCTION(lv_point_to_precise)
{
	zval *p;
	lv_point_t c_p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(p, phplv_ce_lv_point_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_in(p, &c_p)) {
		RETURN_THROWS();
	}
	{
		lv_point_precise_t r = lv_point_to_precise(&c_p);

		phplv_point_precise_new(return_value, &r);
	}
}

ZEND_FUNCTION(lv_point_set)
{
	zval *p;
	lv_point_t c_p;
	zend_long x;
	zend_long y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phplv_ce_lv_point_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_in(p, &c_p)) {
		RETURN_THROWS();
	}
	lv_point_set(&c_p, (int32_t) x, (int32_t) y);
	phplv_point_out(p, &c_p);
}

ZEND_FUNCTION(lv_point_precise_set)
{
	zval *p;
	lv_point_precise_t c_p;
	double x, y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(p, phplv_ce_lv_point_precise_t)
		Z_PARAM_DOUBLE(x)
		Z_PARAM_DOUBLE(y)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_precise_in(p, &c_p)) {
		RETURN_THROWS();
	}
	lv_point_precise_set(&c_p, (lv_value_precise_t) x, (lv_value_precise_t) y);
	phplv_point_precise_out(p, &c_p);
}

ZEND_FUNCTION(lv_point_swap)
{
	zval *p1;
	lv_point_t c_p1;
	zval *p2;
	lv_point_t c_p2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(p1, phplv_ce_lv_point_t)
		Z_PARAM_OBJECT_OF_CLASS(p2, phplv_ce_lv_point_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_in(p1, &c_p1)) {
		RETURN_THROWS();
	}
	if (!phplv_point_in(p2, &c_p2)) {
		RETURN_THROWS();
	}
	lv_point_swap(&c_p1, &c_p2);
	phplv_point_out(p1, &c_p1);
	phplv_point_out(p2, &c_p2);
}

ZEND_FUNCTION(lv_point_precise_swap)
{
	zval *p1;
	lv_point_precise_t c_p1;
	zval *p2;
	lv_point_precise_t c_p2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(p1, phplv_ce_lv_point_precise_t)
		Z_PARAM_OBJECT_OF_CLASS(p2, phplv_ce_lv_point_precise_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_precise_in(p1, &c_p1)) {
		RETURN_THROWS();
	}
	if (!phplv_point_precise_in(p2, &c_p2)) {
		RETURN_THROWS();
	}
	lv_point_precise_swap(&c_p1, &c_p2);
	phplv_point_precise_out(p1, &c_p1);
	phplv_point_precise_out(p2, &c_p2);
}

ZEND_FUNCTION(lv_pct)
{
	zend_long x;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(x)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_pct((int32_t) x));
}

ZEND_FUNCTION(lv_pct_to_px)
{
	zend_long v;
	zend_long base;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(v)
		Z_PARAM_LONG(base)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_pct_to_px((int32_t) v, (int32_t) base));
}

ZEND_FUNCTION(lv_area_copy)
{
	zval *dest, *src;
	lv_area_t d, s;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dest, phplv_ce_lv_area_t)
		Z_PARAM_OBJECT_OF_CLASS(src, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_area_in(src, &s)) {
		RETURN_THROWS();
	}
	lv_area_copy(&d, &s);
	phplv_area_out(dest, &d);
}

ZEND_FUNCTION(lv_point_array_transform)
{
	HashTable *points;
	zend_long count, angle, scale_x, scale_y;
	zval *pivot, *item;
	bool zoom_first;
	lv_point_t piv, *c;
	uint32_t n = 0;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_ARRAY_HT(points)
		Z_PARAM_LONG(count)
		Z_PARAM_LONG(angle)
		Z_PARAM_LONG(scale_x)
		Z_PARAM_LONG(scale_y)
		Z_PARAM_OBJECT_OF_CLASS(pivot, phplv_ce_lv_point_t)
		Z_PARAM_BOOL(zoom_first)
	ZEND_PARSE_PARAMETERS_END();

	/* LVGL reads and writes count points as a size_t: a negative count is a size LVGL runs off the end of any
	 * copy with. A count past the list reads zero points from the copy and writes back the list's own. */
	if (!PHPLV_PROBE_OFF("lvgl-point-count") && count < 0) {
		zend_argument_value_error(2, "must be greater than or equal to 0"); /* binding:lvgl-point-count */
		RETURN_THROWS();
	}
	if (!phplv_point_in(pivot, &piv)) {
		RETURN_THROWS();
	}
	c = safe_emalloc((size_t) count + 1, sizeof(lv_point_t), 0);
	memset(c, 0, ((size_t) count + 1) * sizeof(lv_point_t));
	ZEND_HASH_FOREACH_VAL(points, item) {
		if ((zend_long) n == count) {
			break;
		}
		ZVAL_DEREF(item);
		if (Z_TYPE_P(item) != IS_OBJECT || Z_OBJCE_P(item) != phplv_ce_lv_point_t) {
			efree(c);
			zend_argument_type_error(1, "must be a list of lv_point_t");
			RETURN_THROWS();
		}
		if (!phplv_point_in(item, &c[n])) {
			efree(c);
			RETURN_THROWS();
		}
		n++;
	} ZEND_HASH_FOREACH_END();
	lv_point_array_transform(c, (size_t) count, (int32_t) angle, (int32_t) scale_x, (int32_t) scale_y, &piv, zoom_first);
	n = 0;
	ZEND_HASH_FOREACH_VAL(points, item) {
		if ((zend_long) n == count) {
			break;
		}
		ZVAL_DEREF(item);
		phplv_point_out(item, &c[n++]);
	} ZEND_HASH_FOREACH_END();
	efree(c);
}

void phplv_register_area(int module_number)
{
	phplv_ce_lv_area_t = register_class_lv_area_t();
	phplv_struct_setup(phplv_ce_lv_area_t);
	phplv_ce_lv_point_t = register_class_lv_point_t();
	phplv_struct_setup(phplv_ce_lv_point_t);
	phplv_ce_lv_point_precise_t = register_class_lv_point_precise_t();
	phplv_struct_setup(phplv_ce_lv_point_precise_t);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
