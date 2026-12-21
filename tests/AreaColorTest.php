<?php

declare(strict_types=1);

it('sets, measures, moves and grows areas in place', function (): void {
    $a = area(10, 20, 29, 49);

    expect(lv_area_get_width($a))->toBe(20)
        ->and(lv_area_get_height($a))->toBe(30)
        ->and(lv_area_get_size($a))->toBe(600);

    lv_area_move($a, 5, -5);
    lv_area_increase($a, 1, 2);
    expect([$a->x1, $a->y1, $a->x2, $a->y2])->toBe([14, 13, 35, 46]);

    $b = new lv_area_t();
    lv_area_copy($b, $a);
    expect([$b->x1, $b->y2])->toBe([14, 46]);
});

it('aligns one area to another', function (): void {
    $base = area(0, 0, 99, 99);
    $box = area(0, 0, 9, 9);

    lv_area_align($base, $box, LV_ALIGN_CENTER, 0, 0);

    expect([$box->x1, $box->y1, $box->x2, $box->y2])->toBe([45, 45, 54, 54]);
});

it('transforms points in place, one or many', function (): void {
    $p = point(10, 0);
    lv_point_transform($p, 900, 256, 256, point(0, 0), false);
    expect([$p->x, $p->y])->toBe([0, 10]);

    $points = [point(10, 0), point(0, 10)];
    lv_point_array_transform($points, 2, 1800, 256, 256, point(0, 0), false);
    expect([$points[0]->x, $points[1]->y])->toBe([-10, -10])
        ->and(fn () => lv_point_array_transform($points, -1, 0, 256, 256, point(0, 0), false))->toThrow(ValueError::class, 'greater than or equal to 0');

    lv_point_array_transform($points, 3, 1800, 256, 256, point(0, 0), false);
    expect([$points[0]->x, $points[1]->y])->toBe([10, 10]);
});

it('swaps and converts points', function (): void {
    $a = point(1, 2);
    $b = point(3, 4);
    lv_point_swap($a, $b);

    expect([$a->x, $b->x])->toBe([3, 1])
        ->and(lv_point_to_precise(point(5, 6))->x)->toBe(5.0)
        ->and(lv_point_from_precise(precise(7.0, 8.0))->y)->toBe(8);
});

it('makes, mixes and converts colors as LVGL does', function (): void {
    $c = lv_color_hex(0x336699);

    expect([$c->red, $c->green, $c->blue])->toBe([0x33, 0x66, 0x99])
        ->and(lv_color_to_u32($c))->toBe((0xFF << 24) | 0x336699)
        ->and(lv_color_to_int($c))->toBe(0x336699)
        ->and(lv_color_eq($c, lv_color_make(0x33, 0x66, 0x99)))->toBeTrue()
        ->and(lv_color_to_u16(lv_color_hex(0xFF0000)))->toBe(0xF800)
        ->and(lv_color_format_get_bpp(LV_COLOR_FORMAT_I1))->toBe(1)
        ->and(lv_color_format_has_alpha(LV_COLOR_FORMAT_ARGB8888))->toBeTrue();

    $mix = lv_color_mix(lv_color_white(), lv_color_black(), 128);
    expect($mix->red)->toBeGreaterThan(120)->and($mix->red)->toBeLessThan(136);

    $hsv = lv_color_rgb_to_hsv(255, 0, 0);
    expect([$hsv->h, $hsv->s, $hsv->v])->toBe([0, 100, 100]);
});

it('premultiplies a 32-bit color in place', function (): void {
    $c = lv_color32_make(200, 100, 50, 128);

    lv_color_premultiply($c);

    expect([$c->red, $c->green, $c->blue, $c->alpha])->toBe([100, 50, 25, 128]);
});

it('answers the palette colors', function (): void {
    expect(lv_color_to_int(lv_palette_main(LV_PALETTE_RED)))->toBe(0xF44336);
});

it('reads zero for gradient stops past a list, as the C array would hold whatever is there', function (): void {
    lv_display_create(16, 16);
    [$canvas, $buffer] = canvas(16, 4, 0x00FF00);
    $g = new lv_grad_dsc_t();
    lv_grad_init_stops($g, [lv_color_white()], [LV_OPA_COVER], null, 2);
    lv_grad_horizontal_init($g);
    $dsc = new lv_draw_fill_dsc_t();
    lv_draw_fill_dsc_init($dsc);
    $dsc->grad = $g;
    drawOn($canvas, static fn (lv_layer_t $l) => lv_draw_fill($l, $dsc, area(0, 0, 15, 3)));

    // The second stop is black and transparent: the right end shows the green underneath.
    expect(pixel($buffer, 0, 1))->toBe([255, 255, 255, 255])
        ->and(pixel($buffer, 15, 1)[1])->toBeGreaterThan(200);
});
