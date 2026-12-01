<?php

declare(strict_types=1);

it('answers a buffer\'s pixel addresses and stride', function (): void {
    $buf = lv_draw_buf_create(10, 4, LV_COLOR_FORMAT_ARGB8888, 0);
    $stride = lv_draw_buf_width_to_stride(10, LV_COLOR_FORMAT_ARGB8888);

    expect($stride)->toBe(40)
        ->and(lv_draw_buf_goto_xy($buf, 3, 2) - lv_draw_buf_goto_xy($buf, 0, 0))->toBe(2 * $stride + 3 * 4)
        ->and(lv_draw_buf_is_position_valid($buf, 9, 3))->toBeTrue()
        ->and(lv_draw_buf_is_position_valid($buf, 10, 3))->toBeFalse()
        ->and(lv_draw_buf_has_flag($buf, LV_IMAGE_FLAGS_ALLOCATED))->toBeTrue();
});

it('initializes a buffer over memory at an address, which the PHP object owns', function (): void {
    lv_display_create(16, 16);
    $memory = lv_draw_buf_create(8, 8, LV_COLOR_FORMAT_ARGB8888, 0);
    $address = lv_draw_buf_goto_xy($memory, 0, 0);

    expect(lv_draw_buf_init($view, 8, 8, LV_COLOR_FORMAT_ARGB8888, 32, $address, 8 * 32))->toBe(LV_RESULT_OK)
        ->and($view)->toBeInstanceOf(lv_draw_buf_t::class)
        ->and(lv_draw_buf_goto_xy($view, 0, 0))->toBe($address);

    [$canvas] = canvas(8, 8);
    lv_canvas_set_draw_buf($canvas, $view);
    lv_canvas_fill_bg($canvas, lv_color_hex(0x123456), LV_OPA_COVER);
    expect(pixel($memory, 4, 4))->toBe([0x12, 0x34, 0x56, 255]);

    lv_draw_buf_destroy($view);
    expect($view->pointer())->not->toBe(0);
});

it('releases a buffer LVGL allocated when it is destroyed', function (): void {
    $buf = lv_draw_buf_create(4, 4, LV_COLOR_FORMAT_RGB565, 0);

    lv_draw_buf_destroy($buf);

    expect($buf->pointer())->toBe(0)
        ->and(lv_draw_buf_goto_xy($buf, 0, 0))->toBe(0);
});

it('clears and copies areas between buffers', function (): void {
    lv_display_create(16, 16);
    [$canvas, $a] = canvas(8, 8, 0xFF0000);
    $b = lv_draw_buf_dup($a);
    lv_draw_buf_clear($b, area(0, 0, 3, 7));

    expect(pixel($b, 1, 1))->toBe([0, 0, 0, 0])
        ->and(pixel($b, 6, 1))->toBe([255, 0, 0, 255]);

    lv_draw_buf_copy($b, area(0, 0, 3, 7), $a, area(4, 0, 7, 7));
    expect(pixel($b, 1, 1))->toBe([255, 0, 0, 255]);
});

it('reads the buffer\'s data and data_size fields, a 1-bit buffer\'s palette first, and 0 once LVGL freed it', function (): void {
    $mono = lv_draw_buf_create(10, 4, LV_COLOR_FORMAT_I1, 0);
    $rgb = lv_draw_buf_create(10, 4, LV_COLOR_FORMAT_RGB565, 0);

    expect(lv_draw_buf_goto_xy($mono, 0, 0) - $mono->data)->toBe(8)
        ->and($mono->data_size)->toBe(8 + 2 * 4)
        ->and($rgb->data)->toBe(lv_draw_buf_goto_xy($rgb, 0, 0))
        ->and($rgb->data_size)->toBe(20 * 4);

    lv_draw_buf_destroy($rgb);
    expect([$rgb->data, $rgb->data_size])->toBe([0, 0]);
});
