---
type: Module
title: Handles
description: One PHP object per native pointer and class, released when LVGL frees the native object, scoped to a callback, or owning a struct an init call filled; NULL refused only where LVGL dereferences it.
resource: src/runtime.c
tags: [lvgl, zend, lifetime]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-13T13:00:00-05:00 }
sources:
  - id: runtime
    resource: src/runtime.h
    title: phplv_handle and the identity table
  - id: core
    resource: src/core.c
    title: The deletion watch and teardown
---

# Overview

A handle is `phplv_handle { void *ptr; void *own; zend_object std; }`. `ptr` is the native object, or NULL once LVGL freed it or when made by `fromPointer(0)`. `own` is set on a handle an init call made (`lv_layer_init`, `lv_canvas_init_layer`, `lv_draw_buf_init`): the struct it points at, freed with the PHP object. `free_obj` drops the identity entry and frees `own`; it never frees an LVGL object.[^runtime]

`phplv_box` returns the PHP object already stored for that address and class, or a new one. The identity table is module global `boxes`, keyed by (address, class), one per ZTS thread.[^runtime]

**Release.** A handle is released (pointer cleared, entry dropped) when LVGL frees what it holds:

- `lv_display_delete`, `lv_draw_buf_destroy` of a buffer LVGL allocated (one `lv_draw_buf_init` made is left as LVGL leaves it), `lv_draw_layer_delete`, `lv_vector_path_delete`, `lv_draw_vector_dsc_delete`, `lv_freetype_font_delete`, `lv_tiny_ttf_destroy`, `lv_obj_remove_event_dsc` and `lv_display_remove_event`. A font LVGL holds itself (`lv_font_get_default()`, a label descriptor's font after its init call) is never released.
- An object's `LV_EVENT_DELETE`. The first time an object is boxed, `phplv_box_obj` adds the extension's watch (`phplv_obj_deleted`) to it, and every `lv_obj_add_event_cb` moves the watch back to the end, so it runs after every callback PHP added. It frees the PHP values of the object's event descriptors and releases the object's and the descriptors' handles. Deleting a parent, cleaning it, or deleting a display deletes children, which each run their watch.[^core]
- The end of the callback that handed it: `phplv_box_scoped` keeps the `lv_event_t` and an event's `lv_layer_t`, and `phplv_scope_end` releases them when the trampoline returns.
- `lv_deinit` and request shutdown (`phplv_teardown`): displays are deleted one by one, their callables freed after LVGL's last event, then LVGL is deinitialized without calling PHP, and every handle left but those owning a struct holds NULL.[^core]

**NULL.** LVGL checks NULL arguments itself in most functions (`LV_USE_CHECK_ARG`) and reads a NULL display as the default display. `phplv_live_ptr` refuses a handle holding NULL with a `ValueError` (site `lvgl-null-handle`); it is used only in the functions `tools/sweep.php` shows LVGL dereferencing NULL in. The others read the handle with `phplv_handle_ptr` and pass NULL through. Assigning `lv_layer_t::$_clip_area` on a handle holding NULL is refused under the same site, with an `Error`: the write goes through NULL.[^runtime]

[^runtime]: phplv_handle and the identity table
[^core]: The deletion watch and teardown
