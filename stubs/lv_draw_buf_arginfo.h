/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: ed8a44dca27befe26f5ec1a43f7e0de61d82484b */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_draw_buf_create, 0, 4, lv_draw_buf_t, 1)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stride, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_draw_buf_dup, 0, 1, lv_draw_buf_t, 1)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_init, 0, 7, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, draw_buf, lv_draw_buf_t, 1)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stride, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, data_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_draw_buf_reshape, 0, 5, lv_draw_buf_t, 1)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
	ZEND_ARG_TYPE_INFO(0, cf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stride, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_clear, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
	ZEND_ARG_OBJ_INFO(0, a, lv_area_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_copy, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dest, lv_draw_buf_t, 0)
	ZEND_ARG_OBJ_INFO(0, dest_area, lv_area_t, 1)
	ZEND_ARG_OBJ_INFO(0, src, lv_draw_buf_t, 0)
	ZEND_ARG_OBJ_INFO(0, src_area, lv_area_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_goto_xy, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, buf, lv_draw_buf_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_is_position_valid, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, buf, lv_draw_buf_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_adjust_stride, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, src, lv_draw_buf_t, 0)
	ZEND_ARG_TYPE_INFO(0, stride, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_premultiply, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_has_flag, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
	ZEND_ARG_TYPE_INFO(0, flag, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_set_flag, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
	ZEND_ARG_TYPE_INFO(0, flag, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_buf_clear_flag arginfo_lv_draw_buf_set_flag

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_set_palette, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color32_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_width_to_stride, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cf, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_align, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, color_format, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_buf_invalidate_cache, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, draw_buf, lv_draw_buf_t, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 1)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_buf_flush_cache arginfo_lv_draw_buf_invalidate_cache

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_lv_draw_buf_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_draw_buf_t_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_draw_buf_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(lv_draw_buf_create);
ZEND_FUNCTION(lv_draw_buf_dup);
ZEND_FUNCTION(lv_draw_buf_init);
ZEND_FUNCTION(lv_draw_buf_reshape);
ZEND_FUNCTION(lv_draw_buf_destroy);
ZEND_FUNCTION(lv_draw_buf_clear);
ZEND_FUNCTION(lv_draw_buf_copy);
ZEND_FUNCTION(lv_draw_buf_goto_xy);
ZEND_FUNCTION(lv_draw_buf_is_position_valid);
ZEND_FUNCTION(lv_draw_buf_adjust_stride);
ZEND_FUNCTION(lv_draw_buf_premultiply);
ZEND_FUNCTION(lv_draw_buf_has_flag);
ZEND_FUNCTION(lv_draw_buf_set_flag);
ZEND_FUNCTION(lv_draw_buf_clear_flag);
ZEND_FUNCTION(lv_draw_buf_set_palette);
ZEND_FUNCTION(lv_draw_buf_width_to_stride);
ZEND_FUNCTION(lv_draw_buf_align);
ZEND_FUNCTION(lv_draw_buf_invalidate_cache);
ZEND_FUNCTION(lv_draw_buf_flush_cache);
ZEND_METHOD(lv_draw_buf_t, __construct);
ZEND_METHOD(lv_draw_buf_t, pointer);
ZEND_METHOD(lv_draw_buf_t, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_draw_buf_create, arginfo_lv_draw_buf_create)
	ZEND_FE(lv_draw_buf_dup, arginfo_lv_draw_buf_dup)
	ZEND_FE(lv_draw_buf_init, arginfo_lv_draw_buf_init)
	ZEND_FE(lv_draw_buf_reshape, arginfo_lv_draw_buf_reshape)
	ZEND_FE(lv_draw_buf_destroy, arginfo_lv_draw_buf_destroy)
	ZEND_FE(lv_draw_buf_clear, arginfo_lv_draw_buf_clear)
	ZEND_FE(lv_draw_buf_copy, arginfo_lv_draw_buf_copy)
	ZEND_FE(lv_draw_buf_goto_xy, arginfo_lv_draw_buf_goto_xy)
	ZEND_FE(lv_draw_buf_is_position_valid, arginfo_lv_draw_buf_is_position_valid)
	ZEND_FE(lv_draw_buf_adjust_stride, arginfo_lv_draw_buf_adjust_stride)
	ZEND_FE(lv_draw_buf_premultiply, arginfo_lv_draw_buf_premultiply)
	ZEND_FE(lv_draw_buf_has_flag, arginfo_lv_draw_buf_has_flag)
	ZEND_FE(lv_draw_buf_set_flag, arginfo_lv_draw_buf_set_flag)
	ZEND_FE(lv_draw_buf_clear_flag, arginfo_lv_draw_buf_clear_flag)
	ZEND_FE(lv_draw_buf_set_palette, arginfo_lv_draw_buf_set_palette)
	ZEND_FE(lv_draw_buf_width_to_stride, arginfo_lv_draw_buf_width_to_stride)
	ZEND_FE(lv_draw_buf_align, arginfo_lv_draw_buf_align)
	ZEND_FE(lv_draw_buf_invalidate_cache, arginfo_lv_draw_buf_invalidate_cache)
	ZEND_FE(lv_draw_buf_flush_cache, arginfo_lv_draw_buf_flush_cache)
	ZEND_FE_END
};

static const zend_function_entry class_lv_draw_buf_t_methods[] = {
	ZEND_ME(lv_draw_buf_t, __construct, arginfo_class_lv_draw_buf_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_draw_buf_t, pointer, arginfo_class_lv_draw_buf_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_draw_buf_t, fromPointer, arginfo_class_lv_draw_buf_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_draw_buf_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_buf_t", class_lv_draw_buf_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_data_default_value;
	ZVAL_UNDEF(&property_data_default_value);
	zend_string *property_data_name = zend_string_init("data", sizeof("data") - 1, 1);
	zend_declare_typed_property(class_entry, property_data_name, &property_data_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_data_name);

	zval property_data_size_default_value;
	ZVAL_UNDEF(&property_data_size_default_value);
	zend_string *property_data_size_name = zend_string_init("data_size", sizeof("data_size") - 1, 1);
	zend_declare_typed_property(class_entry, property_data_size_name, &property_data_size_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_data_size_name);

	return class_entry;
}
