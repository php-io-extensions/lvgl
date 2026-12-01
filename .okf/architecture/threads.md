---
type: Module
title: Threads
description: One LVGL state for each PHP thread through lv_global_default(), and the process-wide lock around every bound call that can reach the bundled ThorVG.
resource: src/global.c
tags: [lvgl, threads, thorvg]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-01T02:32:00-05:00 }
sources:
  - id: global
    resource: src/global.c
    title: lv_global_default() and the ThorVG lock
  - id: lvglglobal
    resource: lib/lvgl/src/core/lv_global.h
    title: LV_ENABLE_GLOBAL_CUSTOM and LV_GLOBAL_DEFAULT()
  - id: sw
    resource: lib/lvgl/src/draw/sw/lv_draw_sw.c
    title: tvg_engine_init and tvg_engine_term, and the vector task
  - id: thorvg
    resource: lib/lvgl/src/libs/thorvg
    title: ThorVG's process-wide statics
---

# Overview

**One LVGL for each thread.** `LV_ENABLE_GLOBAL_CUSTOM` is set in `src/lvgl-config/lv_conf.h`, so LVGL reads all of its state through `LV_GLOBAL_DEFAULT()`, which calls `lv_global_default()`.[^lvglglobal] `src/global.c` answers the calling thread's own `lv_global_t`, allocated with the thread's module globals in GINIT and freed in GSHUTDOWN. Under ZTS each PHP thread therefore has its own displays, timers, draw units and memory; an NTS build has the one.[^global]

**One ThorVG for the process.** The ThorVG that LVGL bundles keeps its state in statics that `lv_global_t` does not hold, and LVGL has no option for them:[^thorvg]

| State | Where | What it does |
|---|---|---|
| `_initCnt` | `tvgInitializer.cpp:51` | a plain int each `lv_init` raises and each `lv_deinit` lowers; the last one terminates the task scheduler and loaders for the process |
| `initEngineCnt`, `rendererCnt`, `globalMpool`, `threadsCnt` | `tvgSwRenderer.cpp:38-41` | every software canvas draws from `globalMpool` unless set to `MempoolPolicy::Individual`; LVGL never sets it (`lv_draw_sw_vector.c:508`) |
| `inst` | `tvgTaskScheduler.cpp:42` | the one task scheduler |
| the loader list | `LoaderMgr` | started and stopped with `_initCnt` |

Two threads drawing vector paths at once wrote the same outline slot of `globalMpool` and crashed the process (4 of 6 runs, exit 134 or 139; the rest left circles undrawn).

**The lock.** Under ZTS one recursive mutex for the process (`phplv_thorvg_lock`, made in MINIT and destroyed in MSHUTDOWN) is held across each bound call below, and no other. It is recursive because a PHP draw-event callback runs inside `lv_refr_now` and draws again on the same thread. An NTS build has no lock: `PHPLV_THORVG_LOCK()` is empty.[^global]

| Bound call | How it reaches ThorVG |
|---|---|
| `lv_init` | `lv_draw_sw_init` → `tvg_engine_init` (`lv_draw_sw.c:120-123`) |
| `lv_deinit` (and the teardown at request end) | `lv_draw_sw_deinit` → `tvg_engine_term` (`lv_draw_sw.c:133`) |
| `lv_refr_now` | `refr_area` → `lv_draw_dispatch` (`lv_refr.c:983`), `draw_buf_flush` → `lv_draw_dispatch` (`lv_refr.c:1408`) → the software unit → `lv_draw_sw_vector` (`lv_draw_sw.c:454`) |
| `lv_timer_handler`, `lv_timer_handler_run_in_period` | the display's refresh timer → the same refresh path as `lv_refr_now` |
| `lv_draw_dispatch` | `lv_draw_dispatch_layer` → the software unit → `lv_draw_sw_vector` |
| `lv_canvas_finish_layer` | `lv_draw_dispatch_layer` (`lv_canvas.c:422`) |
| `lv_draw_fill`, `lv_draw_border`, `lv_draw_box_shadow`, `lv_draw_rect`, `lv_draw_line`, `lv_draw_arc`, `lv_draw_triangle`, `lv_draw_image`, `lv_draw_mask_rect`, `lv_draw_layer`, `lv_draw_vector` | each adds a task through `lv_draw_finalize_task_creation`, which dispatches pending tasks (`lv_draw.c:179`), a vector task among them |

Fills, lines and images still draw on two threads at once outside these calls' dispatch; vector paths take turns. With the lock, two threads drawing a vector circle 200 times each were correct on 10 of 10 runs, and two threads each starting and stopping LVGL 100 times were correct on 10 of 10. On one thread a 64×64 refresh with a vector circle takes 9.56 µs without the lock and 9.57 µs with it (ZTS, pcov off, median of 5 rounds of 3000).

**Rule for callers.** PHP callbacks LVGL runs inside these calls (flush, draw events) run with the lock held. Such a callback must not wait for another thread that itself calls LVGL: that thread waits for the lock, and the callback never returns.

[^global]: lv_global_default() and the ThorVG lock
[^lvglglobal]: LV_ENABLE_GLOBAL_CUSTOM and LV_GLOBAL_DEFAULT()
[^sw]: tvg_engine_init and tvg_engine_term, and the vector task
[^thorvg]: ThorVG's process-wide statics
