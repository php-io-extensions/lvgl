#include "runtime.h"
#include "../stubs/lv_canvas_arginfo.h"

ZEND_FUNCTION(lv_canvas_create)
{
	zval *parent = NULL;
	lv_obj_t *c_parent = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(parent, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	if (parent != NULL) {
		c_parent = phplv_handle_ptr(parent);
	}
	phplv_box_obj(return_value, lv_canvas_create(c_parent));
}

ZEND_FUNCTION(lv_canvas_set_buffer)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;
	zend_long buf;
	zend_long w;
	zend_long h;
	zend_long cf;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_LONG(buf)
		Z_PARAM_LONG(w)
		Z_PARAM_LONG(h)
		Z_PARAM_LONG(cf)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	lv_canvas_set_buffer(c_obj, (void *) (uintptr_t) buf, (int32_t) w, (int32_t) h, (lv_color_format_t) cf);
}

ZEND_FUNCTION(lv_canvas_set_draw_buf)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;
	zval *draw_buf = NULL;
	lv_draw_buf_t *c_draw_buf = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_OBJECT_OF_CLASS(draw_buf, phplv_ce_lv_draw_buf_t)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	c_draw_buf = phplv_handle_ptr(draw_buf);
	lv_canvas_set_draw_buf(c_obj, c_draw_buf);
}

ZEND_FUNCTION(lv_canvas_set_px)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;
	zend_long x;
	zend_long y;
	zval *color;
	lv_color_t c_color;
	zend_long opa;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
		Z_PARAM_LONG(opa)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_canvas_set_px(c_obj, (int32_t) x, (int32_t) y, c_color, (lv_opa_t) opa);
}

ZEND_FUNCTION(lv_canvas_set_palette)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;
	zend_long index;
	zval *color;
	lv_color32_t c_color;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_LONG(index)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	if (!phplv_color32_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_canvas_set_palette(c_obj, (uint8_t) index, c_color);
}

ZEND_FUNCTION(lv_canvas_get_draw_buf)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	phplv_box(return_value, lv_canvas_get_draw_buf(c_obj), phplv_ce_lv_draw_buf_t);
}

ZEND_FUNCTION(lv_canvas_get_px)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;
	zend_long x;
	zend_long y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	phplv_color32_new(return_value, lv_canvas_get_px(c_obj, (int32_t) x, (int32_t) y));
}

ZEND_FUNCTION(lv_canvas_get_buf)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	RETVAL_LONG((zend_long) (uintptr_t) lv_canvas_get_buf(c_obj));
}

ZEND_FUNCTION(lv_canvas_copy_buf)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;
	zval *canvas_area = NULL;
	lv_area_t c_canvas_area;
	zval *src_buf = NULL;
	lv_draw_buf_t *c_src_buf = NULL;
	zval *src_area = NULL;
	lv_area_t c_src_area;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(canvas_area, phplv_ce_lv_area_t)
		Z_PARAM_OBJECT_OF_CLASS(src_buf, phplv_ce_lv_draw_buf_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(src_area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	if (canvas_area != NULL && !phplv_area_in(canvas_area, &c_canvas_area)) {
		RETURN_THROWS();
	}
	c_src_buf = phplv_handle_ptr(src_buf);
	if (src_area != NULL && !phplv_area_in(src_area, &c_src_area)) {
		RETURN_THROWS();
	}
	lv_canvas_copy_buf(c_obj, canvas_area != NULL ? &c_canvas_area : NULL, c_src_buf, src_area != NULL ? &c_src_area : NULL);
}

ZEND_FUNCTION(lv_canvas_fill_bg)
{
	zval *obj = NULL;
	lv_obj_t *c_obj = NULL;
	zval *color;
	lv_color_t c_color;
	zend_long opa;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
		Z_PARAM_LONG(opa)
	ZEND_PARSE_PARAMETERS_END();

	c_obj = phplv_handle_ptr(obj);
	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	lv_canvas_fill_bg(c_obj, c_color, (lv_opa_t) opa);
}

ZEND_FUNCTION(lv_canvas_finish_layer)
{
	zval *canvas = NULL;
	lv_obj_t *c_canvas = NULL;
	zval *layer = NULL;
	lv_layer_t *c_layer = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(canvas, phplv_ce_lv_obj_t)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
	ZEND_PARSE_PARAMETERS_END();

	c_canvas = phplv_handle_ptr(canvas);
	c_layer = phplv_handle_ptr(layer);
	PHPLV_THORVG_LOCK();
	lv_canvas_finish_layer(c_canvas, c_layer);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_canvas_buf_size)
{
	zend_long w;
	zend_long h;
	zend_long bpp;
	zend_long stride;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(w)
		Z_PARAM_LONG(h)
		Z_PARAM_LONG(bpp)
		Z_PARAM_LONG(stride)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_canvas_buf_size((int32_t) w, (int32_t) h, (uint8_t) bpp, (uint8_t) stride));
}

ZEND_FUNCTION(lv_canvas_init_layer)
{
	zval *obj, *layer, handle;
	lv_obj_t *o;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_ZVAL(layer)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	lv_canvas_init_layer(o, phplv_box_owned(&handle, sizeof(lv_layer_t), phplv_ce_lv_layer_t));
	ZEND_TRY_ASSIGN_REF_TMP(layer, &handle);
}

void phplv_register_canvas(int module_number)
{
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
