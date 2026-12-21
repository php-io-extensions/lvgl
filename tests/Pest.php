<?php

declare(strict_types=1);

if (! extension_loaded('lvgl')) {
    throw new RuntimeException('The lvgl extension is not loaded; run ./install-macos.sh or ./install-debian-trixie.sh');
}

/* LVGL is process state: every test starts from a fresh lv_init() and ends with lv_deinit(). */
pest()->beforeEach(function (): void {
    lv_init();
    lv_tick_set_cb(static fn (): int => 0);
})->afterEach(function (): void {
    lv_deinit();
})->in(__DIR__);

/**
 * An A8 canvas stores one byte per pixel. Use aligned rows so large inputs such as a font
 * fit the draw buffer's 16-bit dimensions without padding between rows.
 *
 * @return array{lv_draw_buf_t, int} Keep the buffer alive while LVGL reads its address.
 */
function lvBytes(string $bytes): array
{
    $width = 1024;
    $length = strlen($bytes);
    $buffer = lv_draw_buf_create($width, intdiv($length + $width - 1, $width), LV_COLOR_FORMAT_A8, $width);
    $canvas = lv_canvas_create(lv_screen_active());
    lv_canvas_set_draw_buf($canvas, $buffer);
    $color = lv_color_black();
    for ($i = 0; $i < $length; $i++) {
        lv_canvas_set_px($canvas, $i % $width, intdiv($i, $width), $color, ord($bytes[$i]));
    }
    lv_obj_delete($canvas);

    return [$buffer, lv_draw_buf_goto_xy($buffer, 0, 0)];
}

function area(int $x1, int $y1, int $x2, int $y2): lv_area_t
{
    $a = new lv_area_t();
    lv_area_set($a, $x1, $y1, $x2, $y2);

    return $a;
}

function point(int $x, int $y): lv_point_t
{
    $p = new lv_point_t();
    lv_point_set($p, $x, $y);

    return $p;
}

function precise(float $x, float $y): lv_point_precise_t
{
    $p = new lv_point_precise_t();
    lv_point_precise_set($p, $x, $y);

    return $p;
}

function fpoint(float $x, float $y): lv_fpoint_t
{
    $p = new lv_fpoint_t();
    $p->x = $x;
    $p->y = $y;

    return $p;
}

/**
 * A display of $w x $h rendering in $mode into a draw buffer of $cf it does not own, and a flush callable
 * that records each area and pixel address and marks the flush ready.
 *
 * @return array{display: lv_display_t, buffer: lv_draw_buf_t, flushes: ArrayObject<int, array{lv_area_t, int}>}
 */
function panel(int $w, int $h, int $cf = LV_COLOR_FORMAT_XRGB8888, int $mode = LV_DISPLAY_RENDER_MODE_DIRECT): array
{
    $display = lv_display_create($w, $h);
    lv_display_set_color_format($display, $cf);
    $buffer = lv_draw_buf_create($w, $h, $cf, 0);
    lv_display_set_buffers($display, lv_draw_buf_goto_xy($buffer, 0, 0), 0, lv_draw_buf_width_to_stride($w, $cf) * $h, $mode);
    $flushes = new ArrayObject();
    lv_display_set_flush_cb($display, static function (lv_display_t $d, lv_area_t $area, int $px) use ($flushes): void {
        $flushes[] = [$area, $px];
        lv_display_flush_ready($d);
    });

    return ['display' => $display, 'buffer' => $buffer, 'flushes' => $flushes];
}

/**
 * Pixel ($x, $y) of a draw buffer, read by LVGL through a canvas over it on a screen that is never loaded.
 */
function pixel(lv_draw_buf_t $buffer, int $x, int $y): array
{
    $screen = lv_obj_create(null);
    $canvas = lv_canvas_create($screen);
    lv_canvas_set_draw_buf($canvas, $buffer);
    $p = lv_canvas_get_px($canvas, $x, $y);
    lv_obj_delete($screen);

    return [$p->red, $p->green, $p->blue, $p->alpha];
}

/** Draws on the active screen of the default display: $draw gets the layer of each LV_EVENT_DRAW_MAIN. */
function onDraw(callable $draw): lv_event_dsc_t
{
    return lv_obj_add_event_cb(lv_screen_active(), static function (lv_event_t $e) use ($draw): void {
        $draw(lv_event_get_layer($e));
    }, LV_EVENT_DRAW_MAIN, null);
}

/** A canvas of $w x $h ARGB8888 on the active screen, filled with $bg, and its buffer. */
function canvas(int $w, int $h, int $bg = 0x000000): array
{
    $buffer = lv_draw_buf_create($w, $h, LV_COLOR_FORMAT_ARGB8888, 0);
    $canvas = lv_canvas_create(lv_screen_active());
    lv_canvas_set_draw_buf($canvas, $buffer);
    lv_canvas_fill_bg($canvas, lv_color_hex($bg), LV_OPA_COVER);

    return [$canvas, $buffer];
}

/** Draws $draw on a layer over the canvas and finishes it. */
function drawOn(lv_obj_t $canvas, callable $draw): void
{
    lv_canvas_init_layer($canvas, $layer);
    $draw($layer);
    lv_canvas_finish_layer($canvas, $layer);
}

/** Signal numbers a child process dies by (SIGBUS is 10 on macOS, 7 on Linux). */
const PROBE_SIGBUS = PHP_OS_FAMILY === 'Darwin' ? 10 : 7;
const PROBE_SIGSEGV = 11;

/**
 * Skips a tests/Probes test unless the loaded ext-lvgl is a probe build (--enable-lvgl-probes), the only
 * build where env PHPLV_PROBE_OFF turns a kept refusal off.
 */
function requireProbeBuild(): void
{
    if (! defined('PHPLV_PROBES')) {
        test()->markTestSkipped('ext-lvgl is not a probe build (configure --enable-lvgl-probes): PHPLV_PROBES is undefined');
    }
}

/**
 * Skips a probe whose crash is a short read past PHP memory: only libgmalloc's guard pages (macOS) make it
 * fault every time; elsewhere it lands in mapped heap or not as the allocator lays it out.
 */
function requireGuardPages(): void
{
    if (PHP_OS_FAMILY !== 'Darwin') {
        test()->markTestSkipped('the probe faults its over-read at a libgmalloc guard page, which only macOS has');
    }
}

/**
 * Runs $code in a child of this PHP, with the same ini configuration, after lv_init() and a 32 x 32 display.
 * The code is a function body: what it returns comes back as 'result' (JSON), a throw as 'threw'
 * ("Class: message"). $siteOff names the kept site env PHPLV_PROBE_OFF turns off (a probe build only); null
 * keeps every site. The child runs under libgmalloc with Zend's allocator off on macOS, so a read past a
 * C copy faults.
 *
 * @return array{signal: ?int, exit: ?int, result: mixed, threw: ?string, survived: bool, stdout: string, stderr: string}
 */
function lvChild(string $code, ?string $siteOff = null): array
{
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    lv_init();
    \$display = lv_display_create(32, 32);
    try {
        \$result = (static function () use (\$display) {
    {$code}
        })();
        echo "\\nRESULT ", json_encode(\$result, JSON_PRESERVE_ZERO_FRACTION | JSON_PARTIAL_OUTPUT_ON_ERROR), "\\n";
    } catch (Throwable \$t) {
        echo "\\nREFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $base = tempnam(sys_get_temp_dir(), 'lv-child');
    $file = $base.'.php';
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPLV_PROBE_OFF'], $env['DYLD_INSERT_LIBRARIES'], $env['USE_ZEND_ALLOC']);
    $env['XDEBUG_MODE'] = 'off';
    if (!is_null($siteOff)) {
        $env['PHPLV_PROBE_OFF'] = $siteOff;
    }
    if (PHP_OS_FAMILY === 'Darwin') {
        $env['DYLD_INSERT_LIBRARIES'] = '/usr/lib/libgmalloc.dylib';
        $env['USE_ZEND_ALLOC'] = '0';
    }

    // No -n: the child reads the same ini files and PHP_INI_SCAN_DIR as this PHP, so it loads the same modules.
    $process = proc_open([PHP_BINARY, '-d', 'memory_limit=128M', $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    $status = proc_get_status($process);

    while ($status['running']) {
        usleep(10_000);
        $status = proc_get_status($process);
    }
    proc_close($process);
    @unlink($base);
    @unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'exit' => $status['signaled'] ? null : $status['exitcode'],
        'result' => preg_match('/^RESULT (.*)$/m', $stdout, $m) === 1 ? json_decode($m[1], true) : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stdout' => $stdout,
        'stderr' => $stderr,
    ];
}
