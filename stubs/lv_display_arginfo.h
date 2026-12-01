/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 1a43f7ed1e9ff07c70eb78d8e749cd3adb0e1ad1 */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_display_create, 0, 2, lv_display_t, 1)
	ZEND_ARG_TYPE_INFO(0, hor_res, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ver_res, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_set_default arginfo_lv_display_delete

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_display_get_default, 0, 0, lv_display_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_display_get_next, 0, 1, lv_display_t, 1)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_resolution, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, hor_res, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, ver_res, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_set_physical_resolution arginfo_lv_display_set_resolution

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_offset, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_rotation, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, rotation, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_dpi, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, dpi, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_get_horizontal_resolution, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_get_vertical_resolution arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_original_horizontal_resolution arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_original_vertical_resolution arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_physical_horizontal_resolution arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_physical_vertical_resolution arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_offset_x arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_offset_y arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_rotation arginfo_lv_display_get_horizontal_resolution

#define arginfo_lv_display_get_dpi arginfo_lv_display_get_horizontal_resolution

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_buffers, 0, 5, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, buf1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, render_mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_buffers_with_stride, 0, 6, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, buf1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, buf_size, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stride, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, render_mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_draw_buffers, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_OBJ_INFO(0, buf1, lv_draw_buf_t, 0)
	ZEND_ARG_OBJ_INFO(0, buf2, lv_draw_buf_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_3rd_draw_buffer, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_OBJ_INFO(0, buf3, lv_draw_buf_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_render_mode, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, render_mode, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_flush_cb, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, flush_cb, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_color_format, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, color_format, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_get_color_format, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_tile_cnt, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, tile_cnt, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_get_tile_cnt arginfo_lv_display_get_color_format

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_set_antialiasing, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, en, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_get_antialiasing, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_flush_ready arginfo_lv_display_delete

#define arginfo_lv_display_flush_is_last arginfo_lv_display_get_antialiasing

#define arginfo_lv_display_is_double_buffered arginfo_lv_display_get_antialiasing

#define arginfo_lv_display_get_render_mode arginfo_lv_display_get_color_format

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_display_get_screen_active, 0, 1, lv_obj_t, 1)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_get_screen_prev arginfo_lv_display_get_screen_active

#define arginfo_lv_display_get_layer_top arginfo_lv_display_get_screen_active

#define arginfo_lv_display_get_layer_sys arginfo_lv_display_get_screen_active

#define arginfo_lv_display_get_layer_bottom arginfo_lv_display_get_screen_active

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_display_add_event_cb, 0, 4, lv_event_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, event_cb, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, filter, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_get_event_count arginfo_lv_display_get_color_format

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_remove_event, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_get_inactive_time arginfo_lv_display_get_horizontal_resolution

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_trigger_activity, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_enable_invalidation, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
	ZEND_ARG_TYPE_INFO(0, en, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_is_invalidation_enabled, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_display_get_buf_active, 0, 1, lv_draw_buf_t, 1)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_rotate_area, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_display_get_draw_buf_size arginfo_lv_display_get_color_format

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_get_invalidated_draw_buf_size, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 0)
	ZEND_ARG_TYPE_INFO(0, width, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, height, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_dpx, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_display_dpx, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
	ZEND_ARG_TYPE_INFO(0, n, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_lv_display_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_display_t_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_display_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(lv_display_create);
ZEND_FUNCTION(lv_display_delete);
ZEND_FUNCTION(lv_display_set_default);
ZEND_FUNCTION(lv_display_get_default);
ZEND_FUNCTION(lv_display_get_next);
ZEND_FUNCTION(lv_display_set_resolution);
ZEND_FUNCTION(lv_display_set_physical_resolution);
ZEND_FUNCTION(lv_display_set_offset);
ZEND_FUNCTION(lv_display_set_rotation);
ZEND_FUNCTION(lv_display_set_dpi);
ZEND_FUNCTION(lv_display_get_horizontal_resolution);
ZEND_FUNCTION(lv_display_get_vertical_resolution);
ZEND_FUNCTION(lv_display_get_original_horizontal_resolution);
ZEND_FUNCTION(lv_display_get_original_vertical_resolution);
ZEND_FUNCTION(lv_display_get_physical_horizontal_resolution);
ZEND_FUNCTION(lv_display_get_physical_vertical_resolution);
ZEND_FUNCTION(lv_display_get_offset_x);
ZEND_FUNCTION(lv_display_get_offset_y);
ZEND_FUNCTION(lv_display_get_rotation);
ZEND_FUNCTION(lv_display_get_dpi);
ZEND_FUNCTION(lv_display_set_buffers);
ZEND_FUNCTION(lv_display_set_buffers_with_stride);
ZEND_FUNCTION(lv_display_set_draw_buffers);
ZEND_FUNCTION(lv_display_set_3rd_draw_buffer);
ZEND_FUNCTION(lv_display_set_render_mode);
ZEND_FUNCTION(lv_display_set_flush_cb);
ZEND_FUNCTION(lv_display_set_color_format);
ZEND_FUNCTION(lv_display_get_color_format);
ZEND_FUNCTION(lv_display_set_tile_cnt);
ZEND_FUNCTION(lv_display_get_tile_cnt);
ZEND_FUNCTION(lv_display_set_antialiasing);
ZEND_FUNCTION(lv_display_get_antialiasing);
ZEND_FUNCTION(lv_display_flush_ready);
ZEND_FUNCTION(lv_display_flush_is_last);
ZEND_FUNCTION(lv_display_is_double_buffered);
ZEND_FUNCTION(lv_display_get_render_mode);
ZEND_FUNCTION(lv_display_get_screen_active);
ZEND_FUNCTION(lv_display_get_screen_prev);
ZEND_FUNCTION(lv_display_get_layer_top);
ZEND_FUNCTION(lv_display_get_layer_sys);
ZEND_FUNCTION(lv_display_get_layer_bottom);
ZEND_FUNCTION(lv_display_add_event_cb);
ZEND_FUNCTION(lv_display_get_event_count);
ZEND_FUNCTION(lv_display_remove_event);
ZEND_FUNCTION(lv_display_get_inactive_time);
ZEND_FUNCTION(lv_display_trigger_activity);
ZEND_FUNCTION(lv_display_enable_invalidation);
ZEND_FUNCTION(lv_display_is_invalidation_enabled);
ZEND_FUNCTION(lv_display_get_buf_active);
ZEND_FUNCTION(lv_display_rotate_area);
ZEND_FUNCTION(lv_display_get_draw_buf_size);
ZEND_FUNCTION(lv_display_get_invalidated_draw_buf_size);
ZEND_FUNCTION(lv_dpx);
ZEND_FUNCTION(lv_display_dpx);
ZEND_METHOD(lv_display_t, __construct);
ZEND_METHOD(lv_display_t, pointer);
ZEND_METHOD(lv_display_t, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_display_create, arginfo_lv_display_create)
	ZEND_FE(lv_display_delete, arginfo_lv_display_delete)
	ZEND_FE(lv_display_set_default, arginfo_lv_display_set_default)
	ZEND_FE(lv_display_get_default, arginfo_lv_display_get_default)
	ZEND_FE(lv_display_get_next, arginfo_lv_display_get_next)
	ZEND_FE(lv_display_set_resolution, arginfo_lv_display_set_resolution)
	ZEND_FE(lv_display_set_physical_resolution, arginfo_lv_display_set_physical_resolution)
	ZEND_FE(lv_display_set_offset, arginfo_lv_display_set_offset)
	ZEND_FE(lv_display_set_rotation, arginfo_lv_display_set_rotation)
	ZEND_FE(lv_display_set_dpi, arginfo_lv_display_set_dpi)
	ZEND_FE(lv_display_get_horizontal_resolution, arginfo_lv_display_get_horizontal_resolution)
	ZEND_FE(lv_display_get_vertical_resolution, arginfo_lv_display_get_vertical_resolution)
	ZEND_FE(lv_display_get_original_horizontal_resolution, arginfo_lv_display_get_original_horizontal_resolution)
	ZEND_FE(lv_display_get_original_vertical_resolution, arginfo_lv_display_get_original_vertical_resolution)
	ZEND_FE(lv_display_get_physical_horizontal_resolution, arginfo_lv_display_get_physical_horizontal_resolution)
	ZEND_FE(lv_display_get_physical_vertical_resolution, arginfo_lv_display_get_physical_vertical_resolution)
	ZEND_FE(lv_display_get_offset_x, arginfo_lv_display_get_offset_x)
	ZEND_FE(lv_display_get_offset_y, arginfo_lv_display_get_offset_y)
	ZEND_FE(lv_display_get_rotation, arginfo_lv_display_get_rotation)
	ZEND_FE(lv_display_get_dpi, arginfo_lv_display_get_dpi)
	ZEND_FE(lv_display_set_buffers, arginfo_lv_display_set_buffers)
	ZEND_FE(lv_display_set_buffers_with_stride, arginfo_lv_display_set_buffers_with_stride)
	ZEND_FE(lv_display_set_draw_buffers, arginfo_lv_display_set_draw_buffers)
	ZEND_FE(lv_display_set_3rd_draw_buffer, arginfo_lv_display_set_3rd_draw_buffer)
	ZEND_FE(lv_display_set_render_mode, arginfo_lv_display_set_render_mode)
	ZEND_FE(lv_display_set_flush_cb, arginfo_lv_display_set_flush_cb)
	ZEND_FE(lv_display_set_color_format, arginfo_lv_display_set_color_format)
	ZEND_FE(lv_display_get_color_format, arginfo_lv_display_get_color_format)
	ZEND_FE(lv_display_set_tile_cnt, arginfo_lv_display_set_tile_cnt)
	ZEND_FE(lv_display_get_tile_cnt, arginfo_lv_display_get_tile_cnt)
	ZEND_FE(lv_display_set_antialiasing, arginfo_lv_display_set_antialiasing)
	ZEND_FE(lv_display_get_antialiasing, arginfo_lv_display_get_antialiasing)
	ZEND_FE(lv_display_flush_ready, arginfo_lv_display_flush_ready)
	ZEND_FE(lv_display_flush_is_last, arginfo_lv_display_flush_is_last)
	ZEND_FE(lv_display_is_double_buffered, arginfo_lv_display_is_double_buffered)
	ZEND_FE(lv_display_get_render_mode, arginfo_lv_display_get_render_mode)
	ZEND_FE(lv_display_get_screen_active, arginfo_lv_display_get_screen_active)
	ZEND_FE(lv_display_get_screen_prev, arginfo_lv_display_get_screen_prev)
	ZEND_FE(lv_display_get_layer_top, arginfo_lv_display_get_layer_top)
	ZEND_FE(lv_display_get_layer_sys, arginfo_lv_display_get_layer_sys)
	ZEND_FE(lv_display_get_layer_bottom, arginfo_lv_display_get_layer_bottom)
	ZEND_FE(lv_display_add_event_cb, arginfo_lv_display_add_event_cb)
	ZEND_FE(lv_display_get_event_count, arginfo_lv_display_get_event_count)
	ZEND_FE(lv_display_remove_event, arginfo_lv_display_remove_event)
	ZEND_FE(lv_display_get_inactive_time, arginfo_lv_display_get_inactive_time)
	ZEND_FE(lv_display_trigger_activity, arginfo_lv_display_trigger_activity)
	ZEND_FE(lv_display_enable_invalidation, arginfo_lv_display_enable_invalidation)
	ZEND_FE(lv_display_is_invalidation_enabled, arginfo_lv_display_is_invalidation_enabled)
	ZEND_FE(lv_display_get_buf_active, arginfo_lv_display_get_buf_active)
	ZEND_FE(lv_display_rotate_area, arginfo_lv_display_rotate_area)
	ZEND_FE(lv_display_get_draw_buf_size, arginfo_lv_display_get_draw_buf_size)
	ZEND_FE(lv_display_get_invalidated_draw_buf_size, arginfo_lv_display_get_invalidated_draw_buf_size)
	ZEND_FE(lv_dpx, arginfo_lv_dpx)
	ZEND_FE(lv_display_dpx, arginfo_lv_display_dpx)
	ZEND_FE_END
};

static const zend_function_entry class_lv_display_t_methods[] = {
	ZEND_ME(lv_display_t, __construct, arginfo_class_lv_display_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_display_t, pointer, arginfo_class_lv_display_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_display_t, fromPointer, arginfo_class_lv_display_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_display_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_display_t", class_lv_display_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
