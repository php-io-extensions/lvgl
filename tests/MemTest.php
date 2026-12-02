<?php

declare(strict_types=1);

it('allocates zeroed memory with LVGL\'s allocator, which a draw buffer can be laid over', function (): void {
    lv_display_create(16, 16);
    $address = lv_malloc_zeroed(8 * 32);

    expect($address)->not->toBe(0);

    lv_draw_buf_init($view, 8, 8, LV_COLOR_FORMAT_ARGB8888, 32, $address, 8 * 32);
    expect(pixel($view, 3, 3))->toBe([0, 0, 0, 0]);

    [$canvas] = canvas(8, 8);
    lv_canvas_set_draw_buf($canvas, $view);
    lv_canvas_fill_bg($canvas, lv_color_hex(0x123456), LV_OPA_COVER);
    expect(pixel($view, 3, 3))->toBe([0x12, 0x34, 0x56, 255]);

    lv_obj_delete($canvas);
    lv_draw_buf_destroy($view);
    lv_free($address);
});

it('allocates distinct blocks and frees each', function (): void {
    $a = lv_malloc(64);
    $b = lv_malloc(64);

    expect($a)->not->toBe(0)
        ->and($b)->not->toBe(0)
        ->and(abs($a - $b))->toBeGreaterThanOrEqual(64);

    lv_free($a);
    lv_free($b);
});
