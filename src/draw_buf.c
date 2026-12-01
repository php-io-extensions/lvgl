#include "runtime.h"
#include "../stubs/lv_draw_buf_arginfo.h"

zend_class_entry *phplv_ce_lv_draw_buf_t;

PHPLV_HANDLE_METHODS(lv_draw_buf_t)

ZEND_FUNCTION(lv_draw_buf_create)
{
	zend_long w;
	zend_long h;
	zend_long cf;
	zend_long stride;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(w)
		Z_PARAM_LONG(h)
		Z_PARAM_LONG(cf)
		Z_PARAM_LONG(stride)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_draw_buf_create((uint32_t) w, (uint32_t) h, (lv_color_format_t) cf, (uint32_t) stride), phplv_ce_lv_draw_buf_t);
}

ZEND_FUNCTION(lv_draw_buf_dup)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	phplv_box(return_value, lv_draw_buf_dup(c_draw_buf), phplv_ce_lv_draw_buf_t);
}

ZEND_FUNCTION(lv_draw_buf_reshape)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zend_long cf;
	zend_long w;
	zend_long h;
	zend_long stride;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(cf)
		Z_PARAM_LONG(w)
		Z_PARAM_LONG(h)
		Z_PARAM_LONG(stride)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	phplv_box(return_value, lv_draw_buf_reshape(c_draw_buf, (lv_color_format_t) cf, (uint32_t) w, (uint32_t) h, (uint32_t) stride), phplv_ce_lv_draw_buf_t);
}

ZEND_FUNCTION(lv_draw_buf_clear)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zval *a = NULL;
	lv_area_t c_a;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(a, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	if (a != NULL && !phplv_area_in(a, &c_a)) {
		RETURN_THROWS();
	}
	lv_draw_buf_clear(c_draw_buf, a != NULL ? &c_a : NULL);
}

ZEND_FUNCTION(lv_draw_buf_copy)
{
	zval *dest = NULL;
	lv_draw_buf_t *c_dest = NULL;
	zval *dest_area = NULL;
	lv_area_t c_dest_area;
	zval *src = NULL;
	lv_draw_buf_t *c_src = NULL;
	zval *src_area = NULL;
	lv_area_t c_src_area;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dest, phplv_ce_lv_draw_buf_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(dest_area, phplv_ce_lv_area_t)
		Z_PARAM_OBJECT_OF_CLASS(src, phplv_ce_lv_draw_buf_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(src_area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_dest = phplv_handle_ptr(dest);
	if (dest_area != NULL && !phplv_area_in(dest_area, &c_dest_area)) {
		RETURN_THROWS();
	}
	c_src = phplv_handle_ptr(src);
	if (src_area != NULL && !phplv_area_in(src_area, &c_src_area)) {
		RETURN_THROWS();
	}
	lv_draw_buf_copy(c_dest, dest_area != NULL ? &c_dest_area : NULL, c_src, src_area != NULL ? &c_src_area : NULL);
}

ZEND_FUNCTION(lv_draw_buf_goto_xy)
{
	zval *buf = NULL;
	lv_draw_buf_t *c_buf = NULL;
	zend_long x;
	zend_long y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	c_buf = phplv_handle_ptr(buf);
	RETVAL_LONG((zend_long) (uintptr_t) lv_draw_buf_goto_xy(c_buf, (uint32_t) x, (uint32_t) y));
}

ZEND_FUNCTION(lv_draw_buf_is_position_valid)
{
	zval *buf = NULL;
	lv_draw_buf_t *c_buf = NULL;
	zend_long x;
	zend_long y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	c_buf = phplv_handle_ptr(buf);
	RETVAL_BOOL(lv_draw_buf_is_position_valid(c_buf, (uint32_t) x, (uint32_t) y));
}

ZEND_FUNCTION(lv_draw_buf_adjust_stride)
{
	zval *src = NULL;
	lv_draw_buf_t *c_src = NULL;
	zend_long stride;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(src, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(stride)
	ZEND_PARSE_PARAMETERS_END();

	c_src = phplv_handle_ptr(src);
	RETVAL_LONG((zend_long) lv_draw_buf_adjust_stride(c_src, (uint32_t) stride));
}

ZEND_FUNCTION(lv_draw_buf_premultiply)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	RETVAL_LONG((zend_long) lv_draw_buf_premultiply(c_draw_buf));
}

ZEND_FUNCTION(lv_draw_buf_has_flag)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zend_long flag;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(flag)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	RETVAL_BOOL(lv_draw_buf_has_flag(c_draw_buf, (lv_image_flags_t) flag));
}

ZEND_FUNCTION(lv_draw_buf_set_flag)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zend_long flag;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(flag)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	lv_draw_buf_set_flag(c_draw_buf, (lv_image_flags_t) flag);
}

ZEND_FUNCTION(lv_draw_buf_clear_flag)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zend_long flag;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(flag)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	lv_draw_buf_clear_flag(c_draw_buf, (lv_image_flags_t) flag);
}

ZEND_FUNCTION(lv_draw_buf_set_palette)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zend_long index;
	zval *color;
	lv_color32_t c_color;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_LONG(index)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	if (!phplv_color32_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_draw_buf_set_palette(c_draw_buf, (uint8_t) index, c_color);
}

ZEND_FUNCTION(lv_draw_buf_width_to_stride)
{
	zend_long w;
	zend_long cf;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(w)
		Z_PARAM_LONG(cf)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_draw_buf_width_to_stride((uint32_t) w, (lv_color_format_t) cf));
}

ZEND_FUNCTION(lv_draw_buf_align)
{
	zend_long buf;
	zend_long color_format;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(buf)
		Z_PARAM_LONG(color_format)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) (uintptr_t) lv_draw_buf_align((void *) (uintptr_t) buf, (lv_color_format_t) color_format));
}

ZEND_FUNCTION(lv_draw_buf_invalidate_cache)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zval *area = NULL;
	lv_area_t c_area;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	if (area != NULL && !phplv_area_in(area, &c_area)) {
		RETURN_THROWS();
	}
	lv_draw_buf_invalidate_cache(c_draw_buf, area != NULL ? &c_area : NULL);
}

ZEND_FUNCTION(lv_draw_buf_flush_cache)
{
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;
	zval *area = NULL;
	lv_area_t c_area;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_draw_buf = phplv_handle_ptr(draw_buf);
	if (area != NULL && !phplv_area_in(area, &c_area)) {
		RETURN_THROWS();
	}
	lv_draw_buf_flush_cache(c_draw_buf, area != NULL ? &c_area : NULL);
}

ZEND_FUNCTION(lv_draw_buf_init)
{
	zval *draw_buf;
	zend_long w, h, cf, stride, data, data_size;
	zval handle;
	lv_draw_buf_t *buf;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_ZVAL(draw_buf)
		Z_PARAM_LONG(w)
		Z_PARAM_LONG(h)
		Z_PARAM_LONG(cf)
		Z_PARAM_LONG(stride)
		Z_PARAM_LONG(data)
		Z_PARAM_LONG(data_size)
	ZEND_PARSE_PARAMETERS_END();

	buf = phplv_box_owned(&handle, sizeof(lv_draw_buf_t), phplv_ce_lv_draw_buf_t);
	RETVAL_LONG(lv_draw_buf_init(buf, (uint32_t) w, (uint32_t) h, (lv_color_format_t) cf, (uint32_t) stride,
		(void *) (uintptr_t) data, (uint32_t) data_size));
	ZEND_TRY_ASSIGN_REF_TMP(draw_buf, &handle);
}

ZEND_FUNCTION(lv_draw_buf_destroy)
{
	zval *draw_buf;
	lv_draw_buf_t *buf;
	bool allocated;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
	ZEND_PARSE_PARAMETERS_END();

	buf = phplv_handle_ptr(draw_buf);
	/* LVGL frees only a buffer it allocated, and leaves any other as it is. */
	allocated = lv_draw_buf_has_flag(buf, LV_IMAGE_FLAGS_ALLOCATED);
	lv_draw_buf_destroy(buf);
	if (allocated) {
		phplv_release(Z_OBJ_P(draw_buf));
	}
}

/* $data and $data_size: the struct's fields (lv_draw_buf.h, struct _lv_draw_buf_t), read from it each time; 0 for a
 * handle holding NULL, as pointer() answers. They are read through this handler and never cached, so a buffer LVGL
 * reshapes or frees is read as it is now. */
static zend_object_handlers phplv_draw_buf_handlers;
static zend_object *(*phplv_draw_buf_create_handle)(zend_class_entry *ce);

static zval *phplv_draw_buf_read_property(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	lv_draw_buf_t *buf = phplv_handle_from(obj)->ptr;

	if (zend_string_equals_literal(name, "data")) {
		ZVAL_LONG(rv, buf == NULL ? 0 : (zend_long) (uintptr_t) buf->data);
		return rv;
	}
	if (zend_string_equals_literal(name, "data_size")) {
		ZVAL_LONG(rv, buf == NULL ? 0 : (zend_long) buf->data_size);
		return rv;
	}
	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

static zend_object *phplv_draw_buf_create_object(zend_class_entry *ce)
{
	zend_object *obj = phplv_draw_buf_create_handle(ce);
	static bool ready = false;

	if (!ready) {
		memcpy(&phplv_draw_buf_handlers, obj->handlers, sizeof(zend_object_handlers));
		phplv_draw_buf_handlers.read_property = phplv_draw_buf_read_property;
		ready = true;
	}
	obj->handlers = &phplv_draw_buf_handlers;
	return obj;
}

void phplv_register_draw_buf(int module_number)
{
	phplv_ce_lv_draw_buf_t = register_class_lv_draw_buf_t();
	phplv_handle_setup(phplv_ce_lv_draw_buf_t);
	phplv_draw_buf_create_handle = phplv_ce_lv_draw_buf_t->create_object;
	phplv_ce_lv_draw_buf_t->create_object = phplv_draw_buf_create_object;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
