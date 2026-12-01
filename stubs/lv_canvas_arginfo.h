/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 5b22fe12688200c82f8d4aa500a3ee142cfac511 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_canvas_create, 0, 1, lv_obj_t, 1)
	ZEND_ARG_OBJ_INFO(0, parent, lv_obj_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_set_buffer, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_TYPE_INFO(0, buf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cf, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_set_draw_buf, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_set_px, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, opa, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_set_palette, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color32_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_canvas_get_draw_buf, 0, 1, lv_draw_buf_t, 1)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_canvas_get_px, 0, 3, lv_color32_t, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_get_buf, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_copy_buf, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(0, canvas_area, lv_area_t, 1)
	ZEND_ARG_OBJ_INFO(0, src_buf, lv_draw_buf_t, 0)
	ZEND_ARG_OBJ_INFO(0, src_area, lv_area_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_fill_bg, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, opa, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_init_layer, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(1, layer, lv_layer_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_finish_layer, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, canvas, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_canvas_buf_size, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bpp, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stride, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(lv_canvas_create);
ZEND_FUNCTION(lv_canvas_set_buffer);
ZEND_FUNCTION(lv_canvas_set_draw_buf);
ZEND_FUNCTION(lv_canvas_set_px);
ZEND_FUNCTION(lv_canvas_set_palette);
ZEND_FUNCTION(lv_canvas_get_draw_buf);
ZEND_FUNCTION(lv_canvas_get_px);
ZEND_FUNCTION(lv_canvas_get_buf);
ZEND_FUNCTION(lv_canvas_copy_buf);
ZEND_FUNCTION(lv_canvas_fill_bg);
ZEND_FUNCTION(lv_canvas_init_layer);
ZEND_FUNCTION(lv_canvas_finish_layer);
ZEND_FUNCTION(lv_canvas_buf_size);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_canvas_create, arginfo_lv_canvas_create)
	ZEND_FE(lv_canvas_set_buffer, arginfo_lv_canvas_set_buffer)
	ZEND_FE(lv_canvas_set_draw_buf, arginfo_lv_canvas_set_draw_buf)
	ZEND_FE(lv_canvas_set_px, arginfo_lv_canvas_set_px)
	ZEND_FE(lv_canvas_set_palette, arginfo_lv_canvas_set_palette)
	ZEND_FE(lv_canvas_get_draw_buf, arginfo_lv_canvas_get_draw_buf)
	ZEND_FE(lv_canvas_get_px, arginfo_lv_canvas_get_px)
	ZEND_FE(lv_canvas_get_buf, arginfo_lv_canvas_get_buf)
	ZEND_FE(lv_canvas_copy_buf, arginfo_lv_canvas_copy_buf)
	ZEND_FE(lv_canvas_fill_bg, arginfo_lv_canvas_fill_bg)
	ZEND_FE(lv_canvas_init_layer, arginfo_lv_canvas_init_layer)
	ZEND_FE(lv_canvas_finish_layer, arginfo_lv_canvas_finish_layer)
	ZEND_FE(lv_canvas_buf_size, arginfo_lv_canvas_buf_size)
	ZEND_FE_END
};
