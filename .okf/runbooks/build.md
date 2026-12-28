---
type: Runbook
title: Build, install, test
description: Release and probe builds on macOS and Linux, the NULL sweep, and the runs that gate a commit.
resource: install-macos.sh
tags: [lvgl, build]
status: draft
generated: { by: claude/opus-5.5, at: 2026-12-20T20:55:00-05:00 }
sources:
  - id: mac
    resource: install-macos.sh
    title: macOS installer
---

# Overview

LVGL 9.6.0 and its internal ThorVG are vendored under `lib/lvgl` and compiled into the module. LVGL's PNG and JPEG decoders link the system's libpng (1.6 or newer) and libjpeg, and its FreeType font loader the system's FreeType, which `config.m4` finds with pkg-config and both installers check for: `brew install libpng jpeg-turbo freetype` on macOS, `apt install pkg-config libpng-dev libjpeg-dev libfreetype-dev` on Linux. ext-freetype links the same system FreeType, so a process loading both holds one FreeType (checked on macOS and Linux arm64: a glyph rendered through each, in both orders). `config.m4` builds the binding's C with warnings, LVGL's C and ThorVG's C++ with `-w`, and exports `get_module` only (`-exported_symbol` on macOS, `src/lvgl.map` on Linux), so another ThorVG in the process (ext-thorvg's) never takes this one's calls. The ini is `30-lvgl.ini`.

macOS: `bash install-macos.sh` builds in a temp copy for Homebrew `php@8.4` and `php@8.4-zts`, installs, ad-hoc signs and enables the ini. Check its exit code and the two `Installed` lines.[^mac]

Linux (Debian trixie, Ubuntu 24.04, Raspberry Pi OS): `bash install-debian-trixie.sh` in the checkout. It needs sudo to install the `.so` and the ini files.

Linux arm64 (a Raspberry Pi panel host on 64-bit Raspberry Pi OS or Debian trixie), from a fresh host:

1. `sudo apt install build-essential php8.4-cli php8.4-dev git pkg-config libpng-dev libjpeg-dev libfreetype-dev`. On Raspberry Pi OS Bookworm, PHP 8.4 comes from the sury.org repository; trixie ships it.
2. Copy the checkout to the host at the commit you were handed (`git clone` from a copy, or `rsync -a --exclude vendor --exclude .git`).
3. `bash install-debian-trixie.sh` in the checkout. The build compiles LVGL and its ThorVG C++ from `lib/lvgl` and links the system libpng, libjpeg and FreeType from step 1. Check the exit code and the `Installed` line.
4. `php --ri lvgl` prints the module, and `php -r 'lv_init(); var_dump(lv_is_initialized());'` prints `bool(true)`.
5. For the suite on the host: `composer install`, then `XDEBUG_MODE=off php -d memory_limit=128M vendor/bin/pest`.

Probe build: `LVGL_CONFIGURE=--enable-lvgl-probes bash install-macos.sh /opt/homebrew/opt/php@8.4/bin/php`. Run `tests/Probes` (macOS runs the children under libgmalloc) and, after adding a function that takes a handle, `php84 tools/sweep.php --one <name>`; then reinstall the release build. Never ship a probe build.

Pushing a `v*` tag dispatches builds to `php-io-extensions/apt` and `php-io-extensions/homebrew-tap`. The package builders read `extra.venusian.system` in `composer.json` for build dependencies and derive runtime dependencies from the linked module.

The Pest 5 suite uses DejaVu Sans on Linux (`fonts-dejavu-core`, test only) and Arial on macOS. The in-memory font and path tests use an A8 draw buffer for native bytes. Packed ARGB values use shifts so the high byte stays in an integer on armhf.

Tests: `composer install`, then `XDEBUG_MODE=off php84 -d memory_limit=128M vendor/bin/pest` and the same with `zhp`. Gate a commit on the exit code. `php84 scripts/support.php --check` confirms SUPPORT.md and the README badge are current.

CI (`.github/workflows/ci.yml`) runs one job per system: `.github/scripts/cells.sh` on Sequoia, Tahoe and Golden Gate, `linux-cells.sh` in a container of each of Trixie, Noble and Resolute on x86, Arm64 and 32-bit ARM. Each job also checks the support list and runs `tests/Probes` on a probe build of its first PHP. A pushed tag starts no suite.

[^mac]: macOS installer
