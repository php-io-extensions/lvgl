---
okf_version: "0.2"
---

# ext-lvgl

1:1 PHP bindings of LVGL 9.6.0, compiled into the extension: displays drawn straight into caller memory with flush callbacks and partial refresh, the software renderer's draw calls, vector graphics through LVGL's internal ThorVG, draw buffers, colors, areas, the canvas widget, and fonts opened from files by LVGL's FreeType and TinyTTF loaders, drawn as labels. Version 0.11.0. Linux and macOS.

# API

* [Bindings](api/bindings.md) — Functions, handles, structs and constants by stub.

# Architecture

* [Handles](architecture/handles.md) — Identity table, release on LVGL's own free, scoped and owning handles, and where NULL is refused.
* [Structs](architecture/structs.md) — Struct copies, draw descriptors started from LVGL's init, structs held whole, list copies.
* [Callbacks](architecture/callbacks.md) — The flush, tick and event trampolines.
* [Threads](architecture/threads.md) — One LVGL state for each PHP thread, and the lock around every bound call that can reach the bundled ThorVG.

# Runbooks

* [Build, install, test](runbooks/build.md) — Release and probe builds, the NULL sweep, and the runs that gate a commit.
* [Adding a binding](runbooks/adding-a-binding.md) — Stub, gen_stub, one C file per stub, sweep, tests, coverage.
