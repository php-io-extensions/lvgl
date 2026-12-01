<?php

declare(strict_types=1);

// Site lvgl-layer-src (outcome 1): lv_draw_layer() marks its descriptor's src as a layer (lv_draw_image.c:93-94)
// without checking it. A src that is not a layer is written through as one.

beforeEach(fn () => requireProbeBuild());

it('refuses a descriptor with no layer as its src, which lv_draw_layer writes through at address 0 (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $buffer = lv_draw_buf_create(4, 4, LV_COLOR_FORMAT_ARGB8888, 0);
        $canvas = lv_canvas_create(lv_screen_active());
        lv_canvas_set_draw_buf($canvas, $buffer);
        $layer = null;
        lv_canvas_init_layer($canvas, $layer);

        $area = new lv_area_t();
        $area->x2 = 3;
        $area->y2 = 3;
        $dsc = new lv_draw_image_dsc_t();
        lv_draw_image_dsc_init($dsc);
        lv_draw_layer($layer, $dsc, $area);

        return 'drawn';
    PHP;

    $kept = lvChild($code);
    $off = lvChild($code, 'lvgl-layer-src');

    expect($kept['threw'])->toBe('ValueError: lv_draw_layer(): Argument #2 ($dsc) must have an lv_layer_t as its src')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
