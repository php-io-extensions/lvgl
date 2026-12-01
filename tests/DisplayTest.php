<?php

declare(strict_types=1);

it('renders straight into the memory a display is handed, and flushes that address', function (): void {
    ['display' => $display, 'buffer' => $buffer, 'flushes' => $flushes] = panel(100, 80);
    onDraw(static function (lv_layer_t $layer): void {
        $dsc = new lv_draw_fill_dsc_t();
        lv_draw_fill_dsc_init($dsc);
        $dsc->color = lv_color_hex(0xFF0000);
        lv_draw_fill($layer, $dsc, area(10, 10, 29, 29));
    });

    lv_refr_now($display);

    expect($flushes)->toHaveCount(1);
    [$area, $px] = $flushes[0];
    expect([$area->x1, $area->y1, $area->x2, $area->y2])->toBe([0, 0, 99, 79])
        ->and($px)->toBe(lv_draw_buf_goto_xy($buffer, 0, 0))
        ->and(pixel($buffer, 15, 15))->toBe([255, 0, 0, 255])
        ->and(pixel($buffer, 50, 50))->toBe([255, 255, 255, 255]);
});

it('flushes only the area that was invalidated, and nothing when nothing changed', function (): void {
    ['display' => $display, 'flushes' => $flushes] = panel(100, 80);
    lv_refr_now($display);

    lv_obj_invalidate_area(lv_screen_active(), area(60, 40, 69, 49));
    lv_refr_now($display);
    lv_refr_now($display);

    expect($flushes)->toHaveCount(2);
    $area = $flushes[1][0];
    expect([$area->x1, $area->y1, $area->x2, $area->y2])->toBe([60, 40, 69, 49]);
});

it('renders in partial mode into a small buffer and flushes each piece with its area', function (): void {
    $display = lv_display_create(64, 64);
    lv_display_set_color_format($display, LV_COLOR_FORMAT_RGB565);
    $small = lv_draw_buf_create(64, 16, LV_COLOR_FORMAT_RGB565, 0);
    lv_display_set_buffers($display, lv_draw_buf_goto_xy($small, 0, 0), 0, 64 * 16 * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);
    $areas = [];
    lv_display_set_flush_cb($display, static function (lv_display_t $d, lv_area_t $a, int $px) use (&$areas, $small): void {
        $areas[] = [$a->y1, $a->y2, $px === lv_draw_buf_goto_xy($small, 0, 0), lv_display_flush_is_last($d)];
        lv_display_flush_ready($d);
    });

    lv_refr_now($display);

    expect($areas)->toBe([[0, 15, true, false], [16, 31, true, false], [32, 47, true, false], [48, 63, true, true]]);
});

it('renders RGB565 for a 16-bit panel', function (): void {
    ['display' => $display, 'buffer' => $buffer] = panel(32, 32, LV_COLOR_FORMAT_RGB565);
    onDraw(static function (lv_layer_t $layer): void {
        $dsc = new lv_draw_fill_dsc_t();
        lv_draw_fill_dsc_init($dsc);
        $dsc->color = lv_color_hex(0x0000FF);
        lv_draw_fill($layer, $dsc, area(0, 0, 15, 31));
    });

    lv_refr_now($display);

    expect(lv_color_format_get_bpp(LV_COLOR_FORMAT_RGB565))->toBe(16)
        ->and(pixel($buffer, 4, 4))->toBe([0, 0, 255, 255])
        ->and(pixel($buffer, 20, 4))->toBe([255, 255, 255, 255]);
});

it('paints a 16-bit panel\'s undrawn pixels in the bottom layer\'s background color', function (): void {
    ['display' => $display, 'buffer' => $buffer] = panel(32, 32, LV_COLOR_FORMAT_RGB565);
    lv_obj_set_style_bg_color(lv_display_get_layer_bottom($display), lv_color_hex(0x000000), 0);

    lv_refr_now($display);

    expect(pixel($buffer, 20, 4))->toBe([0, 0, 0, 255]);
});

it('reports what is invalidated through the display event', function (): void {
    ['display' => $display] = panel(50, 50);
    lv_refr_now($display);
    $seen = [];
    lv_display_add_event_cb($display, static function (lv_event_t $e) use (&$seen): void {
        $a = lv_event_get_invalidated_area($e);
        $seen[] = [lv_event_get_code($e), $a->x1, $a->y1, $a->x2, $a->y2, lv_event_get_user_data($e)];
    }, LV_EVENT_INVALIDATE_AREA, 'tag');

    lv_obj_invalidate_area(lv_screen_active(), area(5, 6, 7, 8));

    expect($seen)->toBe([[LV_EVENT_INVALIDATE_AREA, 5, 6, 7, 8, 'tag']]);
});

it('passes a throw from the flush callable to PHP after LVGL returns', function (): void {
    $display = lv_display_create(16, 16);
    $buffer = lv_draw_buf_create(16, 16, LV_COLOR_FORMAT_XRGB8888, 0);
    lv_display_set_buffers($display, lv_draw_buf_goto_xy($buffer, 0, 0), 0, 16 * 16 * 4, LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb($display, static function (): void {
        throw new RuntimeException('panel unplugged');
    });

    expect(fn () => lv_refr_now($display))->toThrow(RuntimeException::class, 'panel unplugged');

    lv_display_set_flush_cb($display, static function (lv_display_t $d): void {
        lv_display_flush_ready($d);
    });
    lv_obj_invalidate(lv_screen_active());
    lv_refr_now($display);
    expect(lv_display_get_horizontal_resolution($display))->toBe(16);
});

it('sets and reads back the display settings', function (): void {
    $display = lv_display_create(40, 30);
    lv_display_set_dpi($display, 200);
    lv_display_set_rotation($display, LV_DISPLAY_ROTATION_90);
    lv_display_set_antialiasing($display, false);

    expect(lv_display_get_horizontal_resolution($display))->toBe(30)
        ->and(lv_display_get_original_horizontal_resolution($display))->toBe(40)
        ->and(lv_display_get_dpi($display))->toBe(200)
        ->and(lv_display_get_rotation($display))->toBe(LV_DISPLAY_ROTATION_90)
        ->and(lv_display_get_antialiasing($display))->toBeFalse()
        ->and(lv_display_get_default())->toBe($display)
        ->and(lv_display_get_screen_active($display))->toBe(lv_screen_active());
});

it('releases the display handle and its screens when the display is deleted', function (): void {
    $display = lv_display_create(10, 10);
    $screen = lv_display_get_screen_active($display);

    lv_display_delete($display);

    expect($display->pointer())->toBe(0)
        ->and($screen->pointer())->toBe(0);

    // LVGL reads a NULL display as the default display.
    $other = lv_display_create(10, 10);
    lv_display_set_dpi($other, 222);
    expect(lv_display_get_dpi($display))->toBe(222);
});
