---
type: Module
title: Structs
description: Struct classes copied in and out, draw descriptors started from LVGL's own init, the two structs held whole, and list copies sized from what LVGL reads.
resource: src/draw_dsc.c
tags: [lvgl, structs]
status: draft
generated: { by: claude/opus-5.5, at: 2026-11-30T23:59:00-05:00 }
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

**Draw descriptors.** `lv_draw_*_dsc_init` fills every property of the PHP object from a C struct LVGL's init filled. A draw call starts its own C struct from the same init call, then copies the properties over it, so the fields PHP does not see keep LVGL's values: the base's `obj`, `layer`, `dsc_size` and `user_data`, the line's `points` and `point_cnt`, the image's `header`, `colorkey`, `sup` and `bitmap_mask_src`, the rectangle's `bg_image_symbol_font` and `bg_image_colorkey`. `src/draw_dsc.c` holds one copy-in and one copy-out function per descriptor. An image source property is an `lv_draw_buf_t` (its pointer) or `null`; the init calls set `null`. A triangle's `p` must be a list of exactly three `lv_point_precise_t`, else `TypeError`.[^dsc]

**Held whole.** `lv_grad_dsc_t` and `lv_matrix_t` keep their C struct inside the PHP object (zeroed by `new`). The `lv_grad_*` and `lv_matrix_*` calls work on it in place; a descriptor property or a vector transform call copies it. `lv_matrix_t::$m` is the struct's field, `m[3][3]`, read as nine floats in the struct's order from the struct itself; an assigned list is copied as lists are (the first nine values as floats, zero past the list), and the declared property is brought up to date from the struct whenever PHP lists the object's properties. An element is assigned by assigning the whole list.

**Handle fields.** `lv_draw_buf_t::$data` and `$data_size` are the public struct's fields (`lv_draw_buf.h`, `struct _lv_draw_buf_t`), read-only, read from the struct each time through the class's own read handler and never cached: a 1-bit buffer's `$data` is its palette, 8 bytes before the first pixel. A handle holding NULL answers 0 for both, as `pointer()` does.

**Lists.** `lv_point_array_transform`, `lv_grad_init_stops`, the vector gradient stops and `lv_draw_vector_dsc_set_stroke_dash` copy a PHP list into a C array as long as LVGL reads (the count, cast as LVGL casts it; `LV_GRADIENT_MAX_STOPS` for `lv_grad_init_stops`), zero past the list, so a count past the list passes through. An element of the wrong class is a `TypeError`. `lv_point_array_transform` writes back as many points as the list has, and refuses a negative count (site `lvgl-point-count`): LVGL reads it as a `size_t` no copy holds.[^area]

**Floats.** `LV_USE_FLOAT 1`: `lv_value_precise_t` is `float`, so `lv_point_precise_t` and the arc's angles are PHP floats.

[^dsc]: Draw descriptor copies
[^area]: Area and point copies
