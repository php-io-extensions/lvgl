#include "draw_dsc.h"
#include "src/image/lv_image_decoder_private.h"
#include "../stubs/lv_draw_arginfo.h"

zend_class_entry *phplv_ce_lv_layer_t;

PHPLV_HANDLE_METHODS(lv_layer_t)

bool phplv_draw_buf_src_in(zval *obj, const char *name, const void **out)
{
	zval tmp;
	zval *value = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), false, &tmp);

	if (EG(exception)) {
		return false;
	}
	ZVAL_DEREF(value);
	/* A draw buffer, or for lv_draw_layer() a layer, is the source in LVGL; null is no source. */
	*out = Z_TYPE_P(value) == IS_OBJECT ? phplv_handle_ptr(value) : NULL;
	return true;
}

const void *phplv_image_src_arg(zval *src)
{
	zend_string *path;

	if (Z_TYPE_P(src) != IS_STRING) {
		return phplv_handle_ptr(src);
	}
	/* LVGL keeps the pointer in the draw task and reads it after the call returns, so the path is
	 * an interned copy that lives until the request ends, whatever happens to the PHP string. */
	path = zend_new_interned_string(zend_string_copy(Z_STR_P(src)));
	return ZSTR_VAL(path);
}

bool phplv_image_src_in(zval *obj, const char *name, const void **out)
{
	zval tmp;
	zval *value = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), false, &tmp);

	if (EG(exception)) {
		return false;
	}
	ZVAL_DEREF(value);
	*out = Z_TYPE_P(value) == IS_NULL ? NULL : phplv_image_src_arg(value);
	return true;
}

void phplv_draw_buf_src_out(zval *obj, const char *name, const void *src)
{
	zval value;

	/* The init calls set no source. */
	(void) src;
	ZVAL_NULL(&value);
	phplv_set_zval(obj, name, &value);
}

bool phplv_points3_in(zval *obj, const char *name, lv_point_precise_t *out)
{
	zval tmp, *item;
	zval *value = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), false, &tmp);
	uint32_t n = 0;

	if (EG(exception)) {
		return false;
	}
	ZVAL_DEREF(value);
	if (Z_TYPE_P(value) != IS_ARRAY || zend_hash_num_elements(Z_ARRVAL_P(value)) != 3) {
		zend_type_error("%s::$%s must be a list of three lv_point_precise_t", ZSTR_VAL(Z_OBJCE_P(obj)->name), name);
		return false;
	}
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(value), item) {
		ZVAL_DEREF(item);
		if (Z_TYPE_P(item) != IS_OBJECT || Z_OBJCE_P(item) != phplv_ce_lv_point_precise_t) {
			zend_type_error("%s::$%s must be a list of three lv_point_precise_t", ZSTR_VAL(Z_OBJCE_P(obj)->name), name);
			return false;
		}
		if (!phplv_point_precise_in(item, &out[n++])) {
			return false;
		}
	} ZEND_HASH_FOREACH_END();
	return true;
}

void phplv_points3_out(zval *obj, const char *name, const lv_point_precise_t *in)
{
	zval list, point;

	array_init_size(&list, 3);
	for (int i = 0; i < 3; i++) {
		phplv_point_precise_new(&point, &in[i]);
		add_next_index_zval(&list, &point);
	}
	phplv_set_zval(obj, name, &list);
	zval_ptr_dtor(&list);
}

ZEND_FUNCTION(lv_layer_reset)
{
	zval *layer = NULL;
	lv_layer_t *c_layer = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
	ZEND_PARSE_PARAMETERS_END();

	c_layer = phplv_handle_ptr(layer);
	lv_layer_reset(c_layer);
}

ZEND_FUNCTION(lv_draw_dispatch)
{
	ZEND_PARSE_PARAMETERS_NONE();

	PHPLV_THORVG_LOCK();
	lv_draw_dispatch();
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_wait_for_finish)
{
	ZEND_PARSE_PARAMETERS_NONE();

	lv_draw_wait_for_finish();
}

ZEND_FUNCTION(lv_draw_i1_to_argb8888)
{
	zend_long buf_i1;
	zend_long buf_argb8888;
	zend_long width;
	zend_long height;
	zend_long buf_i1_stride;
	zend_long buf_argb8888_stride;
	zend_long index0_color;
	zend_long index1_color;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_LONG(buf_i1)
		Z_PARAM_LONG(buf_argb8888)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
		Z_PARAM_LONG(buf_i1_stride)
		Z_PARAM_LONG(buf_argb8888_stride)
		Z_PARAM_LONG(index0_color)
		Z_PARAM_LONG(index1_color)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_i1_to_argb8888((const void *) (uintptr_t) buf_i1, (void *) (uintptr_t) buf_argb8888, (uint32_t) width, (uint32_t) height, (uint32_t) buf_i1_stride, (uint32_t) buf_argb8888_stride, (uint32_t) index0_color, (uint32_t) index1_color);
}

ZEND_FUNCTION(lv_draw_rgb565_swap)
{
	zend_long buf;
	zend_long buf_size_px;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(buf)
		Z_PARAM_LONG(buf_size_px)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_rgb565_swap((void *) (uintptr_t) buf, (uint32_t) buf_size_px);
}

ZEND_FUNCTION(lv_draw_i1_invert)
{
	zend_long buf;
	zend_long buf_size;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(buf)
		Z_PARAM_LONG(buf_size)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_i1_invert((void *) (uintptr_t) buf, (uint32_t) buf_size);
}

ZEND_FUNCTION(lv_draw_i1_convert_to_vtiled)
{
	zend_long buf;
	zend_long buf_size;
	zend_long width;
	zend_long height;
	zend_long out_buf;
	zend_long out_buf_size;
	bool bit_order_lsb;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_LONG(buf)
		Z_PARAM_LONG(buf_size)
		Z_PARAM_LONG(width)
		Z_PARAM_LONG(height)
		Z_PARAM_LONG(out_buf)
		Z_PARAM_LONG(out_buf_size)
		Z_PARAM_BOOL(bit_order_lsb)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_i1_convert_to_vtiled((const void *) (uintptr_t) buf, (uint32_t) buf_size, (uint32_t) width, (uint32_t) height, (void *) (uintptr_t) out_buf, (uint32_t) out_buf_size, bit_order_lsb);
}

ZEND_FUNCTION(lv_draw_rotate)
{
	zend_long src;
	zend_long dest;
	zend_long src_width;
	zend_long src_height;
	zend_long src_stride;
	zend_long dest_stride;
	zend_long rotation;
	zend_long color_format;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_LONG(src)
		Z_PARAM_LONG(dest)
		Z_PARAM_LONG(src_width)
		Z_PARAM_LONG(src_height)
		Z_PARAM_LONG(src_stride)
		Z_PARAM_LONG(dest_stride)
		Z_PARAM_LONG(rotation)
		Z_PARAM_LONG(color_format)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_rotate((const void *) (uintptr_t) src, (void *) (uintptr_t) dest, (int32_t) src_width, (int32_t) src_height, (int32_t) src_stride, (int32_t) dest_stride, (lv_display_rotation_t) rotation, (lv_color_format_t) color_format);
}

ZEND_FUNCTION(lv_draw_rect_dsc_init)
{
	zval *dsc;
	lv_draw_rect_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_rect_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_rect_dsc_init(&c);
	phplv_draw_rect_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_rect)
{
	zval *layer, *dsc, *coords;
	lv_layer_t *l;
	lv_draw_rect_dsc_t c;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_rect_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(coords, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_rect_dsc_init(&c);
	if (!phplv_draw_rect_dsc_in(dsc, &c) || !phplv_area_in(coords, &a)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_rect(l, &c, &a);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_fill_dsc_init)
{
	zval *dsc;
	lv_draw_fill_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_fill_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_fill_dsc_init(&c);
	phplv_draw_fill_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_fill)
{
	zval *layer, *dsc, *coords;
	lv_layer_t *l;
	lv_draw_fill_dsc_t c;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_fill_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(coords, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_fill_dsc_init(&c);
	if (!phplv_draw_fill_dsc_in(dsc, &c) || !phplv_area_in(coords, &a)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_fill(l, &c, &a);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_border_dsc_init)
{
	zval *dsc;
	lv_draw_border_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_border_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_border_dsc_init(&c);
	phplv_draw_border_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_border)
{
	zval *layer, *dsc, *coords;
	lv_layer_t *l;
	lv_draw_border_dsc_t c;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_border_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(coords, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_border_dsc_init(&c);
	if (!phplv_draw_border_dsc_in(dsc, &c) || !phplv_area_in(coords, &a)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_border(l, &c, &a);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_box_shadow_dsc_init)
{
	zval *dsc;
	lv_draw_box_shadow_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_box_shadow_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_box_shadow_dsc_init(&c);
	phplv_draw_box_shadow_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_box_shadow)
{
	zval *layer, *dsc, *coords;
	lv_layer_t *l;
	lv_draw_box_shadow_dsc_t c;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_box_shadow_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(coords, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_box_shadow_dsc_init(&c);
	if (!phplv_draw_box_shadow_dsc_in(dsc, &c) || !phplv_area_in(coords, &a)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_box_shadow(l, &c, &a);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_line_dsc_init)
{
	zval *dsc;
	lv_draw_line_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_line_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_line_dsc_init(&c);
	phplv_draw_line_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_line)
{
	zval *layer, *dsc;
	lv_layer_t *l;
	lv_draw_line_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_line_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_line_dsc_init(&c);
	if (!phplv_draw_line_dsc_in(dsc, &c)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_line(l, &c);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_arc_dsc_init)
{
	zval *dsc;
	lv_draw_arc_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_arc_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_arc_dsc_init(&c);
	phplv_draw_arc_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_arc)
{
	zval *layer, *dsc;
	lv_layer_t *l;
	lv_draw_arc_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_arc_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_arc_dsc_init(&c);
	if (!phplv_draw_arc_dsc_in(dsc, &c)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_arc(l, &c);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_triangle_dsc_init)
{
	zval *draw_dsc;
	lv_draw_triangle_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(draw_dsc, phplv_ce_lv_draw_triangle_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_triangle_dsc_init(&c);
	phplv_draw_triangle_dsc_out(draw_dsc, &c);
}

ZEND_FUNCTION(lv_draw_triangle)
{
	zval *layer, *draw_dsc;
	lv_layer_t *l;
	lv_draw_triangle_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(draw_dsc, phplv_ce_lv_draw_triangle_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_triangle_dsc_init(&c);
	if (!phplv_draw_triangle_dsc_in(draw_dsc, &c)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_triangle(l, &c);
	PHPLV_THORVG_UNLOCK();
}

zend_class_entry *phplv_ce_lv_image_header_t;

ZEND_FUNCTION(lv_image_decoder_get_info)
{
	zval *src, *header;
	lv_image_header_t h;
	lv_result_t res;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(src)
		Z_PARAM_OBJECT_OF_CLASS(header, phplv_ce_lv_image_header_t)
	ZEND_PARSE_PARAMETERS_END();

	ZVAL_DEREF(src);
	memset(&h, 0, sizeof(h));
	res = lv_image_decoder_get_info(phplv_image_src_arg(src), &h);
	phplv_set_long(header, "cf", h.cf);
	phplv_set_long(header, "flags", h.flags);
	phplv_set_long(header, "w", h.w);
	phplv_set_long(header, "h", h.h);
	phplv_set_long(header, "stride", h.stride);
	RETURN_LONG(res);
}

zend_class_entry *phplv_ce_lv_image_decoder_dsc_t;

PHPLV_HANDLE_METHODS(lv_image_decoder_dsc_t)

ZEND_FUNCTION(lv_image_decoder_open)
{
	zval *dsc, *src, *args, handle;
	lv_result_t res;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(dsc)
		Z_PARAM_ZVAL(src)
		Z_PARAM_ZVAL(args)
	ZEND_PARSE_PARAMETERS_END();

	(void) args;
	ZVAL_DEREF(src);
	res = lv_image_decoder_open(
		phplv_box_owned(&handle, sizeof(lv_image_decoder_dsc_t), phplv_ce_lv_image_decoder_dsc_t),
		phplv_image_src_arg(src),
		NULL);
	ZEND_TRY_ASSIGN_REF_TMP(dsc, &handle);
	RETURN_LONG(res);
}

ZEND_FUNCTION(lv_image_decoder_close)
{
	zval *dsc = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(dsc, phplv_ce_lv_image_decoder_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_image_decoder_close(dsc == NULL ? NULL : phplv_handle_ptr(dsc));
}

ZEND_FUNCTION(lv_draw_image_dsc_init)
{
	zval *dsc;
	lv_draw_image_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_image_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_image_dsc_init(&c);
	phplv_draw_image_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_image)
{
	zval *layer, *dsc, *coords;
	lv_layer_t *l;
	lv_draw_image_dsc_t c;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_image_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(coords, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_image_dsc_init(&c);
	if (!phplv_draw_image_dsc_in(dsc, &c) || !phplv_area_in(coords, &a)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_image(l, &c, &a);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_label_dsc_init)
{
	zval *dsc;
	lv_draw_label_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_label_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_label_dsc_init(&c);
	phplv_draw_label_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_label)
{
	zval *layer, *dsc, *coords;
	lv_layer_t *l;
	lv_draw_label_dsc_t c;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_label_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(coords, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_label_dsc_init(&c);
	if (!phplv_draw_label_dsc_in(dsc, &c) || !phplv_area_in(coords, &a)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_label(l, &c, &a);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_mask_rect_dsc_init)
{
	zval *dsc;
	lv_draw_mask_rect_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_mask_rect_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_mask_rect_dsc_init(&c);
	phplv_draw_mask_rect_dsc_out(dsc, &c);
}

ZEND_FUNCTION(lv_draw_mask_rect)
{
	zval *layer, *dsc;
	lv_layer_t *l;
	lv_draw_mask_rect_dsc_t c;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_mask_rect_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	/* The C struct starts from LVGL's own init, which sets the fields PHP does not see. */
	lv_draw_mask_rect_dsc_init(&c);
	if (!phplv_draw_mask_rect_dsc_in(dsc, &c)) {
		RETURN_THROWS();
	}
	PHPLV_THORVG_LOCK();
	lv_draw_mask_rect(l, &c);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_layer_init)
{
	zval *layer, handle;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(layer)
	ZEND_PARSE_PARAMETERS_END();

	lv_layer_init(phplv_box_owned(&handle, sizeof(lv_layer_t), phplv_ce_lv_layer_t));
	ZEND_TRY_ASSIGN_REF_TMP(layer, &handle);
}

ZEND_FUNCTION(lv_draw_layer_create)
{
	zval *parent_layer, *area;
	zend_long color_format;
	lv_layer_t *parent;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(parent_layer, phplv_ce_lv_layer_t)
		Z_PARAM_LONG(color_format)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	parent = phplv_live_ptr(parent_layer, 1);
	if (EG(exception) || !phplv_area_in(area, &a)) {
		RETURN_THROWS();
	}
	phplv_box(return_value, lv_draw_layer_create(parent, (lv_color_format_t) color_format, &a), phplv_ce_lv_layer_t);
}

ZEND_FUNCTION(lv_draw_layer_delete)
{
	zval *layer;
	lv_layer_t *l;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	lv_draw_layer_delete(l);
	phplv_release(Z_OBJ_P(layer));
}

ZEND_FUNCTION(lv_draw_layer)
{
	zval *layer, *dsc, *coords;
	lv_layer_t *l;
	lv_draw_image_dsc_t c;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(layer, phplv_ce_lv_layer_t)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_draw_image_dsc_t)
		Z_PARAM_OBJECT_OF_CLASS(coords, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	l = phplv_handle_ptr(layer);
	lv_draw_image_dsc_init(&c);
	if (!phplv_draw_image_dsc_in(dsc, &c) || !phplv_area_in(coords, &a)) {
		RETURN_THROWS();
	}
	if (!PHPLV_PROBE_OFF("lvgl-layer-src")) {
		zval tmp;
		zval *src = zend_read_property(Z_OBJCE_P(dsc), Z_OBJ_P(dsc), "src", sizeof("src") - 1, false, &tmp);

		ZVAL_DEREF(src);
		if (Z_TYPE_P(src) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(src), phplv_ce_lv_layer_t)) {
			zend_argument_value_error(2, "must have an lv_layer_t as its src"); /* binding:lvgl-layer-src */
			RETURN_THROWS();
		}
	}
	PHPLV_THORVG_LOCK();
	lv_draw_layer(l, &c, &a);
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_draw_arc_get_area)
{
	zend_long x, y, radius, w;
	double start_angle, end_angle;
	bool rounded;
	zval *area;
	lv_area_t a;

	ZEND_PARSE_PARAMETERS_START(8, 8)
		Z_PARAM_LONG(x)
		Z_PARAM_LONG(y)
		Z_PARAM_LONG(radius)
		Z_PARAM_DOUBLE(start_angle)
		Z_PARAM_DOUBLE(end_angle)
		Z_PARAM_LONG(w)
		Z_PARAM_BOOL(rounded)
		Z_PARAM_OBJECT_OF_CLASS(area, phplv_ce_lv_area_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_draw_arc_get_area((int32_t) x, (int32_t) y, (uint16_t) radius, (lv_value_precise_t) start_angle,
		(lv_value_precise_t) end_angle, (int32_t) w, rounded, &a);
	phplv_area_out(area, &a);
}

/* $_clip_area: the struct's field (lv_draw.h, struct _lv_layer_t), the clip LVGL copies into each draw task
 * (lv_draw.c, lv_draw_add_task) and vector scissor (lv_draw_vector.c) added to the layer. It is read from the
 * struct each time as a new lv_area_t, never cached, and the declared property is brought up to date from the
 * struct whenever PHP lists the object's properties. An assigned lv_area_t is checked against the property's
 * type by PHP, written with no cache slot (a filled slot lets the VM write the declared property directly on the
 * next assignment and never reach this handler), and copied into the struct. A handle holding NULL answers an
 * all-zero area, as lv_draw_buf_t's fields answer 0; assigning to it would write through NULL and is refused. */
static zend_object_handlers phplv_layer_handlers;
static zend_object *(*phplv_layer_create_handle)(zend_class_entry *ce);

static void phplv_layer_clip_area_out(zend_object *obj, zval *rv)
{
	lv_layer_t *layer = phplv_handle_from(obj)->ptr;
	lv_area_t zero = {0};

	phplv_area_new(rv, layer == NULL ? &zero : &layer->_clip_area);
}

static zval *phplv_layer_read_property(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	if (zend_string_equals_literal(name, "_clip_area")) {
		phplv_layer_clip_area_out(obj, rv);
		return rv;
	}
	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

static zval *phplv_layer_write_property(zend_object *obj, zend_string *name, zval *value, void **cache_slot)
{
	if (!zend_string_equals_literal(name, "_clip_area")) {
		return zend_std_write_property(obj, name, value, cache_slot);
	}

	lv_layer_t *layer = phplv_handle_from(obj)->ptr;

	if (!PHPLV_PROBE_OFF("lvgl-null-layer-clip") && layer == NULL) {
		zend_throw_error(NULL, "lv_layer_t::$_clip_area cannot be assigned: the layer holds NULL: LVGL freed it, its callback returned, or it was made from address 0"); /* binding:lvgl-null-layer-clip */
		return &EG(error_zval);
	}

	zval *written = zend_std_write_property(obj, name, value, NULL);
	lv_area_t area;

	if (!EG(exception) && phplv_area_in(value, &area)) {
		layer->_clip_area = area;
	}
	return written;
}

static zval *phplv_layer_get_property_ptr_ptr(zend_object *obj, zend_string *name, int type, void **cache_slot)
{
	if (zend_string_equals_literal(name, "_clip_area")) {
		return NULL;
	}
	return zend_std_get_property_ptr_ptr(obj, name, type, cache_slot);
}

static HashTable *phplv_layer_get_properties(zend_object *obj)
{
	zval area;

	phplv_layer_clip_area_out(obj, &area);
	phplv_declared_property_sync(obj, "_clip_area", sizeof("_clip_area") - 1, &area);
	zval_ptr_dtor(&area);
	return zend_std_get_properties(obj);
}

/* The handle's own create, with the layer's handlers, which are filled at registration. */
static zend_object *phplv_layer_create_object(zend_class_entry *ce)
{
	zend_object *obj = phplv_layer_create_handle(ce);

	obj->handlers = &phplv_layer_handlers;
	return obj;
}

void phplv_register_draw(int module_number)
{
	phplv_ce_lv_layer_t = register_class_lv_layer_t();
	phplv_handle_setup(phplv_ce_lv_layer_t);
	memcpy(&phplv_layer_handlers, phplv_ce_lv_layer_t->default_object_handlers, sizeof(zend_object_handlers));
	phplv_layer_handlers.read_property = phplv_layer_read_property;
	phplv_layer_handlers.write_property = phplv_layer_write_property;
	phplv_layer_handlers.get_property_ptr_ptr = phplv_layer_get_property_ptr_ptr;
	phplv_layer_handlers.get_properties = phplv_layer_get_properties;
	phplv_layer_handlers.get_gc = phplv_declared_property_get_gc;
	phplv_layer_create_handle = phplv_ce_lv_layer_t->create_object;
	phplv_ce_lv_layer_t->create_object = phplv_layer_create_object;
	phplv_ce_lv_layer_t->default_object_handlers = &phplv_layer_handlers;
	phplv_ce_lv_draw_dsc_base_t = register_class_lv_draw_dsc_base_t();
	phplv_struct_setup(phplv_ce_lv_draw_dsc_base_t);
	phplv_ce_lv_draw_rect_dsc_t = register_class_lv_draw_rect_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_rect_dsc_t);
	phplv_ce_lv_draw_fill_dsc_t = register_class_lv_draw_fill_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_fill_dsc_t);
	phplv_ce_lv_draw_border_dsc_t = register_class_lv_draw_border_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_border_dsc_t);
	phplv_ce_lv_draw_box_shadow_dsc_t = register_class_lv_draw_box_shadow_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_box_shadow_dsc_t);
	phplv_ce_lv_draw_line_dsc_t = register_class_lv_draw_line_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_line_dsc_t);
	phplv_ce_lv_draw_arc_dsc_t = register_class_lv_draw_arc_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_arc_dsc_t);
	phplv_ce_lv_draw_triangle_dsc_t = register_class_lv_draw_triangle_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_triangle_dsc_t);
	phplv_ce_lv_draw_image_dsc_t = register_class_lv_draw_image_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_image_dsc_t);
	phplv_ce_lv_image_header_t = register_class_lv_image_header_t();
	phplv_struct_setup(phplv_ce_lv_image_header_t);
	phplv_ce_lv_image_decoder_dsc_t = register_class_lv_image_decoder_dsc_t();
	phplv_handle_setup(phplv_ce_lv_image_decoder_dsc_t);
	phplv_ce_lv_draw_label_dsc_t = register_class_lv_draw_label_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_label_dsc_t);
	phplv_ce_lv_draw_mask_rect_dsc_t = register_class_lv_draw_mask_rect_dsc_t();
	phplv_struct_setup(phplv_ce_lv_draw_mask_rect_dsc_t);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
