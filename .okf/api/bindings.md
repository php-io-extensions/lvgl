---
type: API
title: Bindings
description: Every bound LVGL function, handle, struct and constant group, by the stub that declares it.
resource: stubs/
tags: [lvgl, api]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-13T13:00:00-05:00 }
sources:
  - id: stubs
    resource: stubs/
    title: The stubs
---

# Overview

| Stub | C file | Functions | Classes |
|---|---|---|---|
| `lvgl.stub.php` | `src/lvgl.c` | — | — (the C enum and macro constants: `LV_RESULT_*`, `LV_COLOR_FORMAT_*`, `LV_OPA_*`, `LV_DISPLAY_RENDER_MODE_*`, `LV_DISPLAY_ROTATION_*`, `LV_EVENT_*`, `LV_ALIGN_*`, `LV_GRAD_DIR_*`, `LV_GRAD_EXTEND_*`, `LV_BORDER_SIDE_*`, `LV_BLEND_MODE_*`, `LV_BLUR_QUALITY_*`, `LV_IMAGE_FLAGS_*`, `LV_PALETTE_*`, `LV_VECTOR_*`, `LV_GRADIENT_MAX_STOPS`, `LV_INV_BUF_SIZE`, `LV_SCALE_NONE`, `LV_FONT_KERNING_*`, `LV_FREETYPE_FONT_STYLE_*`, `LV_FREETYPE_FONT_RENDER_MODE_*`, `LV_FREETYPE_CACHE_FT_GLYPH_CNT`, `LV_TEXT_FLAG_*`, `LV_TEXT_ALIGN_*`, `LV_BASE_DIR_*`, `LV_TEXT_DECOR_*`, `LV_DRAW_LABEL_NO_TXT_SEL`) |
| `lv_core.stub.php` | `src/core.c` | 43 | `lv_obj_t`, `lv_event_t`, `lv_event_dsc_t` |
| `lv_display.stub.php` | `src/display.c` | 54 | `lv_display_t` |
| `lv_area.stub.php` | `src/area.c` | 20 | `lv_area_t`, `lv_point_t`, `lv_point_precise_t` |
| `lv_color.stub.php` | `src/color.c` | 41 | `lv_color_t`, `lv_color32_t`, `lv_color16_t`, `lv_color_hsv_t`, `lv_grad_dsc_t` |
| `lv_draw.stub.php` | `src/draw.c`, `src/draw_dsc.c` | 36 | `lv_layer_t` (its `$_clip_area` field), `lv_draw_dsc_base_t`, `lv_draw_rect_dsc_t`, `lv_draw_fill_dsc_t`, `lv_draw_border_dsc_t`, `lv_draw_box_shadow_dsc_t`, `lv_draw_line_dsc_t`, `lv_draw_arc_dsc_t`, `lv_draw_triangle_dsc_t`, `lv_draw_image_dsc_t`, `lv_image_header_t`, `lv_image_decoder_dsc_t`, `lv_draw_label_dsc_t`, `lv_draw_mask_rect_dsc_t` |
| `lv_font.stub.php` | `src/font.c` | 19 | `lv_font_t` (its six metric fields), `lv_font_info_t` |
| `lv_draw_buf.stub.php` | `src/draw_buf.c` | 19 | `lv_draw_buf_t` |
| `lv_canvas.stub.php` | `src/canvas.c` | 13 | — |
| `lv_vector.stub.php` | `src/vector.c` | 67 (one a binding addition, `lv_vector_path_append_segments`) | `lv_fpoint_t`, `lv_grad_stop_t`, `lv_matrix_t`, `lv_vector_path_t`, `lv_draw_vector_dsc_t` |

The function names of each stub are its `function` lines; [SUPPORT.md](/SUPPORT.md) lists every function of the measured headers, bound or not.

[^stubs]: The stubs
