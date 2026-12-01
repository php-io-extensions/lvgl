---
type: Runbook
title: Build, install, test
description: Release and probe builds on macOS and Linux, the NULL sweep, and the runs that gate a commit.
resource: install-macos.sh
tags: [lvgl, build]
status: draft
generated: { by: claude/opus-5.5, at: 2026-11-30T23:59:00-05:00 }
sources:
  - id: mac
    resource: install-macos.sh
    title: macOS installer
---

# Overview

LVGL 9.6.0 and its internal ThorVG are vendored under `lib/lvgl` and compiled into the module: no system library is needed. `config.m4` builds the binding's C with warnings, LVGL's C and ThorVG's C++ with `-w`, and exports `get_module` only (`-exported_symbol` on macOS, `src/lvgl.map` on Linux), so another ThorVG in the process (ext-thorvg's) never takes this one's calls. The ini is `30-lvgl.ini`.

macOS: `bash install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts`, installs, ad-hoc signs and enables the ini. Check its exit code and the two `Installed` lines.[^mac]

Linux (Debian trixie, Ubuntu 24.04, Raspberry Pi OS): `bash install-debian-trixie.sh` in the checkout. It needs sudo to install the `.so` and the ini files.

Probe build: `LVGL_CONFIGURE=--enable-lvgl-probes bash install-macos.sh /opt/homebrew/opt/php@8.4/bin/php`. Run `tests/Probes` (macOS runs the children under libgmalloc) and, after adding a function that takes a handle, `php84 tools/sweep.php --one <name>`; then reinstall the release build. Never ship a probe build.

Tests: `composer install`, then `XDEBUG_MODE=off php84 -d memory_limit=128M vendor/bin/pest` and the same with `zhp`. Gate a commit on the exit code. `php84 scripts/support.php --check` confirms SUPPORT.md and the README badge are current.

[^mac]: macOS installer
