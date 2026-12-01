#include "runtime.h"
#include "../stubs/lv_display_arginfo.h"

zend_class_entry *phplv_ce_lv_display_t;

PHPLV_HANDLE_METHODS(lv_display_t)

lv_event_dsc_t *phplv_display_add_event(lv_display_t *disp, zval *cb, zend_long filter, zval *user_data);
void phplv_display_delete(lv_display_t *disp);

/* LVGL waits for lv_display_flush_ready() before it renders again. When the PHP callable could not run
 * (an exception was pending, or LVGL is being torn down) or threw, the trampoline marks the flush ready,
 * so the LVGL call returns and the exception reaches PHP. */
void phplv_flush_trampoline(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
	zval *cb = zend_hash_str_find(&PHPLV_G(flush_cbs), (const char *) &disp, sizeof(disp));
	zval args[3], rv;

	if (cb == NULL || EG(exception) || PHPLV_G(quiet)) {
		lv_display_flush_ready(disp);
		return;
	}
	phplv_box(&args[0], disp, phplv_ce_lv_display_t);
	phplv_area_new(&args[1], area);
	ZVAL_LONG(&args[2], (zend_long) (uintptr_t) px_map);
	phplv_call(cb, &rv, 3, args);
	zval_ptr_dtor(&rv);
	zval_ptr_dtor(&args[0]);
	zval_ptr_dtor(&args[1]);
	if (EG(exception)) {
		lv_display_flush_ready(disp);
	}
}

ZEND_FUNCTION(lv_display_create)
{
	zend_long hor_res, ver_res;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(hor_res)
		Z_PARAM_LONG(ver_res)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_display_create((int32_t) hor_res, (int32_t) ver_res), phplv_ce_lv_display_t);
}

ZEND_FUNCTION(lv_display_delete)
{
	zval *disp;
	lv_display_t *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(disp);
	/* The display's own draw buffers go with it; its screens' delete events release their handles. */
	phplv_release_ptr(lv_display_get_buf_active(d), phplv_ce_lv_draw_buf_t);
	phplv_display_delete(d);
	zend_hash_str_del(&PHPLV_G(flush_cbs), (const char *) &d, sizeof(d));
	phplv_release(Z_OBJ_P(disp));
}

ZEND_FUNCTION(lv_display_set_flush_cb)
{
	zval *disp;
	zend_fcall_info fci = empty_fcall_info;
	zend_fcall_info_cache fcc = empty_fcall_info_cache;
	lv_display_t *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_FUNC_OR_NULL(fci, fcc)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(disp);
	if (!ZEND_FCI_INITIALIZED(fci)) {
		zend_hash_str_del(&PHPLV_G(flush_cbs), (const char *) &d, sizeof(d));
		lv_display_set_flush_cb(d, NULL);
		return;
	}
	Z_TRY_ADDREF(fci.function_name);
	zend_hash_str_update(&PHPLV_G(flush_cbs), (const char *) &d, sizeof(d), &fci.function_name);
	lv_display_set_flush_cb(d, phplv_flush_trampoline);
}

ZEND_FUNCTION(lv_display_add_event_cb)
{
	zval *disp, *user_data;
	zend_long filter;
	zend_fcall_info fci;
	zend_fcall_info_cache fcc;
	lv_display_t *d;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_FUNC(fci, fcc)
		Z_PARAM_LONG(filter)
		Z_PARAM_ZVAL(user_data)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(disp);
	phplv_box(return_value, phplv_display_add_event(d, &fci.function_name, filter, user_data), phplv_ce_lv_event_dsc_t);
}

ZEND_FUNCTION(lv_display_remove_event)
{
	zval *disp;
	zend_long index;
	lv_display_t *d;
	lv_event_dsc_t *dsc;
	void *data;
	bool removed;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(index)
	ZEND_PARSE_PARAMETERS_END();

	d = phplv_handle_ptr(disp);
	/* LVGL answers NULL for an index past the list and false from its removal. The descriptor is freed by
	 * the removal, so its PHP values are taken first. */
	dsc = index >= 0 && index <= UINT32_MAX ? lv_display_get_event_dsc(d, (uint32_t) index) : NULL;
	data = phplv_event_data_take(dsc);
	removed = lv_display_remove_event(d, (uint32_t) index);
	if (removed) {
		phplv_release_ptr(dsc, phplv_ce_lv_event_dsc_t);
		phplv_event_data_free(data);
	}
	RETURN_BOOL(removed);
}

ZEND_FUNCTION(lv_display_set_default)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_default(c_disp);
}

ZEND_FUNCTION(lv_display_get_default)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_box(return_value, lv_display_get_default(), phplv_ce_lv_display_t);
}

ZEND_FUNCTION(lv_display_get_next)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	phplv_box(return_value, lv_display_get_next(c_disp), phplv_ce_lv_display_t);
}

ZEND_FUNCTION(lv_display_set_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long hor_res;
	zend_long ver_res;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(hor_res)
		Z_PARAM_LONG(ver_res)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_resolution(c_disp, (int32_t) hor_res, (int32_t) ver_res);
}

ZEND_FUNCTION(lv_display_set_physical_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long hor_res;
	zend_long ver_res;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(hor_res)
		Z_PARAM_LONG(ver_res)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_physical_resolution(c_disp, (int32_t) hor_res, (int32_t) ver_res);
}

ZEND_FUNCTION(lv_display_set_offset)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long x;
	zend_long y;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_offset(c_disp, (int32_t) x, (int32_t) y);
}

ZEND_FUNCTION(lv_display_set_rotation)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long rotation;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(rotation)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_rotation(c_disp, (lv_display_rotation_t) rotation);
}

ZEND_FUNCTION(lv_display_set_dpi)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long dpi;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(dpi)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_dpi(c_disp, (int32_t) dpi);
}

ZEND_FUNCTION(lv_display_get_horizontal_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_horizontal_resolution(c_disp));
}

ZEND_FUNCTION(lv_display_get_vertical_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_vertical_resolution(c_disp));
}

ZEND_FUNCTION(lv_display_get_original_horizontal_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_original_horizontal_resolution(c_disp));
}

ZEND_FUNCTION(lv_display_get_original_vertical_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_original_vertical_resolution(c_disp));
}

ZEND_FUNCTION(lv_display_get_physical_horizontal_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_physical_horizontal_resolution(c_disp));
}

ZEND_FUNCTION(lv_display_get_physical_vertical_resolution)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_physical_vertical_resolution(c_disp));
}

ZEND_FUNCTION(lv_display_get_offset_x)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_offset_x(c_disp));
}

ZEND_FUNCTION(lv_display_get_offset_y)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_offset_y(c_disp));
}

ZEND_FUNCTION(lv_display_get_rotation)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_rotation(c_disp));
}

ZEND_FUNCTION(lv_display_get_dpi)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_dpi(c_disp));
}

ZEND_FUNCTION(lv_display_get_inactive_time)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_get_inactive_time(c_disp));
}

ZEND_FUNCTION(lv_display_set_buffers)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long buf1;
	zend_long buf2;
	zend_long buf_size;
	zend_long render_mode;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(buf1)
		Z_PARAM_LONG(buf2)
		Z_PARAM_LONG(buf_size)
		Z_PARAM_LONG(render_mode)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_buffers(c_disp, (void *) (uintptr_t) buf1, (void *) (uintptr_t) buf2, (uint32_t) buf_size, (lv_display_render_mode_t) render_mode);
}

ZEND_FUNCTION(lv_display_set_buffers_with_stride)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long buf1;
	zend_long buf2;
	zend_long buf_size;
	zend_long stride;
	zend_long render_mode;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(buf1)
		Z_PARAM_LONG(buf2)
		Z_PARAM_LONG(buf_size)
		Z_PARAM_LONG(stride)
		Z_PARAM_LONG(render_mode)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_buffers_with_stride(c_disp, (void *) (uintptr_t) buf1, (void *) (uintptr_t) buf2, (uint32_t) buf_size, (uint32_t) stride, (lv_display_render_mode_t) render_mode);
}

ZEND_FUNCTION(lv_display_set_draw_buffers)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zval *buf1 = NULL;
	lv_draw_buf_t *c_buf1 = NULL;
	zval *buf2 = NULL;
	lv_draw_buf_t *c_buf2 = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_OBJECT_OF_CLASS(buf1, phplv_ce_lv_draw_buf_t)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(buf2, phplv_ce_lv_draw_buf_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	c_buf1 = phplv_handle_ptr(buf1);
	if (buf2 != NULL) {
		c_buf2 = phplv_handle_ptr(buf2);
	}
	lv_display_set_draw_buffers(c_disp, c_buf1, c_buf2);
}

ZEND_FUNCTION(lv_display_set_3rd_draw_buffer)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zval *buf3 = NULL;
	lv_draw_buf_t *c_buf3 = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_OBJECT_OF_CLASS(buf3, phplv_ce_lv_draw_buf_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	c_buf3 = phplv_handle_ptr(buf3);
	lv_display_set_3rd_draw_buffer(c_disp, c_buf3);
}

ZEND_FUNCTION(lv_display_set_render_mode)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long render_mode;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(render_mode)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_render_mode(c_disp, (lv_display_render_mode_t) render_mode);
}

ZEND_FUNCTION(lv_display_set_color_format)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long color_format;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(color_format)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_color_format(c_disp, (lv_color_format_t) color_format);
}

ZEND_FUNCTION(lv_display_get_color_format)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_LONG((zend_long) lv_display_get_color_format(c_disp));
}

ZEND_FUNCTION(lv_display_set_tile_cnt)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long tile_cnt;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(tile_cnt)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_tile_cnt(c_disp, (uint32_t) tile_cnt);
}

ZEND_FUNCTION(lv_display_get_tile_cnt)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_LONG((zend_long) lv_display_get_tile_cnt(c_disp));
}

ZEND_FUNCTION(lv_display_set_antialiasing)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	bool en;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_BOOL(en)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_set_antialiasing(c_disp, en);
}

ZEND_FUNCTION(lv_display_get_antialiasing)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_BOOL(lv_display_get_antialiasing(c_disp));
}

ZEND_FUNCTION(lv_display_flush_ready)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	lv_display_flush_ready(c_disp);
}

ZEND_FUNCTION(lv_display_flush_is_last)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_BOOL(lv_display_flush_is_last(c_disp));
}

ZEND_FUNCTION(lv_display_is_double_buffered)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_BOOL(lv_display_is_double_buffered(c_disp));
}

ZEND_FUNCTION(lv_display_get_render_mode)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_LONG((zend_long) lv_display_get_render_mode(c_disp));
}

ZEND_FUNCTION(lv_display_get_screen_active)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	phplv_box_obj(return_value, lv_display_get_screen_active(c_disp));
}

ZEND_FUNCTION(lv_display_get_screen_prev)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	phplv_box_obj(return_value, lv_display_get_screen_prev(c_disp));
}

ZEND_FUNCTION(lv_display_get_layer_top)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	phplv_box_obj(return_value, lv_display_get_layer_top(c_disp));
}

ZEND_FUNCTION(lv_display_get_layer_sys)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	phplv_box_obj(return_value, lv_display_get_layer_sys(c_disp));
}

ZEND_FUNCTION(lv_display_get_layer_bottom)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	phplv_box_obj(return_value, lv_display_get_layer_bottom(c_disp));
}

ZEND_FUNCTION(lv_display_get_event_count)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_LONG((zend_long) lv_display_get_event_count(c_disp));
}

ZEND_FUNCTION(lv_display_trigger_activity)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	lv_display_trigger_activity(c_disp);
}

ZEND_FUNCTION(lv_display_enable_invalidation)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	bool en;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
		Z_PARAM_BOOL(en)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	lv_display_enable_invalidation(c_disp, en);
}

ZEND_FUNCTION(lv_display_is_invalidation_enabled)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_BOOL(lv_display_is_invalidation_enabled(c_disp));
}

ZEND_FUNCTION(lv_display_get_buf_active)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	phplv_box(return_value, lv_display_get_buf_active(c_disp), phplv_ce_lv_draw_buf_t);
}

ZEND_FUNCTION(lv_display_rotate_area)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zval *area;
	lv_area_t c_area;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	if (!phplv_area_in(area, &c_area)) {
		RETURN_THROWS();
	}
	lv_display_rotate_area(c_disp, &c_area);
	phplv_area_out(area, &c_area);
}

ZEND_FUNCTION(lv_display_get_draw_buf_size)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_LONG((zend_long) lv_display_get_draw_buf_size(c_disp));
}

ZEND_FUNCTION(lv_display_get_invalidated_draw_buf_size)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long width;
	zend_long height;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
	ZEND_PARSE_PARAMETERS_END();

	c_disp = phplv_handle_ptr(disp);
	RETVAL_LONG((zend_long) lv_display_get_invalidated_draw_buf_size(c_disp, (uint32_t) width, (uint32_t) height));
}

ZEND_FUNCTION(lv_dpx)
{
	zend_long n;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_dpx((int32_t) n));
}

ZEND_FUNCTION(lv_display_dpx)
{
	zval *disp = NULL;
	lv_display_t *c_disp = NULL;
	zend_long n;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(disp, phplv_ce_lv_display_t)
		Z_PARAM_LONG(n)
	ZEND_PARSE_PARAMETERS_END();

	if (disp != NULL) {
		c_disp = phplv_handle_ptr(disp);
	}
	RETVAL_LONG((zend_long) lv_display_dpx(c_disp, (int32_t) n));
}


void phplv_register_display(int module_number)
{
	phplv_ce_lv_display_t = register_class_lv_display_t();
	phplv_handle_setup(phplv_ce_lv_display_t);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
