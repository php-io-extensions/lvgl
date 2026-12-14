#ifndef PHPLV_DRAW_DSC_H
#define PHPLV_DRAW_DSC_H

#include "runtime.h"

/* An image source property: a draw buffer handle (its native pointer) or null. */
bool phplv_draw_buf_src_in(zval *obj, const char *name, const void **out);
void phplv_draw_buf_src_out(zval *obj, const char *name, const void *src);
/* lv_draw_image_dsc_t's src: a draw buffer or layer handle, a file path, or null. */
bool phplv_image_src_in(zval *obj, const char *name, const void **out);
/* lv_image_decoder_get_info's src argument: a draw buffer handle or a file path. */
const void *phplv_image_src_arg(zval *src);
/* The three points of a triangle, as a list of lv_point_precise_t. */
bool phplv_points3_in(zval *obj, const char *name, lv_point_precise_t *out);
void phplv_points3_out(zval *obj, const char *name, const lv_point_precise_t *in);

extern zend_class_entry *phplv_ce_lv_draw_dsc_base_t;
bool phplv_draw_dsc_base_in(zval *obj, lv_draw_dsc_base_t *dsc);
void phplv_draw_dsc_base_out(zval *obj, const lv_draw_dsc_base_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_rect_dsc_t;
bool phplv_draw_rect_dsc_in(zval *obj, lv_draw_rect_dsc_t *dsc);
void phplv_draw_rect_dsc_out(zval *obj, const lv_draw_rect_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_fill_dsc_t;
bool phplv_draw_fill_dsc_in(zval *obj, lv_draw_fill_dsc_t *dsc);
void phplv_draw_fill_dsc_out(zval *obj, const lv_draw_fill_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_border_dsc_t;
bool phplv_draw_border_dsc_in(zval *obj, lv_draw_border_dsc_t *dsc);
void phplv_draw_border_dsc_out(zval *obj, const lv_draw_border_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_box_shadow_dsc_t;
bool phplv_draw_box_shadow_dsc_in(zval *obj, lv_draw_box_shadow_dsc_t *dsc);
void phplv_draw_box_shadow_dsc_out(zval *obj, const lv_draw_box_shadow_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_line_dsc_t;
bool phplv_draw_line_dsc_in(zval *obj, lv_draw_line_dsc_t *dsc);
void phplv_draw_line_dsc_out(zval *obj, const lv_draw_line_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_arc_dsc_t;
bool phplv_draw_arc_dsc_in(zval *obj, lv_draw_arc_dsc_t *dsc);
void phplv_draw_arc_dsc_out(zval *obj, const lv_draw_arc_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_triangle_dsc_t;
bool phplv_draw_triangle_dsc_in(zval *obj, lv_draw_triangle_dsc_t *dsc);
void phplv_draw_triangle_dsc_out(zval *obj, const lv_draw_triangle_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_image_dsc_t;
bool phplv_draw_image_dsc_in(zval *obj, lv_draw_image_dsc_t *dsc);
void phplv_draw_image_dsc_out(zval *obj, const lv_draw_image_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_label_dsc_t;
bool phplv_draw_label_dsc_in(zval *obj, lv_draw_label_dsc_t *dsc);
void phplv_draw_label_dsc_out(zval *obj, const lv_draw_label_dsc_t *dsc);
extern zend_class_entry *phplv_ce_lv_draw_mask_rect_dsc_t;
bool phplv_draw_mask_rect_dsc_in(zval *obj, lv_draw_mask_rect_dsc_t *dsc);
void phplv_draw_mask_rect_dsc_out(zval *obj, const lv_draw_mask_rect_dsc_t *dsc);

#endif
