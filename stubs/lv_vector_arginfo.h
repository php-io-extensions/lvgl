/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 27accb7bbcf14ba984983532efa52316830a80c4 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_identity, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_translate, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, tx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_scale, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, scale_x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, scale_y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_rotate, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, degree, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_skew, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_TYPE_INFO(0, skew_x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, skew_y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_multiply, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, mul, lv_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_inverse, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, m, lv_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_matrix_transform_precise_point, 0, 2, lv_point_precise_t, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, point, lv_point_precise_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_matrix_transform_area, 0, 2, lv_area_t, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_is_identity, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_matrix_is_identity_or_translation arginfo_lv_matrix_is_identity

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_transpose, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, src, lv_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, dst, lv_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_transform_point, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, point, lv_fpoint_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_matrix_transform_path, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_vector_path_create, 0, 1, lv_vector_path_t, 1)
	ZEND_ARG_TYPE_INFO(0, quality, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_copy, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, target_path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_clear, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_vector_path_delete arginfo_lv_vector_path_clear

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_move_to, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, p, lv_fpoint_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_vector_path_line_to arginfo_lv_vector_path_move_to

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_quad_to, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, p1, lv_fpoint_t, 0)
	ZEND_ARG_OBJ_INFO(0, p2, lv_fpoint_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_cubic_to, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, p1, lv_fpoint_t, 0)
	ZEND_ARG_OBJ_INFO(0, p2, lv_fpoint_t, 0)
	ZEND_ARG_OBJ_INFO(0, p3, lv_fpoint_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_arc_to, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_TYPE_INFO(0, radius_x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, radius_y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, rotate_angle, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, large_arc, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, clockwise, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, p, lv_fpoint_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_vector_path_close arginfo_lv_vector_path_clear

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_append_segments, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_TYPE_INFO(0, kinds, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, segments, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, numbers, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_get_bounding, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_append_rectangle, 0, 7, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, rx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ry, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_append_rect, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, rect, lv_area_t, 0)
	ZEND_ARG_TYPE_INFO(0, rx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ry, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_append_circle, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_fpoint_t, 0)
	ZEND_ARG_TYPE_INFO(0, rx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ry, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_append_arc, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, c, lv_fpoint_t, 0)
	ZEND_ARG_TYPE_INFO(0, radius, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, start_angle, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, sweep, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, pie, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_vector_path_append_path, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
	ZEND_ARG_OBJ_INFO(0, subpath, lv_vector_path_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_draw_vector_dsc_create, 0, 1, lv_draw_vector_dsc_t, 1)
	ZEND_ARG_OBJ_INFO(0, layer, lv_layer_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_transform, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, matrix, lv_matrix_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_blend_mode, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, blend, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_color32, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color32_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_color, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, color, lv_color_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_opa, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, opa, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_rule, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, rule, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_units, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, units, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_image, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, img_dsc, lv_draw_image_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_linear_gradient, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, x1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y1, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, x2, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, y2, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_radial_gradient, 0, 4, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, cx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, cy, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, radius, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_gradient_spread, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, spread, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_fill_gradient_color_stops, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, stops, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_vector_dsc_set_fill_transform arginfo_lv_draw_vector_dsc_set_transform

#define arginfo_lv_draw_vector_dsc_set_stroke_color32 arginfo_lv_draw_vector_dsc_set_fill_color32

#define arginfo_lv_draw_vector_dsc_set_stroke_color arginfo_lv_draw_vector_dsc_set_fill_color

#define arginfo_lv_draw_vector_dsc_set_stroke_opa arginfo_lv_draw_vector_dsc_set_fill_opa

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_stroke_width, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_stroke_dash, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, dash_pattern, IS_ARRAY, 1)
	ZEND_ARG_TYPE_INFO(0, dash_count, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_stroke_cap, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, cap, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_stroke_join, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, join, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_set_stroke_miter_limit, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, miter_limit, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_vector_dsc_set_stroke_linear_gradient arginfo_lv_draw_vector_dsc_set_fill_linear_gradient

#define arginfo_lv_draw_vector_dsc_set_stroke_radial_gradient arginfo_lv_draw_vector_dsc_set_fill_radial_gradient

#define arginfo_lv_draw_vector_dsc_set_stroke_gradient_spread arginfo_lv_draw_vector_dsc_set_fill_gradient_spread

#define arginfo_lv_draw_vector_dsc_set_stroke_gradient_color_stops arginfo_lv_draw_vector_dsc_set_fill_gradient_color_stops

#define arginfo_lv_draw_vector_dsc_set_stroke_transform arginfo_lv_draw_vector_dsc_set_transform

#define arginfo_lv_draw_vector_dsc_identity arginfo_lv_draw_vector_dsc_delete

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_scale, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, scale_x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, scale_y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_rotate, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, degree, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_translate, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, tx, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, ty, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_skew, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_TYPE_INFO(0, skew_x, IS_DOUBLE, 0)
	ZEND_ARG_TYPE_INFO(0, skew_y, IS_DOUBLE, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_add_path, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, path, lv_vector_path_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_draw_vector_dsc_clear_area, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_draw_vector_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, rect, lv_area_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_draw_vector arginfo_lv_draw_vector_dsc_delete

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_lv_vector_path_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_vector_path_t_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_vector_path_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_lv_draw_vector_dsc_t___construct arginfo_class_lv_vector_path_t___construct

#define arginfo_class_lv_draw_vector_dsc_t_pointer arginfo_class_lv_vector_path_t_pointer

#define arginfo_class_lv_draw_vector_dsc_t_fromPointer arginfo_class_lv_vector_path_t_fromPointer

ZEND_FUNCTION(lv_matrix_identity);
ZEND_FUNCTION(lv_matrix_translate);
ZEND_FUNCTION(lv_matrix_scale);
ZEND_FUNCTION(lv_matrix_rotate);
ZEND_FUNCTION(lv_matrix_skew);
ZEND_FUNCTION(lv_matrix_multiply);
ZEND_FUNCTION(lv_matrix_inverse);
ZEND_FUNCTION(lv_matrix_transform_precise_point);
ZEND_FUNCTION(lv_matrix_transform_area);
ZEND_FUNCTION(lv_matrix_is_identity);
ZEND_FUNCTION(lv_matrix_is_identity_or_translation);
ZEND_FUNCTION(lv_matrix_transpose);
ZEND_FUNCTION(lv_matrix_transform_point);
ZEND_FUNCTION(lv_matrix_transform_path);
ZEND_FUNCTION(lv_vector_path_create);
ZEND_FUNCTION(lv_vector_path_copy);
ZEND_FUNCTION(lv_vector_path_clear);
ZEND_FUNCTION(lv_vector_path_delete);
ZEND_FUNCTION(lv_vector_path_move_to);
ZEND_FUNCTION(lv_vector_path_line_to);
ZEND_FUNCTION(lv_vector_path_quad_to);
ZEND_FUNCTION(lv_vector_path_cubic_to);
ZEND_FUNCTION(lv_vector_path_arc_to);
ZEND_FUNCTION(lv_vector_path_close);
ZEND_FUNCTION(lv_vector_path_append_segments);
ZEND_FUNCTION(lv_vector_path_get_bounding);
ZEND_FUNCTION(lv_vector_path_append_rectangle);
ZEND_FUNCTION(lv_vector_path_append_rect);
ZEND_FUNCTION(lv_vector_path_append_circle);
ZEND_FUNCTION(lv_vector_path_append_arc);
ZEND_FUNCTION(lv_vector_path_append_path);
ZEND_FUNCTION(lv_draw_vector_dsc_create);
ZEND_FUNCTION(lv_draw_vector_dsc_delete);
ZEND_FUNCTION(lv_draw_vector_dsc_set_transform);
ZEND_FUNCTION(lv_draw_vector_dsc_set_blend_mode);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_color32);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_color);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_opa);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_rule);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_units);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_image);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_linear_gradient);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_radial_gradient);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_gradient_spread);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_gradient_color_stops);
ZEND_FUNCTION(lv_draw_vector_dsc_set_fill_transform);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_color32);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_color);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_opa);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_width);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_dash);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_cap);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_join);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_miter_limit);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_linear_gradient);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_radial_gradient);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_gradient_spread);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_gradient_color_stops);
ZEND_FUNCTION(lv_draw_vector_dsc_set_stroke_transform);
ZEND_FUNCTION(lv_draw_vector_dsc_identity);
ZEND_FUNCTION(lv_draw_vector_dsc_scale);
ZEND_FUNCTION(lv_draw_vector_dsc_rotate);
ZEND_FUNCTION(lv_draw_vector_dsc_translate);
ZEND_FUNCTION(lv_draw_vector_dsc_skew);
ZEND_FUNCTION(lv_draw_vector_dsc_add_path);
ZEND_FUNCTION(lv_draw_vector_dsc_clear_area);
ZEND_FUNCTION(lv_draw_vector);
ZEND_METHOD(lv_vector_path_t, __construct);
ZEND_METHOD(lv_vector_path_t, pointer);
ZEND_METHOD(lv_vector_path_t, fromPointer);
ZEND_METHOD(lv_draw_vector_dsc_t, __construct);
ZEND_METHOD(lv_draw_vector_dsc_t, pointer);
ZEND_METHOD(lv_draw_vector_dsc_t, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_matrix_identity, arginfo_lv_matrix_identity)
	ZEND_FE(lv_matrix_translate, arginfo_lv_matrix_translate)
	ZEND_FE(lv_matrix_scale, arginfo_lv_matrix_scale)
	ZEND_FE(lv_matrix_rotate, arginfo_lv_matrix_rotate)
	ZEND_FE(lv_matrix_skew, arginfo_lv_matrix_skew)
	ZEND_FE(lv_matrix_multiply, arginfo_lv_matrix_multiply)
	ZEND_FE(lv_matrix_inverse, arginfo_lv_matrix_inverse)
	ZEND_FE(lv_matrix_transform_precise_point, arginfo_lv_matrix_transform_precise_point)
	ZEND_FE(lv_matrix_transform_area, arginfo_lv_matrix_transform_area)
	ZEND_FE(lv_matrix_is_identity, arginfo_lv_matrix_is_identity)
	ZEND_FE(lv_matrix_is_identity_or_translation, arginfo_lv_matrix_is_identity_or_translation)
	ZEND_FE(lv_matrix_transpose, arginfo_lv_matrix_transpose)
	ZEND_FE(lv_matrix_transform_point, arginfo_lv_matrix_transform_point)
	ZEND_FE(lv_matrix_transform_path, arginfo_lv_matrix_transform_path)
	ZEND_FE(lv_vector_path_create, arginfo_lv_vector_path_create)
	ZEND_FE(lv_vector_path_copy, arginfo_lv_vector_path_copy)
	ZEND_FE(lv_vector_path_clear, arginfo_lv_vector_path_clear)
	ZEND_FE(lv_vector_path_delete, arginfo_lv_vector_path_delete)
	ZEND_FE(lv_vector_path_move_to, arginfo_lv_vector_path_move_to)
	ZEND_FE(lv_vector_path_line_to, arginfo_lv_vector_path_line_to)
	ZEND_FE(lv_vector_path_quad_to, arginfo_lv_vector_path_quad_to)
	ZEND_FE(lv_vector_path_cubic_to, arginfo_lv_vector_path_cubic_to)
	ZEND_FE(lv_vector_path_arc_to, arginfo_lv_vector_path_arc_to)
	ZEND_FE(lv_vector_path_close, arginfo_lv_vector_path_close)
	ZEND_FE(lv_vector_path_append_segments, arginfo_lv_vector_path_append_segments)
	ZEND_FE(lv_vector_path_get_bounding, arginfo_lv_vector_path_get_bounding)
	ZEND_FE(lv_vector_path_append_rectangle, arginfo_lv_vector_path_append_rectangle)
	ZEND_FE(lv_vector_path_append_rect, arginfo_lv_vector_path_append_rect)
	ZEND_FE(lv_vector_path_append_circle, arginfo_lv_vector_path_append_circle)
	ZEND_FE(lv_vector_path_append_arc, arginfo_lv_vector_path_append_arc)
	ZEND_FE(lv_vector_path_append_path, arginfo_lv_vector_path_append_path)
	ZEND_FE(lv_draw_vector_dsc_create, arginfo_lv_draw_vector_dsc_create)
	ZEND_FE(lv_draw_vector_dsc_delete, arginfo_lv_draw_vector_dsc_delete)
	ZEND_FE(lv_draw_vector_dsc_set_transform, arginfo_lv_draw_vector_dsc_set_transform)
	ZEND_FE(lv_draw_vector_dsc_set_blend_mode, arginfo_lv_draw_vector_dsc_set_blend_mode)
	ZEND_FE(lv_draw_vector_dsc_set_fill_color32, arginfo_lv_draw_vector_dsc_set_fill_color32)
	ZEND_FE(lv_draw_vector_dsc_set_fill_color, arginfo_lv_draw_vector_dsc_set_fill_color)
	ZEND_FE(lv_draw_vector_dsc_set_fill_opa, arginfo_lv_draw_vector_dsc_set_fill_opa)
	ZEND_FE(lv_draw_vector_dsc_set_fill_rule, arginfo_lv_draw_vector_dsc_set_fill_rule)
	ZEND_FE(lv_draw_vector_dsc_set_fill_units, arginfo_lv_draw_vector_dsc_set_fill_units)
	ZEND_FE(lv_draw_vector_dsc_set_fill_image, arginfo_lv_draw_vector_dsc_set_fill_image)
	ZEND_FE(lv_draw_vector_dsc_set_fill_linear_gradient, arginfo_lv_draw_vector_dsc_set_fill_linear_gradient)
	ZEND_FE(lv_draw_vector_dsc_set_fill_radial_gradient, arginfo_lv_draw_vector_dsc_set_fill_radial_gradient)
	ZEND_FE(lv_draw_vector_dsc_set_fill_gradient_spread, arginfo_lv_draw_vector_dsc_set_fill_gradient_spread)
	ZEND_FE(lv_draw_vector_dsc_set_fill_gradient_color_stops, arginfo_lv_draw_vector_dsc_set_fill_gradient_color_stops)
	ZEND_FE(lv_draw_vector_dsc_set_fill_transform, arginfo_lv_draw_vector_dsc_set_fill_transform)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_color32, arginfo_lv_draw_vector_dsc_set_stroke_color32)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_color, arginfo_lv_draw_vector_dsc_set_stroke_color)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_opa, arginfo_lv_draw_vector_dsc_set_stroke_opa)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_width, arginfo_lv_draw_vector_dsc_set_stroke_width)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_dash, arginfo_lv_draw_vector_dsc_set_stroke_dash)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_cap, arginfo_lv_draw_vector_dsc_set_stroke_cap)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_join, arginfo_lv_draw_vector_dsc_set_stroke_join)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_miter_limit, arginfo_lv_draw_vector_dsc_set_stroke_miter_limit)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_linear_gradient, arginfo_lv_draw_vector_dsc_set_stroke_linear_gradient)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_radial_gradient, arginfo_lv_draw_vector_dsc_set_stroke_radial_gradient)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_gradient_spread, arginfo_lv_draw_vector_dsc_set_stroke_gradient_spread)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_gradient_color_stops, arginfo_lv_draw_vector_dsc_set_stroke_gradient_color_stops)
	ZEND_FE(lv_draw_vector_dsc_set_stroke_transform, arginfo_lv_draw_vector_dsc_set_stroke_transform)
	ZEND_FE(lv_draw_vector_dsc_identity, arginfo_lv_draw_vector_dsc_identity)
	ZEND_FE(lv_draw_vector_dsc_scale, arginfo_lv_draw_vector_dsc_scale)
	ZEND_FE(lv_draw_vector_dsc_rotate, arginfo_lv_draw_vector_dsc_rotate)
	ZEND_FE(lv_draw_vector_dsc_translate, arginfo_lv_draw_vector_dsc_translate)
	ZEND_FE(lv_draw_vector_dsc_skew, arginfo_lv_draw_vector_dsc_skew)
	ZEND_FE(lv_draw_vector_dsc_add_path, arginfo_lv_draw_vector_dsc_add_path)
	ZEND_FE(lv_draw_vector_dsc_clear_area, arginfo_lv_draw_vector_dsc_clear_area)
	ZEND_FE(lv_draw_vector, arginfo_lv_draw_vector)
	ZEND_FE_END
};

static const zend_function_entry class_lv_vector_path_t_methods[] = {
	ZEND_ME(lv_vector_path_t, __construct, arginfo_class_lv_vector_path_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_vector_path_t, pointer, arginfo_class_lv_vector_path_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_vector_path_t, fromPointer, arginfo_class_lv_vector_path_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_lv_draw_vector_dsc_t_methods[] = {
	ZEND_ME(lv_draw_vector_dsc_t, __construct, arginfo_class_lv_draw_vector_dsc_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_draw_vector_dsc_t, pointer, arginfo_class_lv_draw_vector_dsc_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_draw_vector_dsc_t, fromPointer, arginfo_class_lv_draw_vector_dsc_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_fpoint_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_fpoint_t", NULL);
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

static zend_class_entry *register_class_lv_grad_stop_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_grad_stop_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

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

	zval property_frac_default_value;
	ZVAL_LONG(&property_frac_default_value, 0);
	zend_string *property_frac_name = zend_string_init("frac", sizeof("frac") - 1, 1);
	zend_declare_typed_property(class_entry, property_frac_name, &property_frac_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_frac_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_matrix_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_matrix_t", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_m_default_value;
	ZVAL_UNDEF(&property_m_default_value);
	zend_string *property_m_name = zend_string_init("m", sizeof("m") - 1, 1);
	zend_declare_typed_property(class_entry, property_m_name, &property_m_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release(property_m_name);

	return class_entry;
}

static zend_class_entry *register_class_lv_vector_path_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_vector_path_t", class_lv_vector_path_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_lv_draw_vector_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_draw_vector_dsc_t", class_lv_draw_vector_dsc_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
