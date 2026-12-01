/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 69956a8a2f0ba7efad584ec55825f29d71eec787 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_set, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, area_p, lv_area_t, 0)
	ZEND_ARG_TYPE_INFO(0, x1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, x2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y2, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_copy, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dest, lv_area_t, 0)
	ZEND_ARG_OBJ_INFO(0, src, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_get_width, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, area_p, lv_area_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_area_get_height arginfo_lv_area_get_width

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_set_width, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, area_p, lv_area_t, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_set_height, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, area_p, lv_area_t, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_area_get_size arginfo_lv_area_get_width

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_increase, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
	ZEND_ARG_TYPE_INFO(0, w_extra, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, h_extra, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_move, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
	ZEND_ARG_TYPE_INFO(0, x_ofs, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y_ofs, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_area_align, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, base, lv_area_t, 0)
	ZEND_ARG_OBJ_INFO(0, to_align, lv_area_t, 0)
	ZEND_ARG_TYPE_INFO(0, align, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ofs_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ofs_y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_point_transform, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, point, lv_point_t, 0)
	ZEND_ARG_TYPE_INFO(0, angle, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, scale_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, scale_y, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pivot, lv_point_t, 0)
	ZEND_ARG_TYPE_INFO(0, zoom_first, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_point_array_transform, 0, 7, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, points, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, angle, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, scale_x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, scale_y, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, pivot, lv_point_t, 0)
	ZEND_ARG_TYPE_INFO(0, zoom_first, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_point_from_precise, 0, 1, lv_point_t, 0)
	ZEND_ARG_OBJ_INFO(0, p, lv_point_precise_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_point_to_precise, 0, 1, lv_point_precise_t, 0)
	ZEND_ARG_OBJ_INFO(0, p, lv_point_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_point_set, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, p, lv_point_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_point_precise_set, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, p, lv_point_precise_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_point_swap, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, p1, lv_point_t, 0)
	ZEND_ARG_OBJ_INFO(0, p2, lv_point_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_point_precise_swap, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, p1, lv_point_precise_t, 0)
	ZEND_ARG_OBJ_INFO(0, p2, lv_point_precise_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_pct, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_pct_to_px, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, v, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, base, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(lv_area_set);
ZEND_FUNCTION(lv_area_copy);
ZEND_FUNCTION(lv_area_get_width);
ZEND_FUNCTION(lv_area_get_height);
ZEND_FUNCTION(lv_area_set_width);
ZEND_FUNCTION(lv_area_set_height);
ZEND_FUNCTION(lv_area_get_size);
ZEND_FUNCTION(lv_area_increase);
ZEND_FUNCTION(lv_area_move);
ZEND_FUNCTION(lv_area_align);
ZEND_FUNCTION(lv_point_transform);
ZEND_FUNCTION(lv_point_array_transform);
ZEND_FUNCTION(lv_point_from_precise);
ZEND_FUNCTION(lv_point_to_precise);
ZEND_FUNCTION(lv_point_set);
ZEND_FUNCTION(lv_point_precise_set);
ZEND_FUNCTION(lv_point_swap);
ZEND_FUNCTION(lv_point_precise_swap);
ZEND_FUNCTION(lv_pct);
ZEND_FUNCTION(lv_pct_to_px);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_area_set, arginfo_lv_area_set)
	ZEND_FE(lv_area_copy, arginfo_lv_area_copy)
	ZEND_FE(lv_area_get_width, arginfo_lv_area_get_width)
	ZEND_FE(lv_area_get_height, arginfo_lv_area_get_height)
	ZEND_FE(lv_area_set_width, arginfo_lv_area_set_width)
	ZEND_FE(lv_area_set_height, arginfo_lv_area_set_height)
	ZEND_FE(lv_area_get_size, arginfo_lv_area_get_size)
	ZEND_FE(lv_area_increase, arginfo_lv_area_increase)
	ZEND_FE(lv_area_move, arginfo_lv_area_move)
	ZEND_FE(lv_area_align, arginfo_lv_area_align)
	ZEND_FE(lv_point_transform, arginfo_lv_point_transform)
	ZEND_FE(lv_point_array_transform, arginfo_lv_point_array_transform)
	ZEND_FE(lv_point_from_precise, arginfo_lv_point_from_precise)
	ZEND_FE(lv_point_to_precise, arginfo_lv_point_to_precise)
	ZEND_FE(lv_point_set, arginfo_lv_point_set)
	ZEND_FE(lv_point_precise_set, arginfo_lv_point_precise_set)
	ZEND_FE(lv_point_swap, arginfo_lv_point_swap)
	ZEND_FE(lv_point_precise_swap, arginfo_lv_point_precise_swap)
	ZEND_FE(lv_pct, arginfo_lv_pct)
	ZEND_FE(lv_pct_to_px, arginfo_lv_pct_to_px)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_area_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_area_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_x1_default_value;
	ZVAL_LONG(&property_x1_default_value, 0);
	zend_string *property_x1_name = zend_string_init("x1", sizeof("x1") - 1, 1);
	zend_declare_typed_property(class_entry, property_x1_name, &property_x1_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_x1_name);

	zval property_y1_default_value;
	ZVAL_LONG(&property_y1_default_value, 0);
	zend_string *property_y1_name = zend_string_init("y1", sizeof("y1") - 1, 1);
	zend_declare_typed_property(class_entry, property_y1_name, &property_y1_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_y1_name);

	zval property_x2_default_value;
	ZVAL_LONG(&property_x2_default_value, 0);
	zend_string *property_x2_name = zend_string_init("x2", sizeof("x2") - 1, 1);
	zend_declare_typed_property(class_entry, property_x2_name, &property_x2_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_x2_name);

	zval property_y2_default_value;
	ZVAL_LONG(&property_y2_default_value, 0);
	zend_string *property_y2_name = zend_string_init("y2", sizeof("y2") - 1, 1);
	zend_declare_typed_property(class_entry, property_y2_name, &property_y2_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_y2_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_point_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_point_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_x_default_value;
	ZVAL_LONG(&property_x_default_value, 0);
	zend_string *property_x_name = zend_string_init("x", sizeof("x") - 1, 1);
	zend_declare_typed_property(class_entry, property_x_name, &property_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_x_name);

	zval property_y_default_value;
	ZVAL_LONG(&property_y_default_value, 0);
	zend_string *property_y_name = zend_string_init("y", sizeof("y") - 1, 1);
	zend_declare_typed_property(class_entry, property_y_name, &property_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_y_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_point_precise_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_point_precise_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_x_default_value;
	ZVAL_DOUBLE(&property_x_default_value, 0.0);
	zend_string *property_x_name = zend_string_init("x", sizeof("x") - 1, 1);
	zend_declare_typed_property(class_entry, property_x_name, &property_x_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_x_name);

	zval property_y_default_value;
	ZVAL_DOUBLE(&property_y_default_value, 0.0);
	zend_string *property_y_name = zend_string_init("y", sizeof("y") - 1, 1);
	zend_declare_typed_property(class_entry, property_y_name, &property_y_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_DOUBLE));
	zend_string_release(property_y_name);

	return class_entry;
}
