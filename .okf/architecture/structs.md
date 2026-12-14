---
type: Module
title: Structs
description: Struct classes copied in and out, draw descriptors started from LVGL's own init, the two structs held whole, and list copies sized from what LVGL reads.
resource: src/draw_dsc.c
tags: [lvgl, structs]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-13T13:00:00-05:00 }
sources:
  - id: dsc
    resource: src/draw_dsc.c
    title: Draw descriptor copies
  - id: area
    resource: src/area.c
    title: Area and point copies
---

# Overview

A struct class is `final`, not cloneable, not serializable, with one typed public property per C field under the C name (`phplv_struct_setup`). A `*_in` copy reads each property; a property that was `unset()` makes PHP throw its uninitialized-property `Error` and LVGL is not called. A struct pointer the call writes through is read, passed, and written back to the same object (`phplv_area_out`, `phplv_point_out`, `phplv_color32_out`).[^area]

**Draw descriptors.** `lv_draw_*_dsc_init` fills every property of the PHP object from a C struct LVGL's init filled. A draw call starts its own C struct from the same init call, then copies the properties over it, so the fields PHP does not see keep LVGL's values: the base's `obj`, `layer`, `dsc_size` and `user_data`, the line's `points` and `point_cnt`, the image's `header`, `colorkey` and `sup`, the rectangle's `bg_image_symbol_font` and `bg_image_colorkey`. `src/draw_dsc.c` holds one copy-in and one copy-out function per descriptor. An image source property is an `lv_draw_buf_t` (its pointer) or `null`; the init calls set `null`. The image's `src` also takes a file path, `"A:/abs/path"` through the POSIX file system: LVGL keeps the pointer in the draw task and reads it after `lv_draw_image()` returns, so the path is handed over as an interned copy (`zend_new_interned_string`) that outlives the PHP string. `lv_image_decoder_get_info()` takes a draw buffer or a path the same way and fills an `lv_image_header_t` (`cf`, `flags`, `w`, `h`, `stride`). The image's `bitmap_mask_src` is one too: an A8 or L8 draw buffer that `lv_draw_layer()` masks the layer with, centered on it (`lv_draw_sw_img.c`, `apply_mask`); a draw buffer starts with the image header an `lv_image_dsc_t` starts with, so LVGL's decoder opens it as one. A triangle's `p` must be a list of exactly three `lv_point_precise_t`, else `TypeError`.[^dsc]

**Labels.** `lv_draw_label_dsc_t`'s `text` is read as LVGL reads it. With `text_local` 1, `lv_draw_label()` copies the text into the draw task during the call (`lv_draw_label.c` 137-140), so the PHP string's own bytes are handed over. With `text_local` 0, LVGL keeps the pointer and reads it when the layer is drawn, so the text is handed over as an interned copy, as an image path is. `text_local` is read before `text` for that reason. `font` is an `lv_font_t` or `null`; the init call sets LVGL's default font, the handle `lv_font_get_default()` answers. `hint` is LVGL's and is not read. The label's struct properties are read with `zend_read_property`, their declared types being PHP's to enforce, so the only error a missing one raises is PHP's own uninitialized-property `Error`. `lv_font_info_t` is read the same way for `lv_freetype_font_create_with_info()`: its `name` points into the PHP string during the call, and FreeType keeps its own copy (`lv_freetype_req_face_id`).

**Held whole.** `lv_grad_dsc_t` and `lv_matrix_t` keep their C struct inside the PHP object (zeroed by `new`). The `lv_grad_*` and `lv_matrix_*` calls work on it in place; a descriptor property or a vector transform call copies it. `lv_matrix_t::$m` is the struct's field, `m[3][3]`, read as nine floats in the struct's order from the struct itself; an assigned list is copied as lists are (the first nine values as floats, zero past the list), and the declared property is brought up to date from the struct whenever PHP lists the object's properties. An element is assigned by assigning the whole list.

**Listed fields and the collector.** A field brought up to date when PHP lists the object's properties (`lv_matrix_t::$m`, `lv_layer_t::$_clip_area`) is stored straight into its declared slot (`phplv_declared_property_sync()`, `src/runtime.c`): the extension built the value with the property's type, and PHP's write handler would hold and drop a reference to the object around its type check. Each such class has its own `get_gc`, answering the properties as they stand, because the engine's `zend_std_get_gc` calls `get_properties` for a class that overrides it, during the scan that lowers refcounts: the write handler's dropped reference then freed the object under the collector (`Object was released while assigning`, or a corrupted heap). Tested by collecting each in a cycle.

**Handle fields.** `lv_draw_buf_t::$data` and `$data_size` are the public struct's fields (`lv_draw_buf.h`, `struct _lv_draw_buf_t`), read-only, read from the struct each time through the class's own read handler and never cached: a 1-bit buffer's `$data` is its palette, 8 bytes before the first pixel. A handle holding NULL answers 0 for both, as `pointer()` does. `lv_layer_t::$_clip_area` is the layer's `_clip_area` (`lv_draw.h`, `struct _lv_layer_t`), the clip LVGL copies into each draw task (`lv_draw_add_task`) and vector scissor (`lv_draw_vector.c`) added to the layer: read as a new `lv_area_t` from the struct each time, and an assigned `lv_area_t` copied into it, so setting it before a draw clips that draw. PHP checks an assigned value's type; the declared property is brought up to date from the struct when PHP lists the object's properties. A handle holding NULL answers an all-zero area, and assigning to it is refused (site `lvgl-null-layer-clip`): the write goes through NULL.

**Font fields.** `lv_font_t::$line_height`, `$base_line`, `$cap_height`, `$x_height`, `$underline_position` and `$underline_thickness` are the public struct's fields (`lv_font.h`, `struct _lv_font_t`), read-only, read from the struct each time through the class's own read handler, as `lv_draw_buf_t::$data` is, so a size `lv_tiny_ttf_set_size()` changes is read as it is now. A handle holding NULL answers 0.

**Lists.** `lv_point_array_transform`, `lv_grad_init_stops`, the vector gradient stops and `lv_draw_vector_dsc_set_stroke_dash` copy a PHP list into a C array as long as LVGL reads (the count, cast as LVGL casts it; `LV_GRADIENT_MAX_STOPS` for `lv_grad_init_stops`), zero past the list, so a count past the list passes through. An element of the wrong class is a `TypeError`. `lv_point_array_transform` writes back as many points as the list has, and refuses a negative count (site `lvgl-point-count`): LVGL reads it as a `size_t` no copy holds.[^area]

**Floats.** `LV_USE_FLOAT 1`: `lv_value_precise_t` is `float`, so `lv_point_precise_t` and the arc's angles are PHP floats.

[^dsc]: Draw descriptor copies
[^area]: Area and point copies
