#include "runtime.h"
#include "../stubs/lv_core_arginfo.h"

zend_class_entry *phplv_ce_lv_obj_t;
zend_class_entry *phplv_ce_lv_event_t;
zend_class_entry *phplv_ce_lv_event_dsc_t;

PHPLV_HANDLE_METHODS(lv_obj_t)
PHPLV_HANDLE_METHODS(lv_event_t)
PHPLV_HANDLE_METHODS(lv_event_dsc_t)

/* The user data of an event descriptor the extension adds: the PHP callable and the caller's value. */
typedef struct {
	zval cb;
	zval user_data;
} phplv_event_data;

static phplv_event_data *phplv_event_data_of(lv_event_dsc_t *dsc)
{
	return dsc != NULL && lv_event_dsc_get_cb(dsc) == phplv_event_trampoline ? lv_event_dsc_get_user_data(dsc) : NULL;
}

void *phplv_event_data_take(lv_event_dsc_t *dsc)
{
	return phplv_event_data_of(dsc);
}

void phplv_event_data_free(void *ptr)
{
	phplv_event_data *data = ptr;

	if (data != NULL) {
		zval_ptr_dtor(&data->cb);
		zval_ptr_dtor(&data->user_data);
		efree(data);
	}
}

void phplv_event_dsc_forget(lv_event_dsc_t *dsc)
{
	phplv_event_data *data = phplv_event_data_of(dsc);

	phplv_release_ptr(dsc, phplv_ce_lv_event_dsc_t);
	phplv_event_data_free(data);
}

void phplv_event_trampoline(lv_event_t *e)
{
	phplv_event_data *data = lv_event_get_user_data(e);
	uint32_t mark = PHPLV_G(scoped_count);
	zval arg, rv;

	phplv_box_scoped(&arg, e, phplv_ce_lv_event_t);
	phplv_call(&data->cb, &rv, 1, &arg);
	zval_ptr_dtor(&rv);
	zval_ptr_dtor(&arg);
	phplv_scope_end(mark);
}

/* Watches an object for deletion. LVGL runs an object's event callbacks in the order they were added, so
 * the watch is kept last: callbacks added after it move it to the end. */
static void phplv_watch_last(lv_obj_t *obj)
{
	uint32_t count = lv_obj_get_event_count(obj);

	for (uint32_t i = 0; i < count; i++) {
		lv_event_dsc_t *dsc = lv_obj_get_event_dsc(obj, i);

		if (lv_event_dsc_get_cb(dsc) == phplv_obj_deleted) {
			if (i == count - 1) {
				return;
			}
			lv_obj_remove_event_dsc(obj, dsc);
			break;
		}
	}
	lv_obj_add_event_cb(obj, phplv_obj_deleted, LV_EVENT_DELETE, NULL);
}

void phplv_obj_deleted(lv_event_t *e)
{
	lv_obj_t *obj = lv_event_get_current_target_obj(e);
	uint32_t count = lv_obj_get_event_count(obj);

	for (uint32_t i = 0; i < count; i++) {
		phplv_event_dsc_forget(lv_obj_get_event_dsc(obj, i));
	}
	phplv_release_ptr(obj, phplv_ce_lv_obj_t);
}

void phplv_box_obj(zval *rv, lv_obj_t *obj)
{
	phplv_box(rv, obj, phplv_ce_lv_obj_t);
	if (obj != NULL) {
		phplv_watch_last(obj);
	}
}

/* The PHP values of a display's event descriptors, released after LVGL is done with them: deleting the
 * display sends it events first. Answers how many it took into out (sized by the event count). */
static uint32_t phplv_display_events_take(lv_display_t *disp, void **out)
{
	uint32_t count = lv_display_get_event_count(disp), n = 0;

	for (uint32_t i = 0; i < count; i++) {
		lv_event_dsc_t *dsc = lv_display_get_event_dsc(disp, i);
		void *data = phplv_event_data_take(dsc);

		if (data != NULL) {
			phplv_release_ptr(dsc, phplv_ce_lv_event_dsc_t);
			out[n++] = data;
		}
	}
	return n;
}

/* Deletes a display, then frees the PHP values its event descriptors carried. */
void phplv_display_delete(lv_display_t *disp)
{
	void **data = emalloc(sizeof(void *) * (lv_display_get_event_count(disp) + 1));
	uint32_t n = phplv_display_events_take(disp, data);

	lv_display_delete(disp);
	for (uint32_t i = 0; i < n; i++) {
		phplv_event_data_free(data[i]);
	}
	efree(data);
}

void phplv_teardown(void)
{
	zend_object *obj;
	zend_object **live;
	uint32_t n = 0;

	PHPLV_G(quiet) = true;
	if (lv_is_initialized()) {
		lv_display_t *disp;

		/* Displays are deleted one by one, so their callables are freed after LVGL's last event. */
		while ((disp = lv_display_get_next(NULL)) != NULL) {
			phplv_release_ptr(disp, phplv_ce_lv_display_t);
			phplv_display_delete(disp);
		}
		PHPLV_THORVG_LOCK();
		lv_deinit();
		PHPLV_THORVG_UNLOCK();
	}
	PHPLV_G(quiet) = false;
	zend_hash_clean(&PHPLV_G(flush_cbs));
	zval_ptr_dtor(&PHPLV_G(tick_cb));
	ZVAL_UNDEF(&PHPLV_G(tick_cb));
	phplv_scope_end(0);
	/* Every native object is gone: the handles still alive hold NULL, except storage they own. */
	live = emalloc(sizeof(zend_object *) * (zend_hash_num_elements(&PHPLV_G(boxes)) + 1));
	ZEND_HASH_FOREACH_PTR(&PHPLV_G(boxes), obj) {
		live[n++] = obj;
	} ZEND_HASH_FOREACH_END();
	for (uint32_t i = 0; i < n; i++) {
		if (phplv_handle_from(live[i])->own == NULL) {
			phplv_release(live[i]);
		}
	}
	efree(live);
}

ZEND_FUNCTION(lv_init)
{
	ZEND_PARSE_PARAMETERS_NONE();

	PHPLV_THORVG_LOCK();
	lv_init();
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_deinit)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_teardown();
}

ZEND_FUNCTION(lv_is_initialized)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(lv_is_initialized());
}

ZEND_FUNCTION(lv_tick_inc)
{
	zend_long tick_period;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(tick_period)
	ZEND_PARSE_PARAMETERS_END();

	lv_tick_inc((uint32_t) tick_period);
}

ZEND_FUNCTION(lv_tick_get)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(lv_tick_get());
}

ZEND_FUNCTION(lv_malloc)
{
	zend_long size;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(size)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG((zend_long) (uintptr_t) lv_malloc((size_t) size));
}

ZEND_FUNCTION(lv_malloc_zeroed)
{
	zend_long size;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(size)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG((zend_long) (uintptr_t) lv_malloc_zeroed((size_t) size));
}

ZEND_FUNCTION(lv_free)
{
	zend_long data;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(data)
	ZEND_PARSE_PARAMETERS_END();

	lv_free((void *) (uintptr_t) data);
}

ZEND_FUNCTION(lv_tick_elaps)
{
	zend_long prev_tick;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(prev_tick)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(lv_tick_elaps((uint32_t) prev_tick));
}

ZEND_FUNCTION(lv_tick_diff)
{
	zend_long tick, prev_tick;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(tick)
		Z_PARAM_LONG(prev_tick)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(lv_tick_diff((uint32_t) tick, (uint32_t) prev_tick));
}

/* The last tick the PHP callable answered: LVGL is handed it again while PHP cannot be called. */
static uint32_t phplv_last_tick;

static uint32_t phplv_tick_trampoline(void)
{
	zval rv;

	phplv_call(&PHPLV_G(tick_cb), &rv, 0, NULL);
	if (Z_TYPE(rv) != IS_UNDEF) {
		phplv_last_tick = (uint32_t) zval_get_long(&rv);
		zval_ptr_dtor(&rv);
	}
	return phplv_last_tick;
}

ZEND_FUNCTION(lv_tick_set_cb)
{
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	zval_ptr_dtor(&PHPLV_G(tick_cb));
	ZVAL_UNDEF(&PHPLV_G(tick_cb));
	if (!ZEND_FCI_INITIALIZED(fci)) {
		lv_tick_set_cb(NULL);
		return;
	}
	ZVAL_COPY(&PHPLV_G(tick_cb), &fci.function_name);
	lv_tick_set_cb(phplv_tick_trampoline);
}

ZEND_FUNCTION(lv_timer_handler)
{
	ZEND_PARSE_PARAMETERS_NONE();

	uint32_t next;

	PHPLV_THORVG_LOCK();
	next = lv_timer_handler();
	PHPLV_THORVG_UNLOCK();
	RETURN_LONG(next);
}

ZEND_FUNCTION(lv_timer_handler_run_in_period)
{
	zend_long period;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(period)
	ZEND_PARSE_PARAMETERS_END();

	uint32_t next;

	PHPLV_THORVG_LOCK();
	next = lv_timer_handler_run_in_period((uint32_t) period);
	PHPLV_THORVG_UNLOCK();
	RETURN_LONG(next);
}

ZEND_FUNCTION(lv_timer_periodic_handler)
{
	ZEND_PARSE_PARAMETERS_NONE();

	lv_timer_periodic_handler();
}

ZEND_FUNCTION(lv_timer_get_time_until_next)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(lv_timer_get_time_until_next());
}

ZEND_FUNCTION(lv_timer_get_idle)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(lv_timer_get_idle());
}

ZEND_FUNCTION(lv_timer_enable)
{
	bool en;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(en)
	ZEND_PARSE_PARAMETERS_END();

	lv_timer_enable(en);
}

ZEND_FUNCTION(lv_refr_now)
{
	zval *disp = NULL;
	lv_display_t *d = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL refreshes every display. */
	if (disp != NULL) {
		d = phplv_handle_ptr(disp);
	}
	PHPLV_THORVG_LOCK();
	lv_refr_now(d);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_obj_create)
{
	zval *parent = NULL;
	lv_obj_t *p = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(parent, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL makes a screen. */
	if (parent != NULL) {
		p = phplv_handle_ptr(parent);
	}
	phplv_box_obj(return_value, lv_obj_create(p));
}

ZEND_FUNCTION(lv_obj_delete)
{
	zval *obj;
	lv_obj_t *o;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	/* LVGL's delete event releases the handle. */
	lv_obj_delete(o);
}

ZEND_FUNCTION(lv_obj_clean)
{
	zval *obj;
	lv_obj_t *o;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	lv_obj_clean(o);
}

ZEND_FUNCTION(lv_obj_set_pos)
{
	zval *obj;
	zend_long x, y;
	lv_obj_t *o;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	lv_obj_set_pos(o, (int32_t) x, (int32_t) y);
}

ZEND_FUNCTION(lv_obj_set_size)
{
	zval *obj;
	zend_long w, h;
	lv_obj_t *o;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_LONG(w)
		Z_PARAM_LONG(h)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	lv_obj_set_size(o, (int32_t) w, (int32_t) h);
}

ZEND_FUNCTION(lv_obj_set_style_bg_color)
{
	zval *obj, *value;
	zend_long selector;
	lv_obj_t *o;
	lv_color_t c_value;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_OBJECT_OF_CLASS(value, phplv_ce_lv_color_t)
		Z_PARAM_LONG(selector)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	if (!phplv_color_in(value, &c_value)) {
		RETURN_THROWS();
	}
	lv_obj_set_style_bg_color(o, c_value, (lv_style_selector_t) selector);
}

ZEND_FUNCTION(lv_obj_invalidate)
{
	zval *obj;
	lv_obj_t *o;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	RETURN_LONG(lv_obj_invalidate(o));
}

ZEND_FUNCTION(lv_obj_invalidate_area)
{
	zval *obj, *area;
	lv_obj_t *o;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	if (!phplv_area_in(area, &a)) {
		RETURN_THROWS();
	}
	RETURN_LONG(lv_obj_invalidate_area(o, &a));
}

ZEND_FUNCTION(lv_screen_active)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_box_obj(return_value, lv_screen_active());
}

ZEND_FUNCTION(lv_screen_load)
{
	zval *scr;
	lv_obj_t *s;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(scr, phplv_ce_lv_obj_t)
	ZEND_PARSE_PARAMETERS_END();

	s = phplv_handle_ptr(scr);
	lv_screen_load(s);
}

ZEND_FUNCTION(lv_layer_top)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_box_obj(return_value, lv_layer_top());
}

ZEND_FUNCTION(lv_layer_sys)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_box_obj(return_value, lv_layer_sys());
}

ZEND_FUNCTION(lv_layer_bottom)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_box_obj(return_value, lv_layer_bottom());
}

/* The C callback is the extension's trampoline; its user data carries the PHP callable and value. */
static phplv_event_data *phplv_event_data_new(zval *cb, zval *user_data)
{
	phplv_event_data *data = emalloc(sizeof(phplv_event_data));

	ZVAL_COPY(&data->cb, cb);
	ZVAL_COPY(&data->user_data, user_data);
	return data;
}

ZEND_FUNCTION(lv_obj_add_event_cb)
{
	zval *obj, *cb, *user_data;
	zend_long filter;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	lv_obj_t *o;
	phplv_event_data *data;
	lv_event_dsc_t *dsc;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_LONG(filter)
		Z_PARAM_ZVAL(user_data)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	cb = &fci.function_name;
	data = phplv_event_data_new(cb, user_data);
	dsc = lv_obj_add_event_cb(o, phplv_event_trampoline, (lv_event_code_t) filter, data);
	phplv_watch_last(o);
	phplv_box(return_value, dsc, phplv_ce_lv_event_dsc_t);
}

ZEND_FUNCTION(lv_obj_remove_event_dsc)
{
	zval *obj, *dsc;
	lv_obj_t *o;
	lv_event_dsc_t *d;
	phplv_event_data *data;
	bool removed;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(obj, phplv_ce_lv_obj_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_event_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	o = phplv_handle_ptr(obj);
	d = phplv_handle_ptr(dsc);
	data = phplv_event_data_of(d);
	removed = lv_obj_remove_event_dsc(o, d);
	if (removed) {
		phplv_release_ptr(d, phplv_ce_lv_event_dsc_t);
		phplv_event_data_free(data);
	}
	RETURN_BOOL(removed);
}

ZEND_FUNCTION(lv_event_get_code)
{
	zval *e;
	lv_event_t *ev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_handle_ptr(e);
	RETURN_LONG(lv_event_get_code(ev));
}

ZEND_FUNCTION(lv_event_get_target_obj)
{
	zval *e;
	lv_event_t *ev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_handle_ptr(e);
	phplv_box_obj(return_value, lv_event_get_target_obj(ev));
}

ZEND_FUNCTION(lv_event_get_current_target_obj)
{
	zval *e;
	lv_event_t *ev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_handle_ptr(e);
	phplv_box_obj(return_value, lv_event_get_current_target_obj(ev));
}

ZEND_FUNCTION(lv_event_get_layer)
{
	zval *e;
	lv_event_t *ev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_handle_ptr(e);
	/* The layer lives while the event is processed: the handle is scoped like the event's. */
	phplv_box_scoped(return_value, lv_event_get_layer(ev), phplv_ce_lv_layer_t);
}

ZEND_FUNCTION(lv_event_get_user_data)
{
	zval *e;
	lv_event_t *ev;
	phplv_event_data *data;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_live_ptr(e, 1);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	/* Every lv_event_t PHP sees was handed to the trampoline, whose user data is the extension's. */
	data = lv_event_get_user_data(ev);
	RETURN_COPY(&data->user_data);
}

ZEND_FUNCTION(lv_event_dsc_get_user_data)
{
	zval *dsc;
	lv_event_dsc_t *d;
	phplv_event_data *data;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_event_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(dsc);
	data = phplv_event_data_of(d);
	if (data == NULL) {
		RETURN_NULL();
	}
	RETURN_COPY(&data->user_data);
}

ZEND_FUNCTION(lv_event_get_invalidated_area)
{
	zval *e;
	lv_event_t *ev;
	lv_area_t *area;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_handle_ptr(e);
	/* LVGL answers NULL outside LV_EVENT_INVALIDATE_AREA. */
	area = lv_event_get_invalidated_area(ev);
	if (area == NULL) {
		RETURN_NULL();
	}
	phplv_area_new(return_value, area);
}

ZEND_FUNCTION(lv_event_stop_bubbling)
{
	zval *e;
	lv_event_t *ev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_handle_ptr(e);
	lv_event_stop_bubbling(ev);
}

ZEND_FUNCTION(lv_event_stop_processing)
{
	zval *e;
	lv_event_t *ev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(e, phplv_ce_lv_event_t)
	ZEND_PARSE_PARAMETERS_END();

	ev = phplv_handle_ptr(e);
	lv_event_stop_processing(ev);
}

ZEND_FUNCTION(lv_event_code_get_name)
{
	zend_long code;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_STRING(lv_event_code_get_name((lv_event_code_t) code));
}

/* lv_display_add_event_cb shares the trampoline and its user data. */
lv_event_dsc_t *phplv_display_add_event(lv_display_t *disp, zval *cb, zend_long filter, zval *user_data)
{
	return lv_display_add_event_cb(disp, phplv_event_trampoline, (lv_event_code_t) filter, phplv_event_data_new(cb, user_data));
}

void phplv_register_core(int module_number)
{
	phplv_ce_lv_obj_t = register_class_lv_obj_t();
	phplv_handle_setup(phplv_ce_lv_obj_t);
	phplv_ce_lv_event_t = register_class_lv_event_t();
	phplv_handle_setup(phplv_ce_lv_event_t);
	phplv_ce_lv_event_dsc_t = register_class_lv_event_dsc_t();
	phplv_handle_setup(phplv_ce_lv_event_dsc_t);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
