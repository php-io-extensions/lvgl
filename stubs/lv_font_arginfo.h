/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: f5157f751fafea5bcb62cd77b4736787ff177fe9 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_font_get_glyph_width, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, font, lv_font_t, 0)
	ZEND_ARG_TYPE_INFO(0, letter, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, letter_next, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_font_get_line_height, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, font, lv_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_font_set_kerning, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font, lv_font_t, 0)
	ZEND_ARG_TYPE_INFO(0, kerning, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_font_get_default, 0, 0, lv_font_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_freetype_init, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, max_glyph_cnt, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_freetype_uninit, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_freetype_init_font_info, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font_info, lv_font_info_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_freetype_font_create_with_info, 0, 1, lv_font_t, 1)
	ZEND_ARG_OBJ_INFO(0, font_info, lv_font_info_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_freetype_font_create, 0, 4, lv_font_t, 1)
	ZEND_ARG_TYPE_INFO(0, pathname, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, render_mode, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, style, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_freetype_font_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font, lv_font_t, 1)
ZEND_END_ARG_INFO()

#define arginfo_lv_freetype_outline_get_scale arginfo_lv_font_get_line_height

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_freetype_is_outline_font, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, font, lv_font_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_tiny_ttf_create_file, 0, 2, lv_font_t, 1)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, font_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_tiny_ttf_create_file_ex, 0, 4, lv_font_t, 1)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, font_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, kerning, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cache_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_tiny_ttf_create_data, 0, 3, lv_font_t, 1)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, data_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, font_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_tiny_ttf_create_data_ex, 0, 5, lv_font_t, 1)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, data_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, font_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, kerning, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cache_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_tiny_ttf_set_size, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, font, lv_font_t, 0)
	ZEND_ARG_TYPE_INFO(0, font_size, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_tiny_ttf_destroy arginfo_lv_freetype_font_delete

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_text_get_size, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, size_res, lv_point_t, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, font, lv_font_t, 1)
	ZEND_ARG_TYPE_INFO(0, letter_space, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, line_space, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, max_width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, flag, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_lv_font_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_font_t_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_font_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(lv_font_get_glyph_width);
ZEND_FUNCTION(lv_font_get_line_height);
ZEND_FUNCTION(lv_font_set_kerning);
ZEND_FUNCTION(lv_font_get_default);
ZEND_FUNCTION(lv_freetype_init);
ZEND_FUNCTION(lv_freetype_uninit);
ZEND_FUNCTION(lv_freetype_init_font_info);
ZEND_FUNCTION(lv_freetype_font_create_with_info);
ZEND_FUNCTION(lv_freetype_font_create);
ZEND_FUNCTION(lv_freetype_font_delete);
ZEND_FUNCTION(lv_freetype_outline_get_scale);
ZEND_FUNCTION(lv_freetype_is_outline_font);
ZEND_FUNCTION(lv_tiny_ttf_create_file);
ZEND_FUNCTION(lv_tiny_ttf_create_file_ex);
ZEND_FUNCTION(lv_tiny_ttf_create_data);
ZEND_FUNCTION(lv_tiny_ttf_create_data_ex);
ZEND_FUNCTION(lv_tiny_ttf_set_size);
ZEND_FUNCTION(lv_tiny_ttf_destroy);
ZEND_FUNCTION(lv_text_get_size);
ZEND_METHOD(lv_font_t, __construct);
ZEND_METHOD(lv_font_t, pointer);
ZEND_METHOD(lv_font_t, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_font_get_glyph_width, arginfo_lv_font_get_glyph_width)
	ZEND_FE(lv_font_get_line_height, arginfo_lv_font_get_line_height)
	ZEND_FE(lv_font_set_kerning, arginfo_lv_font_set_kerning)
	ZEND_FE(lv_font_get_default, arginfo_lv_font_get_default)
	ZEND_FE(lv_freetype_init, arginfo_lv_freetype_init)
	ZEND_FE(lv_freetype_uninit, arginfo_lv_freetype_uninit)
	ZEND_FE(lv_freetype_init_font_info, arginfo_lv_freetype_init_font_info)
	ZEND_FE(lv_freetype_font_create_with_info, arginfo_lv_freetype_font_create_with_info)
	ZEND_FE(lv_freetype_font_create, arginfo_lv_freetype_font_create)
	ZEND_FE(lv_freetype_font_delete, arginfo_lv_freetype_font_delete)
	ZEND_FE(lv_freetype_outline_get_scale, arginfo_lv_freetype_outline_get_scale)
	ZEND_FE(lv_freetype_is_outline_font, arginfo_lv_freetype_is_outline_font)
	ZEND_FE(lv_tiny_ttf_create_file, arginfo_lv_tiny_ttf_create_file)
	ZEND_FE(lv_tiny_ttf_create_file_ex, arginfo_lv_tiny_ttf_create_file_ex)
	ZEND_FE(lv_tiny_ttf_create_data, arginfo_lv_tiny_ttf_create_data)
	ZEND_FE(lv_tiny_ttf_create_data_ex, arginfo_lv_tiny_ttf_create_data_ex)
	ZEND_FE(lv_tiny_ttf_set_size, arginfo_lv_tiny_ttf_set_size)
	ZEND_FE(lv_tiny_ttf_destroy, arginfo_lv_tiny_ttf_destroy)
	ZEND_FE(lv_text_get_size, arginfo_lv_text_get_size)
	ZEND_FE_END
};

static const zend_function_entry class_lv_font_t_methods[] = {
	ZEND_ME(lv_font_t, __construct, arginfo_class_lv_font_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_font_t, pointer, arginfo_class_lv_font_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_font_t, fromPointer, arginfo_class_lv_font_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_font_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_font_t", class_lv_font_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_line_height_default_value;
	ZVAL_UNDEF(&property_line_height_default_value);
	zend_string *property_line_height_name = zend_string_init("line_height", sizeof("line_height") - 1, 1);
	zend_declare_typed_property(class_entry, property_line_height_name, &property_line_height_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_line_height_name);

	zval property_base_line_default_value;
	ZVAL_UNDEF(&property_base_line_default_value);
	zend_string *property_base_line_name = zend_string_init("base_line", sizeof("base_line") - 1, 1);
	zend_declare_typed_property(class_entry, property_base_line_name, &property_base_line_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_base_line_name);

	zval property_cap_height_default_value;
	ZVAL_UNDEF(&property_cap_height_default_value);
	zend_string *property_cap_height_name = zend_string_init("cap_height", sizeof("cap_height") - 1, 1);
	zend_declare_typed_property(class_entry, property_cap_height_name, &property_cap_height_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_cap_height_name);

	zval property_x_height_default_value;
	ZVAL_UNDEF(&property_x_height_default_value);
	zend_string *property_x_height_name = zend_string_init("x_height", sizeof("x_height") - 1, 1);
	zend_declare_typed_property(class_entry, property_x_height_name, &property_x_height_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_x_height_name);

	zval property_underline_position_default_value;
	ZVAL_UNDEF(&property_underline_position_default_value);
	zend_string *property_underline_position_name = zend_string_init("underline_position", sizeof("underline_position") - 1, 1);
	zend_declare_typed_property(class_entry, property_underline_position_name, &property_underline_position_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_underline_position_name);

	zval property_underline_thickness_default_value;
	ZVAL_UNDEF(&property_underline_thickness_default_value);
	zend_string *property_underline_thickness_name = zend_string_init("underline_thickness", sizeof("underline_thickness") - 1, 1);
	zend_declare_typed_property(class_entry, property_underline_thickness_name, &property_underline_thickness_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_underline_thickness_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_font_info_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_font_info_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_name_default_value;
	ZVAL_NULL(&property_name_default_value);
	zend_string *property_name_name = zend_string_init("name", sizeof("name") - 1, 1);
	zend_declare_typed_property(class_entry, property_name_name, &property_name_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release(property_name_name);

	zval property_size_default_value;
	ZVAL_LONG(&property_size_default_value, 0);
	zend_string *property_size_name = zend_string_init("size", sizeof("size") - 1, 1);
	zend_declare_typed_property(class_entry, property_size_name, &property_size_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_size_name);

	zval property_render_mode_default_value;
	ZVAL_LONG(&property_render_mode_default_value, 0);
	zend_string *property_render_mode_name = zend_string_init("render_mode", sizeof("render_mode") - 1, 1);
	zend_declare_typed_property(class_entry, property_render_mode_name, &property_render_mode_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_render_mode_name);

	zval property_style_default_value;
	ZVAL_LONG(&property_style_default_value, 0);
	zend_string *property_style_name = zend_string_init("style", sizeof("style") - 1, 1);
	zend_declare_typed_property(class_entry, property_style_name, &property_style_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_style_name);

	zval property_weight_default_value;
	ZVAL_LONG(&property_weight_default_value, 0);
	zend_string *property_weight_name = zend_string_init("weight", sizeof("weight") - 1, 1);
	zend_declare_typed_property(class_entry, property_weight_name, &property_weight_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_weight_name);

	zval property_kerning_default_value;
	ZVAL_LONG(&property_kerning_default_value, 0);
	zend_string *property_kerning_name = zend_string_init("kerning", sizeof("kerning") - 1, 1);
	zend_declare_typed_property(class_entry, property_kerning_name, &property_kerning_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_kerning_name);

	return class_entry;
}
