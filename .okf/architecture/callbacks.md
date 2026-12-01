---
type: Module
title: Callbacks
description: The flush, tick and event trampolines that call PHP on the calling thread, inside the LVGL call, and how a throw or a teardown reaches them.
resource: src/display.c
tags: [lvgl, callbacks]
status: draft
generated: { by: claude/opus-5.5, at: 2026-11-30T23:59:00-05:00 }
sources:
  - id: display
    resource: src/display.c
    title: The flush trampoline
  - id: core
    resource: src/core.c
    title: The event and tick trampolines
---

# Overview

`LV_OS_NONE`: LVGL has no threads of its own. Every callback runs on the PHP thread, inside the LVGL call that triggered it (`lv_refr_now`, `lv_timer_handler`, `lv_obj_invalidate_area`, a delete). `phplv_call` calls a PHP callable unless an exception is pending or LVGL is being torn down (module global `quiet`).

**Flush.** `lv_display_set_flush_cb` stores the callable in module global `flush_cbs`, keyed by display, and hands LVGL `phplv_flush_trampoline`. The trampoline calls it with the display's handle, a new `lv_area_t` and the pixel address. LVGL waits for `lv_display_flush_ready()` before it renders again; when the callable throws or cannot be called, the trampoline marks the flush ready itself, so the LVGL call returns and the exception reaches PHP. A callable that returns without calling `lv_display_flush_ready()` leaves LVGL waiting, as in C.[^display]

**Events.** `lv_obj_add_event_cb` and `lv_display_add_event_cb` hand LVGL `phplv_event_trampoline` with user data `{ zval cb; zval user_data; }`. The trampoline boxes the event as a scoped handle, calls the callable, and releases the event and any layer it answered when it returns. `lv_event_get_user_data` and `lv_event_dsc_get_user_data` answer the PHP value. The PHP values are freed when the descriptor is removed, after the object's delete watch, or after a display is deleted.[^core]

**Tick.** `lv_tick_set_cb` hands LVGL `phplv_tick_trampoline`; while PHP cannot be called it answers the last tick the callable returned.[^core]

[^display]: The flush trampoline
[^core]: The event and tick trampolines
