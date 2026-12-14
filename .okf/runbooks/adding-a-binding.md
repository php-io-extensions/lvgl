---
type: Runbook
title: Adding a binding
description: Declare it in the stub for its group, regenerate arginfo, implement it beside that group, sweep it for NULL, test it, and refresh SUPPORT.md.
resource: stubs/
tags: [lvgl, contributing]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-13T13:00:00-05:00 }
sources:
  - id: build
    resource: runbooks/build.md
    title: Build runbook
---

# Overview

1. Check the function exists in LVGL 9.6.0 (`lib/lvgl/include/lvgl`) and that `src/lvgl-config/lv_conf.h` builds the module it belongs to. Add it, its class or its `@cvalue` constant to the stub of its group: `stubs/lv_core.stub.php`, `lv_display`, `lv_area`, `lv_color`, `lv_draw`, `lv_draw_buf`, `lv_canvas`, `lv_vector`, `lv_font`, or `lvgl.stub.php` for constants. A new group is a new stub and a new `src/<group>.c`, added to `config.m4` and registered from `PHP_MINIT_FUNCTION` in `src/lvgl.c`.
2. `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`. Commit the stub and the arginfo.
3. Implement it in the C file that includes that arginfo, one written-out `ZEND_FUNCTION` per stub function. A new handle class gets `phplv_handle_setup` and `PHPLV_HANDLE_METHODS`, and its `glue` entry in `bindings.json`; a new struct gets `phplv_struct_setup` and copy functions; a new draw descriptor gets copy functions in `src/draw_dsc.c`.
4. A handle argument: build the probe build, run `php84 tools/sweep.php --one <name>`, and read it with `phplv_live_ptr` if it crashes, `phplv_handle_ptr` if LVGL passes NULL.
5. Write the test first, watch it fail, build per [build](/runbooks/build.md), watch it pass on both builds.
6. `php84 scripts/support.php` refreshes SUPPORT.md and the README badge.

[^build]: Build runbook
