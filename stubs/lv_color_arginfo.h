/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 40e002c437c824ef9065aba7b32256542a9fdc83 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color_format_get_bpp, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cf, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_color_format_get_size arginfo_lv_color_format_get_bpp

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color_format_has_alpha, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, src_cf, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_to_32, 0, 2, lv_color32_t, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, opa, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color_to_int, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_color_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color_eq, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, c1, lv_color_t, 0)
	ZEND_ARG_OBJ_INFO(0, c2, lv_color_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color32_eq, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, c1, lv_color32_t, 0)
	ZEND_ARG_OBJ_INFO(0, c2, lv_color32_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_hex, 0, 1, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, c, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_make, 0, 3, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, r, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, g, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color32_make, 0, 4, lv_color32_t, 0)
	ZEND_ARG_TYPE_INFO(0, r, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, g, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, b, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_color_hex3 arginfo_lv_color_hex

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color_to_u16, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_color_to_u32 arginfo_lv_color_to_u16

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color_16_16_mix, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, c1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, c2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, mix, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_lighten, 0, 2, lv_color_t, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, lvl, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_color_darken arginfo_lv_color_lighten

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_hsv_to_rgb, 0, 3, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, v, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_rgb_to_hsv, 0, 3, lv_color_hsv_t, 0)
	ZEND_ARG_TYPE_INFO(0, r8, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, g8, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, b8, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_to_hsv, 0, 1, lv_color_hsv_t, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_white, 0, 0, lv_color_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_color_black arginfo_lv_color_white

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color_premultiply, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_color32_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color16_premultiply, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_color16_t, 0)
	ZEND_ARG_TYPE_INFO(0, a, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_color_luminance arginfo_lv_color_to_int

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color16_luminance, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_color16_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_color32_luminance, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_color32_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_mix, 0, 3, lv_color_t, 0)
	ZEND_ARG_OBJ_INFO(0, c1, lv_color_t, 0)
	ZEND_ARG_OBJ_INFO(0, c2, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, mix, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_color_mix32, 0, 2, lv_color32_t, 0)
	ZEND_ARG_OBJ_INFO(0, fg, lv_color32_t, 0)
	ZEND_ARG_OBJ_INFO(0, bg, lv_color32_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_color_mix32_premultiplied arginfo_lv_color_mix32

#define arginfo_lv_color_brightness arginfo_lv_color_to_int

#define arginfo_lv_color_over32 arginfo_lv_color_mix32

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_palette_main, 0, 1, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, p, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_palette_lighten, 0, 2, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, p, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lvl, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_palette_darken arginfo_lv_palette_lighten

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_grad_init_stops, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, grad, lv_grad_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, colors, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, opa, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, fracs, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, num_stops, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_grad_horizontal_init, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_grad_dsc_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_grad_vertical_init arginfo_lv_grad_horizontal_init

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_grad_linear_init, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_grad_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, from_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, from_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, to_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, to_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, extend, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_grad_radial_init, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_grad_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, center_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, center_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, to_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, to_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, extend, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_grad_radial_set_focal, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_grad_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, center_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, center_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, radius, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_grad_conical_init, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_grad_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, center_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, center_y, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, start_angle, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, end_angle, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, extend, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(lv_color_format_get_bpp);
ZEND_FUNCTION(lv_color_format_get_size);
ZEND_FUNCTION(lv_color_format_has_alpha);
ZEND_FUNCTION(lv_color_to_32);
ZEND_FUNCTION(lv_color_to_int);
ZEND_FUNCTION(lv_color_eq);
ZEND_FUNCTION(lv_color32_eq);
ZEND_FUNCTION(lv_color_hex);
ZEND_FUNCTION(lv_color_make);
ZEND_FUNCTION(lv_color32_make);
ZEND_FUNCTION(lv_color_hex3);
ZEND_FUNCTION(lv_color_to_u16);
ZEND_FUNCTION(lv_color_to_u32);
ZEND_FUNCTION(lv_color_16_16_mix);
ZEND_FUNCTION(lv_color_lighten);
ZEND_FUNCTION(lv_color_darken);
ZEND_FUNCTION(lv_color_hsv_to_rgb);
ZEND_FUNCTION(lv_color_rgb_to_hsv);
ZEND_FUNCTION(lv_color_to_hsv);
ZEND_FUNCTION(lv_color_white);
ZEND_FUNCTION(lv_color_black);
ZEND_FUNCTION(lv_color_premultiply);
ZEND_FUNCTION(lv_color16_premultiply);
ZEND_FUNCTION(lv_color_luminance);
ZEND_FUNCTION(lv_color16_luminance);
ZEND_FUNCTION(lv_color32_luminance);
ZEND_FUNCTION(lv_color_mix);
ZEND_FUNCTION(lv_color_mix32);
ZEND_FUNCTION(lv_color_mix32_premultiplied);
ZEND_FUNCTION(lv_color_brightness);
ZEND_FUNCTION(lv_color_over32);
ZEND_FUNCTION(lv_palette_main);
ZEND_FUNCTION(lv_palette_lighten);
ZEND_FUNCTION(lv_palette_darken);
ZEND_FUNCTION(lv_grad_init_stops);
ZEND_FUNCTION(lv_grad_horizontal_init);
ZEND_FUNCTION(lv_grad_vertical_init);
ZEND_FUNCTION(lv_grad_linear_init);
ZEND_FUNCTION(lv_grad_radial_init);
ZEND_FUNCTION(lv_grad_radial_set_focal);
ZEND_FUNCTION(lv_grad_conical_init);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_color_format_get_bpp, arginfo_lv_color_format_get_bpp)
	ZEND_FE(lv_color_format_get_size, arginfo_lv_color_format_get_size)
	ZEND_FE(lv_color_format_has_alpha, arginfo_lv_color_format_has_alpha)
	ZEND_FE(lv_color_to_32, arginfo_lv_color_to_32)
	ZEND_FE(lv_color_to_int, arginfo_lv_color_to_int)
	ZEND_FE(lv_color_eq, arginfo_lv_color_eq)
	ZEND_FE(lv_color32_eq, arginfo_lv_color32_eq)
	ZEND_FE(lv_color_hex, arginfo_lv_color_hex)
	ZEND_FE(lv_color_make, arginfo_lv_color_make)
	ZEND_FE(lv_color32_make, arginfo_lv_color32_make)
	ZEND_FE(lv_color_hex3, arginfo_lv_color_hex3)
	ZEND_FE(lv_color_to_u16, arginfo_lv_color_to_u16)
	ZEND_FE(lv_color_to_u32, arginfo_lv_color_to_u32)
	ZEND_FE(lv_color_16_16_mix, arginfo_lv_color_16_16_mix)
	ZEND_FE(lv_color_lighten, arginfo_lv_color_lighten)
	ZEND_FE(lv_color_darken, arginfo_lv_color_darken)
	ZEND_FE(lv_color_hsv_to_rgb, arginfo_lv_color_hsv_to_rgb)
	ZEND_FE(lv_color_rgb_to_hsv, arginfo_lv_color_rgb_to_hsv)
	ZEND_FE(lv_color_to_hsv, arginfo_lv_color_to_hsv)
	ZEND_FE(lv_color_white, arginfo_lv_color_white)
	ZEND_FE(lv_color_black, arginfo_lv_color_black)
	ZEND_FE(lv_color_premultiply, arginfo_lv_color_premultiply)
	ZEND_FE(lv_color16_premultiply, arginfo_lv_color16_premultiply)
	ZEND_FE(lv_color_luminance, arginfo_lv_color_luminance)
	ZEND_FE(lv_color16_luminance, arginfo_lv_color16_luminance)
	ZEND_FE(lv_color32_luminance, arginfo_lv_color32_luminance)
	ZEND_FE(lv_color_mix, arginfo_lv_color_mix)
	ZEND_FE(lv_color_mix32, arginfo_lv_color_mix32)
	ZEND_FE(lv_color_mix32_premultiplied, arginfo_lv_color_mix32_premultiplied)
	ZEND_FE(lv_color_brightness, arginfo_lv_color_brightness)
	ZEND_FE(lv_color_over32, arginfo_lv_color_over32)
	ZEND_FE(lv_palette_main, arginfo_lv_palette_main)
	ZEND_FE(lv_palette_lighten, arginfo_lv_palette_lighten)
	ZEND_FE(lv_palette_darken, arginfo_lv_palette_darken)
	ZEND_FE(lv_grad_init_stops, arginfo_lv_grad_init_stops)
	ZEND_FE(lv_grad_horizontal_init, arginfo_lv_grad_horizontal_init)
	ZEND_FE(lv_grad_vertical_init, arginfo_lv_grad_vertical_init)
	ZEND_FE(lv_grad_linear_init, arginfo_lv_grad_linear_init)
	ZEND_FE(lv_grad_radial_init, arginfo_lv_grad_radial_init)
	ZEND_FE(lv_grad_radial_set_focal, arginfo_lv_grad_radial_set_focal)
	ZEND_FE(lv_grad_conical_init, arginfo_lv_grad_conical_init)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_color_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_color_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_blue_default_value;
	ZVAL_LONG(&property_blue_default_value, 0);
	zend_string *property_blue_name = zend_string_init("blue", sizeof("blue") - 1, 1);
	zend_declare_typed_property(class_entry, property_blue_name, &property_blue_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_blue_name);

	zval property_green_default_value;
	ZVAL_LONG(&property_green_default_value, 0);
	zend_string *property_green_name = zend_string_init("green", sizeof("green") - 1, 1);
	zend_declare_typed_property(class_entry, property_green_name, &property_green_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_green_name);

	zval property_red_default_value;
	ZVAL_LONG(&property_red_default_value, 0);
	zend_string *property_red_name = zend_string_init("red", sizeof("red") - 1, 1);
	zend_declare_typed_property(class_entry, property_red_name, &property_red_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_red_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_color32_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_color32_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_blue_default_value;
	ZVAL_LONG(&property_blue_default_value, 0);
	zend_string *property_blue_name = zend_string_init("blue", sizeof("blue") - 1, 1);
	zend_declare_typed_property(class_entry, property_blue_name, &property_blue_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_blue_name);

	zval property_green_default_value;
	ZVAL_LONG(&property_green_default_value, 0);
	zend_string *property_green_name = zend_string_init("green", sizeof("green") - 1, 1);
	zend_declare_typed_property(class_entry, property_green_name, &property_green_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_green_name);

	zval property_red_default_value;
	ZVAL_LONG(&property_red_default_value, 0);
	zend_string *property_red_name = zend_string_init("red", sizeof("red") - 1, 1);
	zend_declare_typed_property(class_entry, property_red_name, &property_red_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_red_name);

	zval property_alpha_default_value;
	ZVAL_LONG(&property_alpha_default_value, 0);
	zend_string *property_alpha_name = zend_string_init("alpha", sizeof("alpha") - 1, 1);
	zend_declare_typed_property(class_entry, property_alpha_name, &property_alpha_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_alpha_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_color16_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_color16_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_blue_default_value;
	ZVAL_LONG(&property_blue_default_value, 0);
	zend_string *property_blue_name = zend_string_init("blue", sizeof("blue") - 1, 1);
	zend_declare_typed_property(class_entry, property_blue_name, &property_blue_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_blue_name);

	zval property_green_default_value;
	ZVAL_LONG(&property_green_default_value, 0);
	zend_string *property_green_name = zend_string_init("green", sizeof("green") - 1, 1);
	zend_declare_typed_property(class_entry, property_green_name, &property_green_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_green_name);

	zval property_red_default_value;
	ZVAL_LONG(&property_red_default_value, 0);
	zend_string *property_red_name = zend_string_init("red", sizeof("red") - 1, 1);
	zend_declare_typed_property(class_entry, property_red_name, &property_red_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_red_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_color_hsv_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_color_hsv_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_h_default_value;
	ZVAL_LONG(&property_h_default_value, 0);
	zend_string *property_h_name = zend_string_init("h", sizeof("h") - 1, 1);
	zend_declare_typed_property(class_entry, property_h_name, &property_h_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_h_name);

	zval property_s_default_value;
	ZVAL_LONG(&property_s_default_value, 0);
	zend_string *property_s_name = zend_string_init("s", sizeof("s") - 1, 1);
	zend_declare_typed_property(class_entry, property_s_name, &property_s_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_s_name);

	zval property_v_default_value;
	ZVAL_LONG(&property_v_default_value, 0);
	zend_string *property_v_name = zend_string_init("v", sizeof("v") - 1, 1);
	zend_declare_typed_property(class_entry, property_v_name, &property_v_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_v_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_grad_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_grad_dsc_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
