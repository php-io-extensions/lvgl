/* Generated from the descriptor table; one copy-in and one copy-out function per draw descriptor. */

#include "draw_dsc.h"

zend_class_entry *phplv_ce_lv_draw_dsc_base_t;

bool phplv_draw_dsc_base_in(zval *obj, lv_draw_dsc_base_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if (!phplv_prop_long(obj, "part", &l)) return false;
	dsc->part = l;
	if (!phplv_prop_long(obj, "id1", &l)) return false;
	dsc->id1 = l;
	if (!phplv_prop_long(obj, "id2", &l)) return false;
	dsc->id2 = l;
	if (!phplv_prop_long(obj, "drop_shadow_ofs_x", &l)) return false;
	dsc->drop_shadow_ofs_x = l;
	if (!phplv_prop_long(obj, "drop_shadow_ofs_y", &l)) return false;
	dsc->drop_shadow_ofs_y = l;
	if ((sub = phplv_prop_object(obj, "drop_shadow_color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->drop_shadow_color)) return false;
	if (!phplv_prop_long(obj, "drop_shadow_opa", &l)) return false;
	dsc->drop_shadow_opa = l;
	if (!phplv_prop_long(obj, "drop_shadow_blur_radius", &l)) return false;
	dsc->drop_shadow_blur_radius = l;
	if (!phplv_prop_long(obj, "drop_shadow_quality", &l)) return false;
	dsc->drop_shadow_quality = l;
	return true;
}

void phplv_draw_dsc_base_out(zval *obj, const lv_draw_dsc_base_t *dsc)
{
	zval sub;

	(void) sub;
	phplv_set_long(obj, "part", dsc->part);
	phplv_set_long(obj, "id1", dsc->id1);
	phplv_set_long(obj, "id2", dsc->id2);
	phplv_set_long(obj, "drop_shadow_ofs_x", dsc->drop_shadow_ofs_x);
	phplv_set_long(obj, "drop_shadow_ofs_y", dsc->drop_shadow_ofs_y);
	phplv_color_new(&sub, dsc->drop_shadow_color);
	phplv_set_zval(obj, "drop_shadow_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "drop_shadow_opa", dsc->drop_shadow_opa);
	phplv_set_long(obj, "drop_shadow_blur_radius", dsc->drop_shadow_blur_radius);
	phplv_set_long(obj, "drop_shadow_quality", dsc->drop_shadow_quality);
}

zend_class_entry *phplv_ce_lv_draw_rect_dsc_t;

bool phplv_draw_rect_dsc_in(zval *obj, lv_draw_rect_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if (!phplv_prop_long(obj, "radius", &l)) return false;
	dsc->radius = l;
	if (!phplv_prop_long(obj, "bg_opa", &l)) return false;
	dsc->bg_opa = l;
	if ((sub = phplv_prop_object(obj, "bg_color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->bg_color)) return false;
	if ((sub = phplv_prop_object(obj, "bg_grad", phplv_ce_lv_grad_dsc_t)) == NULL) return false;
	dsc->bg_grad = *phplv_grad_ptr(sub);
	if (!phplv_draw_buf_src_in(obj, "bg_image_src", &dsc->bg_image_src)) return false;
	if ((sub = phplv_prop_object(obj, "bg_image_recolor", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->bg_image_recolor)) return false;
	if (!phplv_prop_long(obj, "bg_image_opa", &l)) return false;
	dsc->bg_image_opa = l;
	if (!phplv_prop_long(obj, "bg_image_recolor_opa", &l)) return false;
	dsc->bg_image_recolor_opa = l;
	if (!phplv_prop_long(obj, "bg_image_tiled", &l)) return false;
	dsc->bg_image_tiled = l;
	if (!phplv_prop_long(obj, "border_opa", &l)) return false;
	dsc->border_opa = l;
	if ((sub = phplv_prop_object(obj, "border_color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->border_color)) return false;
	if (!phplv_prop_long(obj, "border_width", &l)) return false;
	dsc->border_width = l;
	if (!phplv_prop_long(obj, "border_side", &l)) return false;
	dsc->border_side = l;
	if (!phplv_prop_long(obj, "border_post", &l)) return false;
	dsc->border_post = l;
	if (!phplv_prop_long(obj, "outline_opa", &l)) return false;
	dsc->outline_opa = l;
	if ((sub = phplv_prop_object(obj, "outline_color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->outline_color)) return false;
	if (!phplv_prop_long(obj, "outline_width", &l)) return false;
	dsc->outline_width = l;
	if (!phplv_prop_long(obj, "outline_pad", &l)) return false;
	dsc->outline_pad = l;
	if (!phplv_prop_long(obj, "shadow_opa", &l)) return false;
	dsc->shadow_opa = l;
	if ((sub = phplv_prop_object(obj, "shadow_color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->shadow_color)) return false;
	if (!phplv_prop_long(obj, "shadow_width", &l)) return false;
	dsc->shadow_width = l;
	if (!phplv_prop_long(obj, "shadow_offset_x", &l)) return false;
	dsc->shadow_offset_x = l;
	if (!phplv_prop_long(obj, "shadow_offset_y", &l)) return false;
	dsc->shadow_offset_y = l;
	if (!phplv_prop_long(obj, "shadow_spread", &l)) return false;
	dsc->shadow_spread = l;
	return true;
}

void phplv_draw_rect_dsc_out(zval *obj, const lv_draw_rect_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "radius", dsc->radius);
	phplv_set_long(obj, "bg_opa", dsc->bg_opa);
	phplv_color_new(&sub, dsc->bg_color);
	phplv_set_zval(obj, "bg_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_grad_new(&sub, &dsc->bg_grad);
	phplv_set_zval(obj, "bg_grad", &sub);
	zval_ptr_dtor(&sub);
	phplv_draw_buf_src_out(obj, "bg_image_src", dsc->bg_image_src);
	phplv_color_new(&sub, dsc->bg_image_recolor);
	phplv_set_zval(obj, "bg_image_recolor", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "bg_image_opa", dsc->bg_image_opa);
	phplv_set_long(obj, "bg_image_recolor_opa", dsc->bg_image_recolor_opa);
	phplv_set_long(obj, "bg_image_tiled", dsc->bg_image_tiled);
	phplv_set_long(obj, "border_opa", dsc->border_opa);
	phplv_color_new(&sub, dsc->border_color);
	phplv_set_zval(obj, "border_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "border_width", dsc->border_width);
	phplv_set_long(obj, "border_side", dsc->border_side);
	phplv_set_long(obj, "border_post", dsc->border_post);
	phplv_set_long(obj, "outline_opa", dsc->outline_opa);
	phplv_color_new(&sub, dsc->outline_color);
	phplv_set_zval(obj, "outline_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "outline_width", dsc->outline_width);
	phplv_set_long(obj, "outline_pad", dsc->outline_pad);
	phplv_set_long(obj, "shadow_opa", dsc->shadow_opa);
	phplv_color_new(&sub, dsc->shadow_color);
	phplv_set_zval(obj, "shadow_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "shadow_width", dsc->shadow_width);
	phplv_set_long(obj, "shadow_offset_x", dsc->shadow_offset_x);
	phplv_set_long(obj, "shadow_offset_y", dsc->shadow_offset_y);
	phplv_set_long(obj, "shadow_spread", dsc->shadow_spread);
}

zend_class_entry *phplv_ce_lv_draw_fill_dsc_t;

bool phplv_draw_fill_dsc_in(zval *obj, lv_draw_fill_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if (!phplv_prop_long(obj, "radius", &l)) return false;
	dsc->radius = l;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if ((sub = phplv_prop_object(obj, "color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->color)) return false;
	if ((sub = phplv_prop_object(obj, "grad", phplv_ce_lv_grad_dsc_t)) == NULL) return false;
	dsc->grad = *phplv_grad_ptr(sub);
	return true;
}

void phplv_draw_fill_dsc_out(zval *obj, const lv_draw_fill_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "radius", dsc->radius);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_color_new(&sub, dsc->color);
	phplv_set_zval(obj, "color", &sub);
	zval_ptr_dtor(&sub);
	phplv_grad_new(&sub, &dsc->grad);
	phplv_set_zval(obj, "grad", &sub);
	zval_ptr_dtor(&sub);
}

zend_class_entry *phplv_ce_lv_draw_border_dsc_t;

bool phplv_draw_border_dsc_in(zval *obj, lv_draw_border_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if (!phplv_prop_long(obj, "radius", &l)) return false;
	dsc->radius = l;
	if ((sub = phplv_prop_object(obj, "color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->color)) return false;
	if (!phplv_prop_long(obj, "width", &l)) return false;
	dsc->width = l;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if (!phplv_prop_long(obj, "side", &l)) return false;
	dsc->side = l;
	return true;
}

void phplv_draw_border_dsc_out(zval *obj, const lv_draw_border_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "radius", dsc->radius);
	phplv_color_new(&sub, dsc->color);
	phplv_set_zval(obj, "color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "width", dsc->width);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_set_long(obj, "side", dsc->side);
}

zend_class_entry *phplv_ce_lv_draw_box_shadow_dsc_t;

bool phplv_draw_box_shadow_dsc_in(zval *obj, lv_draw_box_shadow_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if (!phplv_prop_long(obj, "radius", &l)) return false;
	dsc->radius = l;
	if ((sub = phplv_prop_object(obj, "color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->color)) return false;
	if (!phplv_prop_long(obj, "width", &l)) return false;
	dsc->width = l;
	if (!phplv_prop_long(obj, "spread", &l)) return false;
	dsc->spread = l;
	if (!phplv_prop_long(obj, "ofs_x", &l)) return false;
	dsc->ofs_x = l;
	if (!phplv_prop_long(obj, "ofs_y", &l)) return false;
	dsc->ofs_y = l;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if (!phplv_prop_long(obj, "bg_cover", &l)) return false;
	dsc->bg_cover = l;
	return true;
}

void phplv_draw_box_shadow_dsc_out(zval *obj, const lv_draw_box_shadow_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "radius", dsc->radius);
	phplv_color_new(&sub, dsc->color);
	phplv_set_zval(obj, "color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "width", dsc->width);
	phplv_set_long(obj, "spread", dsc->spread);
	phplv_set_long(obj, "ofs_x", dsc->ofs_x);
	phplv_set_long(obj, "ofs_y", dsc->ofs_y);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_set_long(obj, "bg_cover", dsc->bg_cover);
}

zend_class_entry *phplv_ce_lv_draw_line_dsc_t;

bool phplv_draw_line_dsc_in(zval *obj, lv_draw_line_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if ((sub = phplv_prop_object(obj, "p1", phplv_ce_lv_point_precise_t)) == NULL || !phplv_point_precise_in(sub, &dsc->p1)) return false;
	if ((sub = phplv_prop_object(obj, "p2", phplv_ce_lv_point_precise_t)) == NULL || !phplv_point_precise_in(sub, &dsc->p2)) return false;
	if ((sub = phplv_prop_object(obj, "color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->color)) return false;
	if (!phplv_prop_long(obj, "width", &l)) return false;
	dsc->width = l;
	if (!phplv_prop_long(obj, "dash_width", &l)) return false;
	dsc->dash_width = l;
	if (!phplv_prop_long(obj, "dash_gap", &l)) return false;
	dsc->dash_gap = l;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if (!phplv_prop_long(obj, "round_start", &l)) return false;
	dsc->round_start = l;
	if (!phplv_prop_long(obj, "round_end", &l)) return false;
	dsc->round_end = l;
	if (!phplv_prop_long(obj, "raw_end", &l)) return false;
	dsc->raw_end = l;
	return true;
}

void phplv_draw_line_dsc_out(zval *obj, const lv_draw_line_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_point_precise_new(&sub, &dsc->p1);
	phplv_set_zval(obj, "p1", &sub);
	zval_ptr_dtor(&sub);
	phplv_point_precise_new(&sub, &dsc->p2);
	phplv_set_zval(obj, "p2", &sub);
	zval_ptr_dtor(&sub);
	phplv_color_new(&sub, dsc->color);
	phplv_set_zval(obj, "color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "width", dsc->width);
	phplv_set_long(obj, "dash_width", dsc->dash_width);
	phplv_set_long(obj, "dash_gap", dsc->dash_gap);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_set_long(obj, "round_start", dsc->round_start);
	phplv_set_long(obj, "round_end", dsc->round_end);
	phplv_set_long(obj, "raw_end", dsc->raw_end);
}

zend_class_entry *phplv_ce_lv_draw_arc_dsc_t;

bool phplv_draw_arc_dsc_in(zval *obj, lv_draw_arc_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if ((sub = phplv_prop_object(obj, "color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->color)) return false;
	if (!phplv_prop_long(obj, "width", &l)) return false;
	dsc->width = l;
	if (!phplv_prop_double(obj, "start_angle", &d)) return false;
	dsc->start_angle = (lv_value_precise_t) d;
	if (!phplv_prop_double(obj, "end_angle", &d)) return false;
	dsc->end_angle = (lv_value_precise_t) d;
	if ((sub = phplv_prop_object(obj, "center", phplv_ce_lv_point_t)) == NULL || !phplv_point_in(sub, &dsc->center)) return false;
	if (!phplv_draw_buf_src_in(obj, "img_src", &dsc->img_src)) return false;
	if (!phplv_prop_long(obj, "radius", &l)) return false;
	dsc->radius = l;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if (!phplv_prop_long(obj, "rounded", &l)) return false;
	dsc->rounded = l;
	return true;
}

void phplv_draw_arc_dsc_out(zval *obj, const lv_draw_arc_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_color_new(&sub, dsc->color);
	phplv_set_zval(obj, "color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "width", dsc->width);
	phplv_set_double(obj, "start_angle", dsc->start_angle);
	phplv_set_double(obj, "end_angle", dsc->end_angle);
	phplv_point_new(&sub, &dsc->center);
	phplv_set_zval(obj, "center", &sub);
	zval_ptr_dtor(&sub);
	phplv_draw_buf_src_out(obj, "img_src", dsc->img_src);
	phplv_set_long(obj, "radius", dsc->radius);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_set_long(obj, "rounded", dsc->rounded);
}

zend_class_entry *phplv_ce_lv_draw_triangle_dsc_t;

bool phplv_draw_triangle_dsc_in(zval *obj, lv_draw_triangle_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if (!phplv_points3_in(obj, "p", dsc->p)) return false;
	if ((sub = phplv_prop_object(obj, "color", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->color)) return false;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if ((sub = phplv_prop_object(obj, "grad", phplv_ce_lv_grad_dsc_t)) == NULL) return false;
	dsc->grad = *phplv_grad_ptr(sub);
	return true;
}

void phplv_draw_triangle_dsc_out(zval *obj, const lv_draw_triangle_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_points3_out(obj, "p", dsc->p);
	phplv_color_new(&sub, dsc->color);
	phplv_set_zval(obj, "color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_grad_new(&sub, &dsc->grad);
	phplv_set_zval(obj, "grad", &sub);
	zval_ptr_dtor(&sub);
}

zend_class_entry *phplv_ce_lv_draw_image_dsc_t;

bool phplv_draw_image_dsc_in(zval *obj, lv_draw_image_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if (!phplv_image_src_in(obj, "src", &dsc->src)) return false;
	if (!phplv_prop_long(obj, "clip_radius", &l)) return false;
	dsc->clip_radius = l;
	if (!phplv_prop_long(obj, "rotation", &l)) return false;
	dsc->rotation = l;
	if (!phplv_prop_long(obj, "scale_x", &l)) return false;
	dsc->scale_x = l;
	if (!phplv_prop_long(obj, "scale_y", &l)) return false;
	dsc->scale_y = l;
	if (!phplv_prop_long(obj, "skew_x", &l)) return false;
	dsc->skew_x = l;
	if (!phplv_prop_long(obj, "skew_y", &l)) return false;
	dsc->skew_y = l;
	if ((sub = phplv_prop_object(obj, "pivot", phplv_ce_lv_point_t)) == NULL || !phplv_point_in(sub, &dsc->pivot)) return false;
	if ((sub = phplv_prop_object(obj, "recolor", phplv_ce_lv_color_t)) == NULL || !phplv_color_in(sub, &dsc->recolor)) return false;
	if (!phplv_prop_long(obj, "recolor_opa", &l)) return false;
	dsc->recolor_opa = l;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if (!phplv_prop_long(obj, "blend_mode", &l)) return false;
	dsc->blend_mode = l;
	if (!phplv_prop_long(obj, "antialias", &l)) return false;
	dsc->antialias = l;
	if (!phplv_prop_long(obj, "tile", &l)) return false;
	dsc->tile = l;
	if ((sub = phplv_prop_object(obj, "image_area", phplv_ce_lv_area_t)) == NULL || !phplv_area_in(sub, &dsc->image_area)) return false;
	/* A draw buffer starts with the image header an lv_image_dsc_t starts with, so LVGL's decoder opens it as one. */
	if (!phplv_draw_buf_src_in(obj, "bitmap_mask_src", (const void **) &dsc->bitmap_mask_src)) return false;
	return true;
}

void phplv_draw_image_dsc_out(zval *obj, const lv_draw_image_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_draw_buf_src_out(obj, "src", dsc->src);
	phplv_set_long(obj, "clip_radius", dsc->clip_radius);
	phplv_set_long(obj, "rotation", dsc->rotation);
	phplv_set_long(obj, "scale_x", dsc->scale_x);
	phplv_set_long(obj, "scale_y", dsc->scale_y);
	phplv_set_long(obj, "skew_x", dsc->skew_x);
	phplv_set_long(obj, "skew_y", dsc->skew_y);
	phplv_point_new(&sub, &dsc->pivot);
	phplv_set_zval(obj, "pivot", &sub);
	zval_ptr_dtor(&sub);
	phplv_color_new(&sub, dsc->recolor);
	phplv_set_zval(obj, "recolor", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "recolor_opa", dsc->recolor_opa);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_set_long(obj, "blend_mode", dsc->blend_mode);
	phplv_set_long(obj, "antialias", dsc->antialias);
	phplv_set_long(obj, "tile", dsc->tile);
	phplv_area_new(&sub, &dsc->image_area);
	phplv_set_zval(obj, "image_area", &sub);
	zval_ptr_dtor(&sub);
	phplv_draw_buf_src_out(obj, "bitmap_mask_src", dsc->bitmap_mask_src);
}

zend_class_entry *phplv_ce_lv_draw_label_dsc_t;

/* A property of lv_draw_label_dsc_t or lv_draw_dsc_base_t, whose declared type PHP enforces on every
 * assignment: its value, or NULL with PHP's own uninitialized-property Error pending. */
static zval *phplv_label_prop(zval *obj, const char *name, zval *tmp)
{
	zval *value = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), false, tmp);

	if (EG(exception)) {
		return NULL;
	}
	ZVAL_DEREF(value);
	return value;
}

/* The label's base, field by field: the fields lv_draw_dsc_base_t has PHP set. */
static bool phplv_label_base_in(zval *obj, lv_draw_dsc_base_t *base)
{
	zend_long l;
	zval tmp, *v;

	if (!phplv_prop_long(obj, "part", &l)) return false;
	base->part = l;
	if (!phplv_prop_long(obj, "id1", &l)) return false;
	base->id1 = l;
	if (!phplv_prop_long(obj, "id2", &l)) return false;
	base->id2 = l;
	if (!phplv_prop_long(obj, "drop_shadow_ofs_x", &l)) return false;
	base->drop_shadow_ofs_x = l;
	if (!phplv_prop_long(obj, "drop_shadow_ofs_y", &l)) return false;
	base->drop_shadow_ofs_y = l;
	if ((v = phplv_label_prop(obj, "drop_shadow_color", &tmp)) == NULL || !phplv_color_in(v, &base->drop_shadow_color)) return false;
	if (!phplv_prop_long(obj, "drop_shadow_opa", &l)) return false;
	base->drop_shadow_opa = l;
	if (!phplv_prop_long(obj, "drop_shadow_blur_radius", &l)) return false;
	base->drop_shadow_blur_radius = l;
	if (!phplv_prop_long(obj, "drop_shadow_quality", &l)) return false;
	base->drop_shadow_quality = l;
	return true;
}

/* $text, read as LVGL reads it: lv_draw_label() copies a text marked text_local into the draw task during the
 * call; any other text LVGL keeps by pointer and reads after the call returns, so it is handed over as an
 * interned copy that lives until the request ends, as an image path is. */
static const char *phplv_label_text(zval *value, bool local)
{
	if (Z_TYPE_P(value) != IS_STRING) {
		return NULL;
	}
	if (local) {
		return Z_STRVAL_P(value);
	}
	return ZSTR_VAL(zend_new_interned_string(zend_string_copy(Z_STR_P(value))));
}

bool phplv_draw_label_dsc_in(zval *obj, lv_draw_label_dsc_t *dsc)
{
	zend_long l;
	zval tmp, *v;

	if ((v = phplv_label_prop(obj, "base", &tmp)) == NULL || !phplv_label_base_in(v, &dsc->base)) return false;
	if (!phplv_prop_long(obj, "text_local", &l)) return false;
	dsc->text_local = l;
	if ((v = phplv_label_prop(obj, "text", &tmp)) == NULL) return false;
	dsc->text = phplv_label_text(v, dsc->text_local != 0);
	if ((v = phplv_label_prop(obj, "text_size", &tmp)) == NULL || !phplv_point_in(v, &dsc->text_size)) return false;
	if ((v = phplv_label_prop(obj, "font", &tmp)) == NULL) return false;
	dsc->font = Z_TYPE_P(v) == IS_OBJECT ? phplv_handle_ptr(v) : NULL;
	if ((v = phplv_label_prop(obj, "color", &tmp)) == NULL || !phplv_color_in(v, &dsc->color)) return false;
	if (!phplv_prop_long(obj, "line_space", &l)) return false;
	dsc->line_space = l;
	if (!phplv_prop_long(obj, "letter_space", &l)) return false;
	dsc->letter_space = l;
	if (!phplv_prop_long(obj, "ofs_x", &l)) return false;
	dsc->ofs_x = l;
	if (!phplv_prop_long(obj, "ofs_y", &l)) return false;
	dsc->ofs_y = l;
	if (!phplv_prop_long(obj, "rotation", &l)) return false;
	dsc->rotation = l;
	if (!phplv_prop_long(obj, "sel_start", &l)) return false;
	dsc->sel_start = l;
	if (!phplv_prop_long(obj, "sel_end", &l)) return false;
	dsc->sel_end = l;
	if ((v = phplv_label_prop(obj, "sel_color", &tmp)) == NULL || !phplv_color_in(v, &dsc->sel_color)) return false;
	if ((v = phplv_label_prop(obj, "sel_bg_color", &tmp)) == NULL || !phplv_color_in(v, &dsc->sel_bg_color)) return false;
	if (!phplv_prop_long(obj, "text_length", &l)) return false;
	dsc->text_length = l;
	if (!phplv_prop_long(obj, "align", &l)) return false;
	dsc->align = l;
	if (!phplv_prop_long(obj, "bidi_dir", &l)) return false;
	dsc->bidi_dir = l;
	if (!phplv_prop_long(obj, "opa", &l)) return false;
	dsc->opa = l;
	if (!phplv_prop_long(obj, "outline_stroke_opa", &l)) return false;
	dsc->outline_stroke_opa = l;
	if (!phplv_prop_long(obj, "decor", &l)) return false;
	dsc->decor = l;
	if (!phplv_prop_long(obj, "flag", &l)) return false;
	dsc->flag = l;
	if (!phplv_prop_long(obj, "text_static", &l)) return false;
	dsc->text_static = l;
	if (!phplv_prop_long(obj, "has_bided", &l)) return false;
	dsc->has_bided = l;
	if ((v = phplv_label_prop(obj, "outline_stroke_color", &tmp)) == NULL || !phplv_color_in(v, &dsc->outline_stroke_color)) return false;
	if (!phplv_prop_long(obj, "outline_stroke_width", &l)) return false;
	dsc->outline_stroke_width = l;
	return true;
}

void phplv_draw_label_dsc_out(zval *obj, const lv_draw_label_dsc_t *dsc)
{
	zval sub;

	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	if (dsc->text == NULL) {
		ZVAL_NULL(&sub);
	} else {
		ZVAL_STRING(&sub, dsc->text);
	}
	phplv_set_zval(obj, "text", &sub);
	zval_ptr_dtor(&sub);
	phplv_point_new(&sub, &dsc->text_size);
	phplv_set_zval(obj, "text_size", &sub);
	zval_ptr_dtor(&sub);
	/* The init call sets LVGL's default font. */
	phplv_box(&sub, (void *) dsc->font, phplv_ce_lv_font_t);
	phplv_set_zval(obj, "font", &sub);
	zval_ptr_dtor(&sub);
	phplv_color_new(&sub, dsc->color);
	phplv_set_zval(obj, "color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "line_space", dsc->line_space);
	phplv_set_long(obj, "letter_space", dsc->letter_space);
	phplv_set_long(obj, "ofs_x", dsc->ofs_x);
	phplv_set_long(obj, "ofs_y", dsc->ofs_y);
	phplv_set_long(obj, "rotation", dsc->rotation);
	phplv_set_long(obj, "sel_start", dsc->sel_start);
	phplv_set_long(obj, "sel_end", dsc->sel_end);
	phplv_color_new(&sub, dsc->sel_color);
	phplv_set_zval(obj, "sel_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_color_new(&sub, dsc->sel_bg_color);
	phplv_set_zval(obj, "sel_bg_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "text_length", dsc->text_length);
	phplv_set_long(obj, "align", dsc->align);
	phplv_set_long(obj, "bidi_dir", dsc->bidi_dir);
	phplv_set_long(obj, "opa", dsc->opa);
	phplv_set_long(obj, "outline_stroke_opa", dsc->outline_stroke_opa);
	phplv_set_long(obj, "decor", dsc->decor);
	phplv_set_long(obj, "flag", dsc->flag);
	phplv_set_long(obj, "text_local", dsc->text_local);
	phplv_set_long(obj, "text_static", dsc->text_static);
	phplv_set_long(obj, "has_bided", dsc->has_bided);
	phplv_color_new(&sub, dsc->outline_stroke_color);
	phplv_set_zval(obj, "outline_stroke_color", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "outline_stroke_width", dsc->outline_stroke_width);
}

zend_class_entry *phplv_ce_lv_draw_mask_rect_dsc_t;

bool phplv_draw_mask_rect_dsc_in(zval *obj, lv_draw_mask_rect_dsc_t *dsc)
{
	zend_long l;
	double d;
	zval *sub;

	(void) l;
	(void) d;
	(void) sub;
	if ((sub = phplv_prop_object(obj, "base", phplv_ce_lv_draw_dsc_base_t)) == NULL || !phplv_draw_dsc_base_in(sub, &dsc->base)) return false;
	if ((sub = phplv_prop_object(obj, "area", phplv_ce_lv_area_t)) == NULL || !phplv_area_in(sub, &dsc->area)) return false;
	if (!phplv_prop_long(obj, "radius", &l)) return false;
	dsc->radius = l;
	return true;
}

void phplv_draw_mask_rect_dsc_out(zval *obj, const lv_draw_mask_rect_dsc_t *dsc)
{
	zval sub;

	(void) sub;
	object_init_ex(&sub, phplv_ce_lv_draw_dsc_base_t);
	phplv_draw_dsc_base_out(&sub, &dsc->base);
	phplv_set_zval(obj, "base", &sub);
	zval_ptr_dtor(&sub);
	phplv_area_new(&sub, &dsc->area);
	phplv_set_zval(obj, "area", &sub);
	zval_ptr_dtor(&sub);
	phplv_set_long(obj, "radius", dsc->radius);
}
