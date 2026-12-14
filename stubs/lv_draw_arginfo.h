/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 6bd86fe79d99c5ba201bdad7e5e5549e1b040a02 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_layer_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(1, layer, lv_layer_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_layer_reset, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_draw_layer_create, 0, 3, lv_layer_t, 1)
	ZEND_ARG_OBJ_INFO(0, parent_layer, lv_layer_t, 0)
	ZEND_ARG_TYPE_INFO(0, color_format, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_layer_delete arginfo_lv_layer_reset

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_dispatch, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_wait_for_finish arginfo_lv_draw_dispatch

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_rect_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_rect_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_rect, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_rect_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, coords, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_fill_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_fill_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_fill, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_fill_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, coords, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_border_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_border_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_border, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_border_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, coords, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_box_shadow_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_box_shadow_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_box_shadow, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_box_shadow_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, coords, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_line_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_line_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_line, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_line_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_arc_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_arc_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_arc, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_arc_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_arc_get_area, 0, 8, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, radius, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, start_angle, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, end_angle, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rounded, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_triangle_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, draw_dsc, lv_draw_triangle_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_triangle, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, draw_dsc, lv_draw_triangle_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_image_decoder_get_info, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, src, lv_draw_buf_t, MAY_BE_STRING, NULL)
	ZEND_ARG_OBJ_INFO(0, header, lv_image_header_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_image_decoder_open, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, dsc, lv_image_decoder_dsc_t, 1)
	ZEND_ARG_OBJ_TYPE_MASK(0, src, lv_draw_buf_t, MAY_BE_STRING, NULL)
	ZEND_ARG_TYPE_INFO(0, args, IS_NULL, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_image_decoder_close, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_image_decoder_dsc_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_image_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_image_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_image, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_image_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, coords, lv_area_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_layer arginfo_lv_draw_image

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_label_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_label_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_label, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_label_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, coords, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_mask_rect_dsc_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_mask_rect_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_mask_rect, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_mask_rect_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_i1_to_argb8888, 0, 8, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, buf_i1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_argb8888, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_i1_stride, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_argb8888_stride, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, index0_color, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, index1_color, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_rgb565_swap, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, buf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_size_px, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_i1_invert, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, buf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_i1_convert_to_vtiled, 0, 7, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, buf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, out_buf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, out_buf_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bit_order_lsb, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_rotate, 0, 8, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, src, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dest, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_height, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, src_stride, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, dest_stride, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rotation, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, color_format, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_lv_layer_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_layer_t_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_layer_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_lv_image_decoder_dsc_t___construct arginfo_class_lv_layer_t___construct

#define arginfo_class_lv_image_decoder_dsc_t_pointer arginfo_class_lv_layer_t_pointer

#define arginfo_class_lv_image_decoder_dsc_t_fromPointer arginfo_class_lv_layer_t_fromPointer

ZEND_FUNCTION(lv_layer_init);
ZEND_FUNCTION(lv_layer_reset);
ZEND_FUNCTION(lv_draw_layer_create);
ZEND_FUNCTION(lv_draw_layer_delete);
ZEND_FUNCTION(lv_draw_dispatch);
ZEND_FUNCTION(lv_draw_wait_for_finish);
ZEND_FUNCTION(lv_draw_rect_dsc_init);
ZEND_FUNCTION(lv_draw_rect);
ZEND_FUNCTION(lv_draw_fill_dsc_init);
ZEND_FUNCTION(lv_draw_fill);
ZEND_FUNCTION(lv_draw_border_dsc_init);
ZEND_FUNCTION(lv_draw_border);
ZEND_FUNCTION(lv_draw_box_shadow_dsc_init);
ZEND_FUNCTION(lv_draw_box_shadow);
ZEND_FUNCTION(lv_draw_line_dsc_init);
ZEND_FUNCTION(lv_draw_line);
ZEND_FUNCTION(lv_draw_arc_dsc_init);
ZEND_FUNCTION(lv_draw_arc);
ZEND_FUNCTION(lv_draw_arc_get_area);
ZEND_FUNCTION(lv_draw_triangle_dsc_init);
ZEND_FUNCTION(lv_draw_triangle);
ZEND_FUNCTION(lv_image_decoder_get_info);
ZEND_FUNCTION(lv_image_decoder_open);
ZEND_FUNCTION(lv_image_decoder_close);
ZEND_FUNCTION(lv_draw_image_dsc_init);
ZEND_FUNCTION(lv_draw_image);
ZEND_FUNCTION(lv_draw_layer);
ZEND_FUNCTION(lv_draw_label_dsc_init);
ZEND_FUNCTION(lv_draw_label);
ZEND_FUNCTION(lv_draw_mask_rect_dsc_init);
ZEND_FUNCTION(lv_draw_mask_rect);
ZEND_FUNCTION(lv_draw_i1_to_argb8888);
ZEND_FUNCTION(lv_draw_rgb565_swap);
ZEND_FUNCTION(lv_draw_i1_invert);
ZEND_FUNCTION(lv_draw_i1_convert_to_vtiled);
ZEND_FUNCTION(lv_draw_rotate);
ZEND_METHOD(lv_layer_t, __construct);
ZEND_METHOD(lv_layer_t, pointer);
ZEND_METHOD(lv_layer_t, fromPointer);
ZEND_METHOD(lv_image_decoder_dsc_t, __construct);
ZEND_METHOD(lv_image_decoder_dsc_t, pointer);
ZEND_METHOD(lv_image_decoder_dsc_t, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_layer_init, arginfo_lv_layer_init)
	ZEND_FE(lv_layer_reset, arginfo_lv_layer_reset)
	ZEND_FE(lv_draw_layer_create, arginfo_lv_draw_layer_create)
	ZEND_FE(lv_draw_layer_delete, arginfo_lv_draw_layer_delete)
	ZEND_FE(lv_draw_dispatch, arginfo_lv_draw_dispatch)
	ZEND_FE(lv_draw_wait_for_finish, arginfo_lv_draw_wait_for_finish)
	ZEND_FE(lv_draw_rect_dsc_init, arginfo_lv_draw_rect_dsc_init)
	ZEND_FE(lv_draw_rect, arginfo_lv_draw_rect)
	ZEND_FE(lv_draw_fill_dsc_init, arginfo_lv_draw_fill_dsc_init)
	ZEND_FE(lv_draw_fill, arginfo_lv_draw_fill)
	ZEND_FE(lv_draw_border_dsc_init, arginfo_lv_draw_border_dsc_init)
	ZEND_FE(lv_draw_border, arginfo_lv_draw_border)
	ZEND_FE(lv_draw_box_shadow_dsc_init, arginfo_lv_draw_box_shadow_dsc_init)
	ZEND_FE(lv_draw_box_shadow, arginfo_lv_draw_box_shadow)
	ZEND_FE(lv_draw_line_dsc_init, arginfo_lv_draw_line_dsc_init)
	ZEND_FE(lv_draw_line, arginfo_lv_draw_line)
	ZEND_FE(lv_draw_arc_dsc_init, arginfo_lv_draw_arc_dsc_init)
	ZEND_FE(lv_draw_arc, arginfo_lv_draw_arc)
	ZEND_FE(lv_draw_arc_get_area, arginfo_lv_draw_arc_get_area)
	ZEND_FE(lv_draw_triangle_dsc_init, arginfo_lv_draw_triangle_dsc_init)
	ZEND_FE(lv_draw_triangle, arginfo_lv_draw_triangle)
	ZEND_FE(lv_image_decoder_get_info, arginfo_lv_image_decoder_get_info)
	ZEND_FE(lv_image_decoder_open, arginfo_lv_image_decoder_open)
	ZEND_FE(lv_image_decoder_close, arginfo_lv_image_decoder_close)
	ZEND_FE(lv_draw_image_dsc_init, arginfo_lv_draw_image_dsc_init)
	ZEND_FE(lv_draw_image, arginfo_lv_draw_image)
	ZEND_FE(lv_draw_layer, arginfo_lv_draw_layer)
	ZEND_FE(lv_draw_label_dsc_init, arginfo_lv_draw_label_dsc_init)
	ZEND_FE(lv_draw_label, arginfo_lv_draw_label)
	ZEND_FE(lv_draw_mask_rect_dsc_init, arginfo_lv_draw_mask_rect_dsc_init)
	ZEND_FE(lv_draw_mask_rect, arginfo_lv_draw_mask_rect)
	ZEND_FE(lv_draw_i1_to_argb8888, arginfo_lv_draw_i1_to_argb8888)
	ZEND_FE(lv_draw_rgb565_swap, arginfo_lv_draw_rgb565_swap)
	ZEND_FE(lv_draw_i1_invert, arginfo_lv_draw_i1_invert)
	ZEND_FE(lv_draw_i1_convert_to_vtiled, arginfo_lv_draw_i1_convert_to_vtiled)
	ZEND_FE(lv_draw_rotate, arginfo_lv_draw_rotate)
	ZEND_FE_END
};

static const zend_function_entry class_lv_layer_t_methods[] = {
	ZEND_ME(lv_layer_t, __construct, arginfo_class_lv_layer_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_layer_t, pointer, arginfo_class_lv_layer_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_layer_t, fromPointer, arginfo_class_lv_layer_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_lv_image_decoder_dsc_t_methods[] = {
	ZEND_ME(lv_image_decoder_dsc_t, __construct, arginfo_class_lv_image_decoder_dsc_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_image_decoder_dsc_t, pointer, arginfo_class_lv_image_decoder_dsc_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_image_decoder_dsc_t, fromPointer, arginfo_class_lv_image_decoder_dsc_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_layer_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_layer_t", class_lv_layer_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property__clip_area_default_value;
	ZVAL_UNDEF(&property__clip_area_default_value);
	zend_string *property__clip_area_name = zend_string_init("_clip_area", sizeof("_clip_area") - 1, 1);
	zend_string *property__clip_area_class_lv_area_t = zend_string_init("lv_area_t", sizeof("lv_area_t")-1, 1);
	zend_declare_typed_property(class_entry, property__clip_area_name, &property__clip_area_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property__clip_area_class_lv_area_t, 0, 0));
	zend_string_release(property__clip_area_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_dsc_base_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_dsc_base_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_part_default_value;
	ZVAL_LONG(&property_part_default_value, 0);
	zend_string *property_part_name = zend_string_init("part", sizeof("part") - 1, 1);
	zend_declare_typed_property(class_entry, property_part_name, &property_part_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_part_name);

	zval property_id1_default_value;
	ZVAL_LONG(&property_id1_default_value, 0);
	zend_string *property_id1_name = zend_string_init("id1", sizeof("id1") - 1, 1);
	zend_declare_typed_property(class_entry, property_id1_name, &property_id1_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_id1_name);

	zval property_id2_default_value;
	ZVAL_LONG(&property_id2_default_value, 0);
	zend_string *property_id2_name = zend_string_init("id2", sizeof("id2") - 1, 1);
	zend_declare_typed_property(class_entry, property_id2_name, &property_id2_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_id2_name);

	zval property_drop_shadow_ofs_x_default_value;
	ZVAL_LONG(&property_drop_shadow_ofs_x_default_value, 0);
	zend_string *property_drop_shadow_ofs_x_name = zend_string_init("drop_shadow_ofs_x", sizeof("drop_shadow_ofs_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_drop_shadow_ofs_x_name, &property_drop_shadow_ofs_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_drop_shadow_ofs_x_name);

	zval property_drop_shadow_ofs_y_default_value;
	ZVAL_LONG(&property_drop_shadow_ofs_y_default_value, 0);
	zend_string *property_drop_shadow_ofs_y_name = zend_string_init("drop_shadow_ofs_y", sizeof("drop_shadow_ofs_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_drop_shadow_ofs_y_name, &property_drop_shadow_ofs_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_drop_shadow_ofs_y_name);

	zval property_drop_shadow_color_default_value;
	ZVAL_UNDEF(&property_drop_shadow_color_default_value);
	zend_string *property_drop_shadow_color_name = zend_string_init("drop_shadow_color", sizeof("drop_shadow_color") - 1, 1);
	zend_string *property_drop_shadow_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_drop_shadow_color_name, &property_drop_shadow_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_drop_shadow_color_class_lv_color_t, 0, 0));
	zend_string_release(property_drop_shadow_color_name);

	zval property_drop_shadow_opa_default_value;
	ZVAL_LONG(&property_drop_shadow_opa_default_value, 0);
	zend_string *property_drop_shadow_opa_name = zend_string_init("drop_shadow_opa", sizeof("drop_shadow_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_drop_shadow_opa_name, &property_drop_shadow_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_drop_shadow_opa_name);

	zval property_drop_shadow_blur_radius_default_value;
	ZVAL_LONG(&property_drop_shadow_blur_radius_default_value, 0);
	zend_string *property_drop_shadow_blur_radius_name = zend_string_init("drop_shadow_blur_radius", sizeof("drop_shadow_blur_radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_drop_shadow_blur_radius_name, &property_drop_shadow_blur_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_drop_shadow_blur_radius_name);

	zval property_drop_shadow_quality_default_value;
	ZVAL_LONG(&property_drop_shadow_quality_default_value, 0);
	zend_string *property_drop_shadow_quality_name = zend_string_init("drop_shadow_quality", sizeof("drop_shadow_quality") - 1, 1);
	zend_declare_typed_property(class_entry, property_drop_shadow_quality_name, &property_drop_shadow_quality_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_drop_shadow_quality_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_rect_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_rect_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_radius_default_value;
	ZVAL_LONG(&property_radius_default_value, 0);
	zend_string *property_radius_name = zend_string_init("radius", sizeof("radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_radius_name, &property_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_radius_name);

	zval property_bg_opa_default_value;
	ZVAL_LONG(&property_bg_opa_default_value, 0);
	zend_string *property_bg_opa_name = zend_string_init("bg_opa", sizeof("bg_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_bg_opa_name, &property_bg_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_bg_opa_name);

	zval property_bg_color_default_value;
	ZVAL_UNDEF(&property_bg_color_default_value);
	zend_string *property_bg_color_name = zend_string_init("bg_color", sizeof("bg_color") - 1, 1);
	zend_string *property_bg_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_bg_color_name, &property_bg_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_bg_color_class_lv_color_t, 0, 0));
	zend_string_release(property_bg_color_name);

	zval property_bg_grad_default_value;
	ZVAL_UNDEF(&property_bg_grad_default_value);
	zend_string *property_bg_grad_name = zend_string_init("bg_grad", sizeof("bg_grad") - 1, 1);
	zend_string *property_bg_grad_class_lv_grad_dsc_t = zend_string_init("lv_grad_dsc_t", sizeof("lv_grad_dsc_t")-1, 1);
	zend_declare_typed_property(class_entry, property_bg_grad_name, &property_bg_grad_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_bg_grad_class_lv_grad_dsc_t, 0, 0));
	zend_string_release(property_bg_grad_name);

	zval property_bg_image_src_default_value;
	ZVAL_NULL(&property_bg_image_src_default_value);
	zend_string *property_bg_image_src_name = zend_string_init("bg_image_src", sizeof("bg_image_src") - 1, 1);
	zend_string *property_bg_image_src_class_lv_draw_buf_t = zend_string_init("lv_draw_buf_t", sizeof("lv_draw_buf_t")-1, 1);
	zend_declare_typed_property(class_entry, property_bg_image_src_name, &property_bg_image_src_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_bg_image_src_class_lv_draw_buf_t, 0, MAY_BE_NULL));
	zend_string_release(property_bg_image_src_name);

	zval property_bg_image_recolor_default_value;
	ZVAL_UNDEF(&property_bg_image_recolor_default_value);
	zend_string *property_bg_image_recolor_name = zend_string_init("bg_image_recolor", sizeof("bg_image_recolor") - 1, 1);
	zend_string *property_bg_image_recolor_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_bg_image_recolor_name, &property_bg_image_recolor_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_bg_image_recolor_class_lv_color_t, 0, 0));
	zend_string_release(property_bg_image_recolor_name);

	zval property_bg_image_opa_default_value;
	ZVAL_LONG(&property_bg_image_opa_default_value, 0);
	zend_string *property_bg_image_opa_name = zend_string_init("bg_image_opa", sizeof("bg_image_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_bg_image_opa_name, &property_bg_image_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_bg_image_opa_name);

	zval property_bg_image_recolor_opa_default_value;
	ZVAL_LONG(&property_bg_image_recolor_opa_default_value, 0);
	zend_string *property_bg_image_recolor_opa_name = zend_string_init("bg_image_recolor_opa", sizeof("bg_image_recolor_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_bg_image_recolor_opa_name, &property_bg_image_recolor_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_bg_image_recolor_opa_name);

	zval property_bg_image_tiled_default_value;
	ZVAL_LONG(&property_bg_image_tiled_default_value, 0);
	zend_string *property_bg_image_tiled_name = zend_string_init("bg_image_tiled", sizeof("bg_image_tiled") - 1, 1);
	zend_declare_typed_property(class_entry, property_bg_image_tiled_name, &property_bg_image_tiled_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_bg_image_tiled_name);

	zval property_border_opa_default_value;
	ZVAL_LONG(&property_border_opa_default_value, 0);
	zend_string *property_border_opa_name = zend_string_init("border_opa", sizeof("border_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_border_opa_name, &property_border_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_border_opa_name);

	zval property_border_color_default_value;
	ZVAL_UNDEF(&property_border_color_default_value);
	zend_string *property_border_color_name = zend_string_init("border_color", sizeof("border_color") - 1, 1);
	zend_string *property_border_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_border_color_name, &property_border_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_border_color_class_lv_color_t, 0, 0));
	zend_string_release(property_border_color_name);

	zval property_border_width_default_value;
	ZVAL_LONG(&property_border_width_default_value, 0);
	zend_string *property_border_width_name = zend_string_init("border_width", sizeof("border_width") - 1, 1);
	zend_declare_typed_property(class_entry, property_border_width_name, &property_border_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_border_width_name);

	zval property_border_side_default_value;
	ZVAL_LONG(&property_border_side_default_value, 0);
	zend_string *property_border_side_name = zend_string_init("border_side", sizeof("border_side") - 1, 1);
	zend_declare_typed_property(class_entry, property_border_side_name, &property_border_side_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_border_side_name);

	zval property_border_post_default_value;
	ZVAL_LONG(&property_border_post_default_value, 0);
	zend_string *property_border_post_name = zend_string_init("border_post", sizeof("border_post") - 1, 1);
	zend_declare_typed_property(class_entry, property_border_post_name, &property_border_post_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_border_post_name);

	zval property_outline_opa_default_value;
	ZVAL_LONG(&property_outline_opa_default_value, 0);
	zend_string *property_outline_opa_name = zend_string_init("outline_opa", sizeof("outline_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_outline_opa_name, &property_outline_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_outline_opa_name);

	zval property_outline_color_default_value;
	ZVAL_UNDEF(&property_outline_color_default_value);
	zend_string *property_outline_color_name = zend_string_init("outline_color", sizeof("outline_color") - 1, 1);
	zend_string *property_outline_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_outline_color_name, &property_outline_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_outline_color_class_lv_color_t, 0, 0));
	zend_string_release(property_outline_color_name);

	zval property_outline_width_default_value;
	ZVAL_LONG(&property_outline_width_default_value, 0);
	zend_string *property_outline_width_name = zend_string_init("outline_width", sizeof("outline_width") - 1, 1);
	zend_declare_typed_property(class_entry, property_outline_width_name, &property_outline_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_outline_width_name);

	zval property_outline_pad_default_value;
	ZVAL_LONG(&property_outline_pad_default_value, 0);
	zend_string *property_outline_pad_name = zend_string_init("outline_pad", sizeof("outline_pad") - 1, 1);
	zend_declare_typed_property(class_entry, property_outline_pad_name, &property_outline_pad_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_outline_pad_name);

	zval property_shadow_opa_default_value;
	ZVAL_LONG(&property_shadow_opa_default_value, 0);
	zend_string *property_shadow_opa_name = zend_string_init("shadow_opa", sizeof("shadow_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_shadow_opa_name, &property_shadow_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_shadow_opa_name);

	zval property_shadow_color_default_value;
	ZVAL_UNDEF(&property_shadow_color_default_value);
	zend_string *property_shadow_color_name = zend_string_init("shadow_color", sizeof("shadow_color") - 1, 1);
	zend_string *property_shadow_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_shadow_color_name, &property_shadow_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_shadow_color_class_lv_color_t, 0, 0));
	zend_string_release(property_shadow_color_name);

	zval property_shadow_width_default_value;
	ZVAL_LONG(&property_shadow_width_default_value, 0);
	zend_string *property_shadow_width_name = zend_string_init("shadow_width", sizeof("shadow_width") - 1, 1);
	zend_declare_typed_property(class_entry, property_shadow_width_name, &property_shadow_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_shadow_width_name);

	zval property_shadow_offset_x_default_value;
	ZVAL_LONG(&property_shadow_offset_x_default_value, 0);
	zend_string *property_shadow_offset_x_name = zend_string_init("shadow_offset_x", sizeof("shadow_offset_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_shadow_offset_x_name, &property_shadow_offset_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_shadow_offset_x_name);

	zval property_shadow_offset_y_default_value;
	ZVAL_LONG(&property_shadow_offset_y_default_value, 0);
	zend_string *property_shadow_offset_y_name = zend_string_init("shadow_offset_y", sizeof("shadow_offset_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_shadow_offset_y_name, &property_shadow_offset_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_shadow_offset_y_name);

	zval property_shadow_spread_default_value;
	ZVAL_LONG(&property_shadow_spread_default_value, 0);
	zend_string *property_shadow_spread_name = zend_string_init("shadow_spread", sizeof("shadow_spread") - 1, 1);
	zend_declare_typed_property(class_entry, property_shadow_spread_name, &property_shadow_spread_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_shadow_spread_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_fill_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_fill_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_radius_default_value;
	ZVAL_LONG(&property_radius_default_value, 0);
	zend_string *property_radius_name = zend_string_init("radius", sizeof("radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_radius_name, &property_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_radius_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_color_default_value;
	ZVAL_UNDEF(&property_color_default_value);
	zend_string *property_color_name = zend_string_init("color", sizeof("color") - 1, 1);
	zend_string *property_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_color_name, &property_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_color_class_lv_color_t, 0, 0));
	zend_string_release(property_color_name);

	zval property_grad_default_value;
	ZVAL_UNDEF(&property_grad_default_value);
	zend_string *property_grad_name = zend_string_init("grad", sizeof("grad") - 1, 1);
	zend_string *property_grad_class_lv_grad_dsc_t = zend_string_init("lv_grad_dsc_t", sizeof("lv_grad_dsc_t")-1, 1);
	zend_declare_typed_property(class_entry, property_grad_name, &property_grad_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_grad_class_lv_grad_dsc_t, 0, 0));
	zend_string_release(property_grad_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_border_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_border_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_radius_default_value;
	ZVAL_LONG(&property_radius_default_value, 0);
	zend_string *property_radius_name = zend_string_init("radius", sizeof("radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_radius_name, &property_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_radius_name);

	zval property_color_default_value;
	ZVAL_UNDEF(&property_color_default_value);
	zend_string *property_color_name = zend_string_init("color", sizeof("color") - 1, 1);
	zend_string *property_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_color_name, &property_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_color_class_lv_color_t, 0, 0));
	zend_string_release(property_color_name);

	zval property_width_default_value;
	ZVAL_LONG(&property_width_default_value, 0);
	zend_string *property_width_name = zend_string_init("width", sizeof("width") - 1, 1);
	zend_declare_typed_property(class_entry, property_width_name, &property_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_width_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_side_default_value;
	ZVAL_LONG(&property_side_default_value, 0);
	zend_string *property_side_name = zend_string_init("side", sizeof("side") - 1, 1);
	zend_declare_typed_property(class_entry, property_side_name, &property_side_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_side_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_box_shadow_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_box_shadow_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_radius_default_value;
	ZVAL_LONG(&property_radius_default_value, 0);
	zend_string *property_radius_name = zend_string_init("radius", sizeof("radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_radius_name, &property_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_radius_name);

	zval property_color_default_value;
	ZVAL_UNDEF(&property_color_default_value);
	zend_string *property_color_name = zend_string_init("color", sizeof("color") - 1, 1);
	zend_string *property_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_color_name, &property_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_color_class_lv_color_t, 0, 0));
	zend_string_release(property_color_name);

	zval property_width_default_value;
	ZVAL_LONG(&property_width_default_value, 0);
	zend_string *property_width_name = zend_string_init("width", sizeof("width") - 1, 1);
	zend_declare_typed_property(class_entry, property_width_name, &property_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_width_name);

	zval property_spread_default_value;
	ZVAL_LONG(&property_spread_default_value, 0);
	zend_string *property_spread_name = zend_string_init("spread", sizeof("spread") - 1, 1);
	zend_declare_typed_property(class_entry, property_spread_name, &property_spread_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_spread_name);

	zval property_ofs_x_default_value;
	ZVAL_LONG(&property_ofs_x_default_value, 0);
	zend_string *property_ofs_x_name = zend_string_init("ofs_x", sizeof("ofs_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_ofs_x_name, &property_ofs_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_ofs_x_name);

	zval property_ofs_y_default_value;
	ZVAL_LONG(&property_ofs_y_default_value, 0);
	zend_string *property_ofs_y_name = zend_string_init("ofs_y", sizeof("ofs_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_ofs_y_name, &property_ofs_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_ofs_y_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_bg_cover_default_value;
	ZVAL_LONG(&property_bg_cover_default_value, 0);
	zend_string *property_bg_cover_name = zend_string_init("bg_cover", sizeof("bg_cover") - 1, 1);
	zend_declare_typed_property(class_entry, property_bg_cover_name, &property_bg_cover_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_bg_cover_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_line_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_line_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_p1_default_value;
	ZVAL_UNDEF(&property_p1_default_value);
	zend_string *property_p1_name = zend_string_init("p1", sizeof("p1") - 1, 1);
	zend_string *property_p1_class_lv_point_precise_t = zend_string_init("lv_point_precise_t", sizeof("lv_point_precise_t")-1, 1);
	zend_declare_typed_property(class_entry, property_p1_name, &property_p1_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_p1_class_lv_point_precise_t, 0, 0));
	zend_string_release(property_p1_name);

	zval property_p2_default_value;
	ZVAL_UNDEF(&property_p2_default_value);
	zend_string *property_p2_name = zend_string_init("p2", sizeof("p2") - 1, 1);
	zend_string *property_p2_class_lv_point_precise_t = zend_string_init("lv_point_precise_t", sizeof("lv_point_precise_t")-1, 1);
	zend_declare_typed_property(class_entry, property_p2_name, &property_p2_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_p2_class_lv_point_precise_t, 0, 0));
	zend_string_release(property_p2_name);

	zval property_color_default_value;
	ZVAL_UNDEF(&property_color_default_value);
	zend_string *property_color_name = zend_string_init("color", sizeof("color") - 1, 1);
	zend_string *property_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_color_name, &property_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_color_class_lv_color_t, 0, 0));
	zend_string_release(property_color_name);

	zval property_width_default_value;
	ZVAL_LONG(&property_width_default_value, 0);
	zend_string *property_width_name = zend_string_init("width", sizeof("width") - 1, 1);
	zend_declare_typed_property(class_entry, property_width_name, &property_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_width_name);

	zval property_dash_width_default_value;
	ZVAL_LONG(&property_dash_width_default_value, 0);
	zend_string *property_dash_width_name = zend_string_init("dash_width", sizeof("dash_width") - 1, 1);
	zend_declare_typed_property(class_entry, property_dash_width_name, &property_dash_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_dash_width_name);

	zval property_dash_gap_default_value;
	ZVAL_LONG(&property_dash_gap_default_value, 0);
	zend_string *property_dash_gap_name = zend_string_init("dash_gap", sizeof("dash_gap") - 1, 1);
	zend_declare_typed_property(class_entry, property_dash_gap_name, &property_dash_gap_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_dash_gap_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_round_start_default_value;
	ZVAL_LONG(&property_round_start_default_value, 0);
	zend_string *property_round_start_name = zend_string_init("round_start", sizeof("round_start") - 1, 1);
	zend_declare_typed_property(class_entry, property_round_start_name, &property_round_start_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_round_start_name);

	zval property_round_end_default_value;
	ZVAL_LONG(&property_round_end_default_value, 0);
	zend_string *property_round_end_name = zend_string_init("round_end", sizeof("round_end") - 1, 1);
	zend_declare_typed_property(class_entry, property_round_end_name, &property_round_end_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_round_end_name);

	zval property_raw_end_default_value;
	ZVAL_LONG(&property_raw_end_default_value, 0);
	zend_string *property_raw_end_name = zend_string_init("raw_end", sizeof("raw_end") - 1, 1);
	zend_declare_typed_property(class_entry, property_raw_end_name, &property_raw_end_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_raw_end_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_arc_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_arc_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_color_default_value;
	ZVAL_UNDEF(&property_color_default_value);
	zend_string *property_color_name = zend_string_init("color", sizeof("color") - 1, 1);
	zend_string *property_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_color_name, &property_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_color_class_lv_color_t, 0, 0));
	zend_string_release(property_color_name);

	zval property_width_default_value;
	ZVAL_LONG(&property_width_default_value, 0);
	zend_string *property_width_name = zend_string_init("width", sizeof("width") - 1, 1);
	zend_declare_typed_property(class_entry, property_width_name, &property_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_width_name);

	zval property_start_angle_default_value;
	ZVAL_DOUBLE(&property_start_angle_default_value, 0.0);
	zend_string *property_start_angle_name = zend_string_init("start_angle", sizeof("start_angle") - 1, 1);
	zend_declare_typed_property(class_entry, property_start_angle_name, &property_start_angle_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_start_angle_name);

	zval property_end_angle_default_value;
	ZVAL_DOUBLE(&property_end_angle_default_value, 0.0);
	zend_string *property_end_angle_name = zend_string_init("end_angle", sizeof("end_angle") - 1, 1);
	zend_declare_typed_property(class_entry, property_end_angle_name, &property_end_angle_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_end_angle_name);

	zval property_center_default_value;
	ZVAL_UNDEF(&property_center_default_value);
	zend_string *property_center_name = zend_string_init("center", sizeof("center") - 1, 1);
	zend_string *property_center_class_lv_point_t = zend_string_init("lv_point_t", sizeof("lv_point_t")-1, 1);
	zend_declare_typed_property(class_entry, property_center_name, &property_center_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_center_class_lv_point_t, 0, 0));
	zend_string_release(property_center_name);

	zval property_img_src_default_value;
	ZVAL_NULL(&property_img_src_default_value);
	zend_string *property_img_src_name = zend_string_init("img_src", sizeof("img_src") - 1, 1);
	zend_string *property_img_src_class_lv_draw_buf_t = zend_string_init("lv_draw_buf_t", sizeof("lv_draw_buf_t")-1, 1);
	zend_declare_typed_property(class_entry, property_img_src_name, &property_img_src_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_img_src_class_lv_draw_buf_t, 0, MAY_BE_NULL));
	zend_string_release(property_img_src_name);

	zval property_radius_default_value;
	ZVAL_LONG(&property_radius_default_value, 0);
	zend_string *property_radius_name = zend_string_init("radius", sizeof("radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_radius_name, &property_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_radius_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_rounded_default_value;
	ZVAL_LONG(&property_rounded_default_value, 0);
	zend_string *property_rounded_name = zend_string_init("rounded", sizeof("rounded") - 1, 1);
	zend_declare_typed_property(class_entry, property_rounded_name, &property_rounded_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_rounded_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_triangle_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_triangle_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_p_default_value;
	ZVAL_EMPTY_ARRAY(&property_p_default_value);
	zend_string *property_p_name = zend_string_init("p", sizeof("p") - 1, 1);
	zend_declare_typed_property(class_entry, property_p_name, &property_p_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_p_name);

	zval property_color_default_value;
	ZVAL_UNDEF(&property_color_default_value);
	zend_string *property_color_name = zend_string_init("color", sizeof("color") - 1, 1);
	zend_string *property_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_color_name, &property_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_color_class_lv_color_t, 0, 0));
	zend_string_release(property_color_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_grad_default_value;
	ZVAL_UNDEF(&property_grad_default_value);
	zend_string *property_grad_name = zend_string_init("grad", sizeof("grad") - 1, 1);
	zend_string *property_grad_class_lv_grad_dsc_t = zend_string_init("lv_grad_dsc_t", sizeof("lv_grad_dsc_t")-1, 1);
	zend_declare_typed_property(class_entry, property_grad_name, &property_grad_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_grad_class_lv_grad_dsc_t, 0, 0));
	zend_string_release(property_grad_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_image_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_image_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_src_default_value;
	ZVAL_NULL(&property_src_default_value);
	zend_string *property_src_name = zend_string_init("src", sizeof("src") - 1, 1);
	zend_string *property_src_class_lv_draw_buf_t = zend_string_init("lv_draw_buf_t", sizeof("lv_draw_buf_t") - 1, 1);
	zend_string *property_src_class_lv_layer_t = zend_string_init("lv_layer_t", sizeof("lv_layer_t") - 1, 1);
	zend_type_list *property_src_type_list = malloc(ZEND_TYPE_LIST_SIZE(2));
	property_src_type_list->num_types = 2;
	property_src_type_list->types[0] = (zend_type) ZEND_TYPE_INIT_CLASS(property_src_class_lv_draw_buf_t, 0, 0);
	property_src_type_list->types[1] = (zend_type) ZEND_TYPE_INIT_CLASS(property_src_class_lv_layer_t, 0, 0);
	zend_type property_src_type = ZEND_TYPE_INIT_UNION(property_src_type_list, MAY_BE_STRING|MAY_BE_NULL);
	zend_declare_typed_property(class_entry, property_src_name, &property_src_default_value, ZEND_ACC_PUBLIC, NULL, property_src_type);
	zend_string_release(property_src_name);

	zval property_clip_radius_default_value;
	ZVAL_LONG(&property_clip_radius_default_value, 0);
	zend_string *property_clip_radius_name = zend_string_init("clip_radius", sizeof("clip_radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_clip_radius_name, &property_clip_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_clip_radius_name);

	zval property_rotation_default_value;
	ZVAL_LONG(&property_rotation_default_value, 0);
	zend_string *property_rotation_name = zend_string_init("rotation", sizeof("rotation") - 1, 1);
	zend_declare_typed_property(class_entry, property_rotation_name, &property_rotation_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_rotation_name);

	zval property_scale_x_default_value;
	ZVAL_LONG(&property_scale_x_default_value, 0);
	zend_string *property_scale_x_name = zend_string_init("scale_x", sizeof("scale_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_scale_x_name, &property_scale_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_scale_x_name);

	zval property_scale_y_default_value;
	ZVAL_LONG(&property_scale_y_default_value, 0);
	zend_string *property_scale_y_name = zend_string_init("scale_y", sizeof("scale_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_scale_y_name, &property_scale_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_scale_y_name);

	zval property_skew_x_default_value;
	ZVAL_LONG(&property_skew_x_default_value, 0);
	zend_string *property_skew_x_name = zend_string_init("skew_x", sizeof("skew_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_skew_x_name, &property_skew_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_skew_x_name);

	zval property_skew_y_default_value;
	ZVAL_LONG(&property_skew_y_default_value, 0);
	zend_string *property_skew_y_name = zend_string_init("skew_y", sizeof("skew_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_skew_y_name, &property_skew_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_skew_y_name);

	zval property_pivot_default_value;
	ZVAL_UNDEF(&property_pivot_default_value);
	zend_string *property_pivot_name = zend_string_init("pivot", sizeof("pivot") - 1, 1);
	zend_string *property_pivot_class_lv_point_t = zend_string_init("lv_point_t", sizeof("lv_point_t")-1, 1);
	zend_declare_typed_property(class_entry, property_pivot_name, &property_pivot_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_pivot_class_lv_point_t, 0, 0));
	zend_string_release(property_pivot_name);

	zval property_recolor_default_value;
	ZVAL_UNDEF(&property_recolor_default_value);
	zend_string *property_recolor_name = zend_string_init("recolor", sizeof("recolor") - 1, 1);
	zend_string *property_recolor_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_recolor_name, &property_recolor_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_recolor_class_lv_color_t, 0, 0));
	zend_string_release(property_recolor_name);

	zval property_recolor_opa_default_value;
	ZVAL_LONG(&property_recolor_opa_default_value, 0);
	zend_string *property_recolor_opa_name = zend_string_init("recolor_opa", sizeof("recolor_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_recolor_opa_name, &property_recolor_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_recolor_opa_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_blend_mode_default_value;
	ZVAL_LONG(&property_blend_mode_default_value, 0);
	zend_string *property_blend_mode_name = zend_string_init("blend_mode", sizeof("blend_mode") - 1, 1);
	zend_declare_typed_property(class_entry, property_blend_mode_name, &property_blend_mode_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_blend_mode_name);

	zval property_antialias_default_value;
	ZVAL_LONG(&property_antialias_default_value, 0);
	zend_string *property_antialias_name = zend_string_init("antialias", sizeof("antialias") - 1, 1);
	zend_declare_typed_property(class_entry, property_antialias_name, &property_antialias_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_antialias_name);

	zval property_tile_default_value;
	ZVAL_LONG(&property_tile_default_value, 0);
	zend_string *property_tile_name = zend_string_init("tile", sizeof("tile") - 1, 1);
	zend_declare_typed_property(class_entry, property_tile_name, &property_tile_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_tile_name);

	zval property_image_area_default_value;
	ZVAL_UNDEF(&property_image_area_default_value);
	zend_string *property_image_area_name = zend_string_init("image_area", sizeof("image_area") - 1, 1);
	zend_string *property_image_area_class_lv_area_t = zend_string_init("lv_area_t", sizeof("lv_area_t")-1, 1);
	zend_declare_typed_property(class_entry, property_image_area_name, &property_image_area_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_image_area_class_lv_area_t, 0, 0));
	zend_string_release(property_image_area_name);

	zval property_bitmap_mask_src_default_value;
	ZVAL_NULL(&property_bitmap_mask_src_default_value);
	zend_string *property_bitmap_mask_src_name = zend_string_init("bitmap_mask_src", sizeof("bitmap_mask_src") - 1, 1);
	zend_string *property_bitmap_mask_src_class_lv_draw_buf_t = zend_string_init("lv_draw_buf_t", sizeof("lv_draw_buf_t")-1, 1);
	zend_declare_typed_property(class_entry, property_bitmap_mask_src_name, &property_bitmap_mask_src_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_bitmap_mask_src_class_lv_draw_buf_t, 0, MAY_BE_NULL));
	zend_string_release(property_bitmap_mask_src_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_label_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_label_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_text_default_value;
	ZVAL_NULL(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, 1);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_text_name);

	zval property_text_size_default_value;
	ZVAL_UNDEF(&property_text_size_default_value);
	zend_string *property_text_size_name = zend_string_init("text_size", sizeof("text_size") - 1, 1);
	zend_string *property_text_size_class_lv_point_t = zend_string_init("lv_point_t", sizeof("lv_point_t")-1, 1);
	zend_declare_typed_property(class_entry, property_text_size_name, &property_text_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_text_size_class_lv_point_t, 0, 0));
	zend_string_release(property_text_size_name);

	zval property_font_default_value;
	ZVAL_NULL(&property_font_default_value);
	zend_string *property_font_name = zend_string_init("font", sizeof("font") - 1, 1);
	zend_string *property_font_class_lv_font_t = zend_string_init("lv_font_t", sizeof("lv_font_t")-1, 1);
	zend_declare_typed_property(class_entry, property_font_name, &property_font_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_font_class_lv_font_t, 0, MAY_BE_NULL));
	zend_string_release(property_font_name);

	zval property_color_default_value;
	ZVAL_UNDEF(&property_color_default_value);
	zend_string *property_color_name = zend_string_init("color", sizeof("color") - 1, 1);
	zend_string *property_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_color_name, &property_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_color_class_lv_color_t, 0, 0));
	zend_string_release(property_color_name);

	zval property_line_space_default_value;
	ZVAL_LONG(&property_line_space_default_value, 0);
	zend_string *property_line_space_name = zend_string_init("line_space", sizeof("line_space") - 1, 1);
	zend_declare_typed_property(class_entry, property_line_space_name, &property_line_space_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_line_space_name);

	zval property_letter_space_default_value;
	ZVAL_LONG(&property_letter_space_default_value, 0);
	zend_string *property_letter_space_name = zend_string_init("letter_space", sizeof("letter_space") - 1, 1);
	zend_declare_typed_property(class_entry, property_letter_space_name, &property_letter_space_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_letter_space_name);

	zval property_ofs_x_default_value;
	ZVAL_LONG(&property_ofs_x_default_value, 0);
	zend_string *property_ofs_x_name = zend_string_init("ofs_x", sizeof("ofs_x") - 1, 1);
	zend_declare_typed_property(class_entry, property_ofs_x_name, &property_ofs_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_ofs_x_name);

	zval property_ofs_y_default_value;
	ZVAL_LONG(&property_ofs_y_default_value, 0);
	zend_string *property_ofs_y_name = zend_string_init("ofs_y", sizeof("ofs_y") - 1, 1);
	zend_declare_typed_property(class_entry, property_ofs_y_name, &property_ofs_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_ofs_y_name);

	zval property_rotation_default_value;
	ZVAL_LONG(&property_rotation_default_value, 0);
	zend_string *property_rotation_name = zend_string_init("rotation", sizeof("rotation") - 1, 1);
	zend_declare_typed_property(class_entry, property_rotation_name, &property_rotation_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_rotation_name);

	zval property_sel_start_default_value;
	ZVAL_LONG(&property_sel_start_default_value, 0);
	zend_string *property_sel_start_name = zend_string_init("sel_start", sizeof("sel_start") - 1, 1);
	zend_declare_typed_property(class_entry, property_sel_start_name, &property_sel_start_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_sel_start_name);

	zval property_sel_end_default_value;
	ZVAL_LONG(&property_sel_end_default_value, 0);
	zend_string *property_sel_end_name = zend_string_init("sel_end", sizeof("sel_end") - 1, 1);
	zend_declare_typed_property(class_entry, property_sel_end_name, &property_sel_end_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_sel_end_name);

	zval property_sel_color_default_value;
	ZVAL_UNDEF(&property_sel_color_default_value);
	zend_string *property_sel_color_name = zend_string_init("sel_color", sizeof("sel_color") - 1, 1);
	zend_string *property_sel_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_sel_color_name, &property_sel_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_sel_color_class_lv_color_t, 0, 0));
	zend_string_release(property_sel_color_name);

	zval property_sel_bg_color_default_value;
	ZVAL_UNDEF(&property_sel_bg_color_default_value);
	zend_string *property_sel_bg_color_name = zend_string_init("sel_bg_color", sizeof("sel_bg_color") - 1, 1);
	zend_string *property_sel_bg_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_sel_bg_color_name, &property_sel_bg_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_sel_bg_color_class_lv_color_t, 0, 0));
	zend_string_release(property_sel_bg_color_name);

	zval property_text_length_default_value;
	ZVAL_LONG(&property_text_length_default_value, 0);
	zend_string *property_text_length_name = zend_string_init("text_length", sizeof("text_length") - 1, 1);
	zend_declare_typed_property(class_entry, property_text_length_name, &property_text_length_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_text_length_name);

	zval property_align_default_value;
	ZVAL_LONG(&property_align_default_value, 0);
	zend_string *property_align_name = zend_string_init("align", sizeof("align") - 1, 1);
	zend_declare_typed_property(class_entry, property_align_name, &property_align_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_align_name);

	zval property_bidi_dir_default_value;
	ZVAL_LONG(&property_bidi_dir_default_value, 0);
	zend_string *property_bidi_dir_name = zend_string_init("bidi_dir", sizeof("bidi_dir") - 1, 1);
	zend_declare_typed_property(class_entry, property_bidi_dir_name, &property_bidi_dir_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_bidi_dir_name);

	zval property_opa_default_value;
	ZVAL_LONG(&property_opa_default_value, 0);
	zend_string *property_opa_name = zend_string_init("opa", sizeof("opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_opa_name, &property_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_opa_name);

	zval property_outline_stroke_opa_default_value;
	ZVAL_LONG(&property_outline_stroke_opa_default_value, 0);
	zend_string *property_outline_stroke_opa_name = zend_string_init("outline_stroke_opa", sizeof("outline_stroke_opa") - 1, 1);
	zend_declare_typed_property(class_entry, property_outline_stroke_opa_name, &property_outline_stroke_opa_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_outline_stroke_opa_name);

	zval property_decor_default_value;
	ZVAL_LONG(&property_decor_default_value, 0);
	zend_string *property_decor_name = zend_string_init("decor", sizeof("decor") - 1, 1);
	zend_declare_typed_property(class_entry, property_decor_name, &property_decor_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_decor_name);

	zval property_flag_default_value;
	ZVAL_LONG(&property_flag_default_value, 0);
	zend_string *property_flag_name = zend_string_init("flag", sizeof("flag") - 1, 1);
	zend_declare_typed_property(class_entry, property_flag_name, &property_flag_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_flag_name);

	zval property_text_local_default_value;
	ZVAL_LONG(&property_text_local_default_value, 0);
	zend_string *property_text_local_name = zend_string_init("text_local", sizeof("text_local") - 1, 1);
	zend_declare_typed_property(class_entry, property_text_local_name, &property_text_local_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_text_local_name);

	zval property_text_static_default_value;
	ZVAL_LONG(&property_text_static_default_value, 0);
	zend_string *property_text_static_name = zend_string_init("text_static", sizeof("text_static") - 1, 1);
	zend_declare_typed_property(class_entry, property_text_static_name, &property_text_static_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_text_static_name);

	zval property_has_bided_default_value;
	ZVAL_LONG(&property_has_bided_default_value, 0);
	zend_string *property_has_bided_name = zend_string_init("has_bided", sizeof("has_bided") - 1, 1);
	zend_declare_typed_property(class_entry, property_has_bided_name, &property_has_bided_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_has_bided_name);

	zval property_outline_stroke_color_default_value;
	ZVAL_UNDEF(&property_outline_stroke_color_default_value);
	zend_string *property_outline_stroke_color_name = zend_string_init("outline_stroke_color", sizeof("outline_stroke_color") - 1, 1);
	zend_string *property_outline_stroke_color_class_lv_color_t = zend_string_init("lv_color_t", sizeof("lv_color_t")-1, 1);
	zend_declare_typed_property(class_entry, property_outline_stroke_color_name, &property_outline_stroke_color_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_outline_stroke_color_class_lv_color_t, 0, 0));
	zend_string_release(property_outline_stroke_color_name);

	zval property_outline_stroke_width_default_value;
	ZVAL_LONG(&property_outline_stroke_width_default_value, 0);
	zend_string *property_outline_stroke_width_name = zend_string_init("outline_stroke_width", sizeof("outline_stroke_width") - 1, 1);
	zend_declare_typed_property(class_entry, property_outline_stroke_width_name, &property_outline_stroke_width_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_outline_stroke_width_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_mask_rect_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_mask_rect_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_base_default_value;
	ZVAL_UNDEF(&property_base_default_value);
	zend_string *property_base_name = zend_string_init("base", sizeof("base") - 1, 1);
	zend_string *property_base_class_lv_draw_dsc_base_t = zend_string_init("lv_draw_dsc_base_t", sizeof("lv_draw_dsc_base_t")-1, 1);
	zend_declare_typed_property(class_entry, property_base_name, &property_base_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_base_class_lv_draw_dsc_base_t, 0, 0));
	zend_string_release(property_base_name);

	zval property_area_default_value;
	ZVAL_UNDEF(&property_area_default_value);
	zend_string *property_area_name = zend_string_init("area", sizeof("area") - 1, 1);
	zend_string *property_area_class_lv_area_t = zend_string_init("lv_area_t", sizeof("lv_area_t")-1, 1);
	zend_declare_typed_property(class_entry, property_area_name, &property_area_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_area_class_lv_area_t, 0, 0));
	zend_string_release(property_area_name);

	zval property_radius_default_value;
	ZVAL_LONG(&property_radius_default_value, 0);
	zend_string *property_radius_name = zend_string_init("radius", sizeof("radius") - 1, 1);
	zend_declare_typed_property(class_entry, property_radius_name, &property_radius_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_radius_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_image_header_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_image_header_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_cf_default_value;
	ZVAL_LONG(&property_cf_default_value, 0);
	zend_string *property_cf_name = zend_string_init("cf", sizeof("cf") - 1, 1);
	zend_declare_typed_property(class_entry, property_cf_name, &property_cf_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_cf_name);

	zval property_flags_default_value;
	ZVAL_LONG(&property_flags_default_value, 0);
	zend_string *property_flags_name = zend_string_init("flags", sizeof("flags") - 1, 1);
	zend_declare_typed_property(class_entry, property_flags_name, &property_flags_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_flags_name);

	zval property_w_default_value;
	ZVAL_LONG(&property_w_default_value, 0);
	zend_string *property_w_name = zend_string_init("w", sizeof("w") - 1, 1);
	zend_declare_typed_property(class_entry, property_w_name, &property_w_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_w_name);

	zval property_h_default_value;
	ZVAL_LONG(&property_h_default_value, 0);
	zend_string *property_h_name = zend_string_init("h", sizeof("h") - 1, 1);
	zend_declare_typed_property(class_entry, property_h_name, &property_h_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_h_name);

	zval property_stride_default_value;
	ZVAL_LONG(&property_stride_default_value, 0);
	zend_string *property_stride_name = zend_string_init("stride", sizeof("stride") - 1, 1);
	zend_declare_typed_property(class_entry, property_stride_name, &property_stride_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_stride_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_image_decoder_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_image_decoder_dsc_t", class_lv_image_decoder_dsc_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
