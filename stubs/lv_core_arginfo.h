/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 7cbe6c23993c88524d95aca079e413d3aa153eab */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_init, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_deinit arginfo_lv_init

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_is_initialized, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_tick_inc, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, tick_period, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_tick_get, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_malloc, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, size, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_malloc_zeroed arginfo_lv_malloc

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, data, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_tick_elaps, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, prev_tick, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_tick_diff, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, tick, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, prev_tick, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_tick_set_cb, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, cb, IS_CALLABLE, 1)
ZEND_END_ARG_INFO()

#define arginfo_lv_timer_handler arginfo_lv_tick_get

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_timer_handler_run_in_period, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, period, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_timer_periodic_handler arginfo_lv_init

#define arginfo_lv_timer_get_time_until_next arginfo_lv_tick_get

#define arginfo_lv_timer_get_idle arginfo_lv_tick_get

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_timer_enable, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, en, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_refr_now, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, disp, lv_display_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_obj_create, 0, 1, lv_obj_t, 1)
	ZEND_ARG_OBJ_INFO(0, parent, lv_obj_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_obj_delete, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_obj_clean arginfo_lv_obj_delete

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_obj_set_pos, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_TYPE_INFO(0, x, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, y, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_obj_set_size, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_TYPE_INFO(0, w, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, h, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_obj_set_style_bg_color, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(0, value, lv_color_t, 0)
	ZEND_ARG_TYPE_INFO(0, selector, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_obj_invalidate, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_obj_invalidate_area, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(0, area, lv_area_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_screen_active, 0, 0, lv_obj_t, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_screen_load, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, scr, lv_obj_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_layer_top arginfo_lv_screen_active

#define arginfo_lv_layer_sys arginfo_lv_screen_active

#define arginfo_lv_layer_bottom arginfo_lv_screen_active

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_obj_add_event_cb, 0, 4, lv_event_dsc_t, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_TYPE_INFO(0, event_cb, IS_CALLABLE, 0)
	ZEND_ARG_TYPE_INFO(0, filter, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, user_data, IS_MIXED, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_obj_remove_event_dsc, 0, 2, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, obj, lv_obj_t, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_event_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_event_get_code, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, e, lv_event_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_event_get_target_obj, 0, 1, lv_obj_t, 1)
	ZEND_ARG_OBJ_INFO(0, e, lv_event_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_event_get_current_target_obj arginfo_lv_event_get_target_obj

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_event_get_layer, 0, 1, lv_layer_t, 1)
	ZEND_ARG_OBJ_INFO(0, e, lv_event_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_event_get_user_data, 0, 1, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, e, lv_event_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_event_dsc_get_user_data, 0, 1, IS_MIXED, 0)
	ZEND_ARG_OBJ_INFO(0, dsc, lv_event_dsc_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_lv_event_get_invalidated_area, 0, 1, lv_area_t, 1)
	ZEND_ARG_OBJ_INFO(0, e, lv_event_t, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_event_stop_bubbling, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, e, lv_event_t, 0)
ZEND_END_ARG_INFO()

#define arginfo_lv_event_stop_processing arginfo_lv_event_stop_bubbling

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_lv_event_code_get_name, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_lv_obj_t___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_lv_obj_t_pointer arginfo_lv_tick_get

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_lv_obj_t_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_lv_event_t___construct arginfo_class_lv_obj_t___construct

#define arginfo_class_lv_event_t_pointer arginfo_lv_tick_get

#define arginfo_class_lv_event_t_fromPointer arginfo_class_lv_obj_t_fromPointer

#define arginfo_class_lv_event_dsc_t___construct arginfo_class_lv_obj_t___construct

#define arginfo_class_lv_event_dsc_t_pointer arginfo_lv_tick_get

#define arginfo_class_lv_event_dsc_t_fromPointer arginfo_class_lv_obj_t_fromPointer

ZEND_FUNCTION(lv_init);
ZEND_FUNCTION(lv_deinit);
ZEND_FUNCTION(lv_is_initialized);
ZEND_FUNCTION(lv_tick_inc);
ZEND_FUNCTION(lv_tick_get);
ZEND_FUNCTION(lv_malloc);
ZEND_FUNCTION(lv_malloc_zeroed);
ZEND_FUNCTION(lv_free);
ZEND_FUNCTION(lv_tick_elaps);
ZEND_FUNCTION(lv_tick_diff);
ZEND_FUNCTION(lv_tick_set_cb);
ZEND_FUNCTION(lv_timer_handler);
ZEND_FUNCTION(lv_timer_handler_run_in_period);
ZEND_FUNCTION(lv_timer_periodic_handler);
ZEND_FUNCTION(lv_timer_get_time_until_next);
ZEND_FUNCTION(lv_timer_get_idle);
ZEND_FUNCTION(lv_timer_enable);
ZEND_FUNCTION(lv_refr_now);
ZEND_FUNCTION(lv_obj_create);
ZEND_FUNCTION(lv_obj_delete);
ZEND_FUNCTION(lv_obj_clean);
ZEND_FUNCTION(lv_obj_set_pos);
ZEND_FUNCTION(lv_obj_set_size);
ZEND_FUNCTION(lv_obj_set_style_bg_color);
ZEND_FUNCTION(lv_obj_invalidate);
ZEND_FUNCTION(lv_obj_invalidate_area);
ZEND_FUNCTION(lv_screen_active);
ZEND_FUNCTION(lv_screen_load);
ZEND_FUNCTION(lv_layer_top);
ZEND_FUNCTION(lv_layer_sys);
ZEND_FUNCTION(lv_layer_bottom);
ZEND_FUNCTION(lv_obj_add_event_cb);
ZEND_FUNCTION(lv_obj_remove_event_dsc);
ZEND_FUNCTION(lv_event_get_code);
ZEND_FUNCTION(lv_event_get_target_obj);
ZEND_FUNCTION(lv_event_get_current_target_obj);
ZEND_FUNCTION(lv_event_get_layer);
ZEND_FUNCTION(lv_event_get_user_data);
ZEND_FUNCTION(lv_event_dsc_get_user_data);
ZEND_FUNCTION(lv_event_get_invalidated_area);
ZEND_FUNCTION(lv_event_stop_bubbling);
ZEND_FUNCTION(lv_event_stop_processing);
ZEND_FUNCTION(lv_event_code_get_name);
ZEND_METHOD(lv_obj_t, __construct);
ZEND_METHOD(lv_obj_t, pointer);
ZEND_METHOD(lv_obj_t, fromPointer);
ZEND_METHOD(lv_event_t, __construct);
ZEND_METHOD(lv_event_t, pointer);
ZEND_METHOD(lv_event_t, fromPointer);
ZEND_METHOD(lv_event_dsc_t, __construct);
ZEND_METHOD(lv_event_dsc_t, pointer);
ZEND_METHOD(lv_event_dsc_t, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(lv_init, arginfo_lv_init)
	ZEND_FE(lv_deinit, arginfo_lv_deinit)
	ZEND_FE(lv_is_initialized, arginfo_lv_is_initialized)
	ZEND_FE(lv_tick_inc, arginfo_lv_tick_inc)
	ZEND_FE(lv_tick_get, arginfo_lv_tick_get)
	ZEND_FE(lv_malloc, arginfo_lv_malloc)
	ZEND_FE(lv_malloc_zeroed, arginfo_lv_malloc_zeroed)
	ZEND_FE(lv_free, arginfo_lv_free)
	ZEND_FE(lv_tick_elaps, arginfo_lv_tick_elaps)
	ZEND_FE(lv_tick_diff, arginfo_lv_tick_diff)
	ZEND_FE(lv_tick_set_cb, arginfo_lv_tick_set_cb)
	ZEND_FE(lv_timer_handler, arginfo_lv_timer_handler)
	ZEND_FE(lv_timer_handler_run_in_period, arginfo_lv_timer_handler_run_in_period)
	ZEND_FE(lv_timer_periodic_handler, arginfo_lv_timer_periodic_handler)
	ZEND_FE(lv_timer_get_time_until_next, arginfo_lv_timer_get_time_until_next)
	ZEND_FE(lv_timer_get_idle, arginfo_lv_timer_get_idle)
	ZEND_FE(lv_timer_enable, arginfo_lv_timer_enable)
	ZEND_FE(lv_refr_now, arginfo_lv_refr_now)
	ZEND_FE(lv_obj_create, arginfo_lv_obj_create)
	ZEND_FE(lv_obj_delete, arginfo_lv_obj_delete)
	ZEND_FE(lv_obj_clean, arginfo_lv_obj_clean)
	ZEND_FE(lv_obj_set_pos, arginfo_lv_obj_set_pos)
	ZEND_FE(lv_obj_set_size, arginfo_lv_obj_set_size)
	ZEND_FE(lv_obj_set_style_bg_color, arginfo_lv_obj_set_style_bg_color)
	ZEND_FE(lv_obj_invalidate, arginfo_lv_obj_invalidate)
	ZEND_FE(lv_obj_invalidate_area, arginfo_lv_obj_invalidate_area)
	ZEND_FE(lv_screen_active, arginfo_lv_screen_active)
	ZEND_FE(lv_screen_load, arginfo_lv_screen_load)
	ZEND_FE(lv_layer_top, arginfo_lv_layer_top)
	ZEND_FE(lv_layer_sys, arginfo_lv_layer_sys)
	ZEND_FE(lv_layer_bottom, arginfo_lv_layer_bottom)
	ZEND_FE(lv_obj_add_event_cb, arginfo_lv_obj_add_event_cb)
	ZEND_FE(lv_obj_remove_event_dsc, arginfo_lv_obj_remove_event_dsc)
	ZEND_FE(lv_event_get_code, arginfo_lv_event_get_code)
	ZEND_FE(lv_event_get_target_obj, arginfo_lv_event_get_target_obj)
	ZEND_FE(lv_event_get_current_target_obj, arginfo_lv_event_get_current_target_obj)
	ZEND_FE(lv_event_get_layer, arginfo_lv_event_get_layer)
	ZEND_FE(lv_event_get_user_data, arginfo_lv_event_get_user_data)
	ZEND_FE(lv_event_dsc_get_user_data, arginfo_lv_event_dsc_get_user_data)
	ZEND_FE(lv_event_get_invalidated_area, arginfo_lv_event_get_invalidated_area)
	ZEND_FE(lv_event_stop_bubbling, arginfo_lv_event_stop_bubbling)
	ZEND_FE(lv_event_stop_processing, arginfo_lv_event_stop_processing)
	ZEND_FE(lv_event_code_get_name, arginfo_lv_event_code_get_name)
	ZEND_FE_END
};

static const zend_function_entry class_lv_obj_t_methods[] = {
	ZEND_ME(lv_obj_t, __construct, arginfo_class_lv_obj_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_obj_t, pointer, arginfo_class_lv_obj_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_obj_t, fromPointer, arginfo_class_lv_obj_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_lv_event_t_methods[] = {
	ZEND_ME(lv_event_t, __construct, arginfo_class_lv_event_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_event_t, pointer, arginfo_class_lv_event_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_event_t, fromPointer, arginfo_class_lv_event_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_lv_event_dsc_t_methods[] = {
	ZEND_ME(lv_event_dsc_t, __construct, arginfo_class_lv_event_dsc_t___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(lv_event_dsc_t, pointer, arginfo_class_lv_event_dsc_t_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(lv_event_dsc_t, fromPointer, arginfo_class_lv_event_dsc_t_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_lv_obj_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_obj_t", class_lv_obj_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_lv_event_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_event_t", class_lv_event_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_lv_event_dsc_t(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "lv_event_dsc_t", class_lv_event_dsc_t_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
