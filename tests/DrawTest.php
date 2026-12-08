<?php

declare(strict_types=1);

beforeEach(function (): void {
    lv_display_create(64, 64);
});

it('fills the init call\'s defaults into a descriptor, and draws a filled rectangle with a border', function (): void {
    [$canvas, $buffer] = canvas(40, 40);
    $dsc = new lv_draw_rect_dsc_t();
    lv_draw_rect_dsc_init($dsc);

    expect($dsc->bg_opa)->toBe(LV_OPA_COVER)
        ->and($dsc->base)->toBeInstanceOf(lv_draw_dsc_base_t::class);

    $dsc->bg_color = lv_color_hex(0x00FF00);
    $dsc->border_color = lv_color_hex(0xFF0000);
    $dsc->border_width = 2;
    $dsc->border_opa = LV_OPA_COVER;
    drawOn($canvas, static fn (lv_layer_t $l) => lv_draw_rect($l, $dsc, area(10, 10, 29, 29)));

    expect(pixel($buffer, 20, 20))->toBe([0, 255, 0, 255])
        ->and(pixel($buffer, 10, 20))->toBe([255, 0, 0, 255])
        ->and(pixel($buffer, 5, 5))->toBe([0, 0, 0, 255]);
});

it('draws a box shadow outside the box', function (): void {
    [$canvas, $buffer] = canvas(40, 40);
    $dsc = new lv_draw_box_shadow_dsc_t();
    lv_draw_box_shadow_dsc_init($dsc);
    $dsc->color = lv_color_hex(0xFFFFFF);
    $dsc->width = 6;
    $dsc->opa = LV_OPA_COVER;
    drawOn($canvas, static fn (lv_layer_t $l) => lv_draw_box_shadow($l, $dsc, area(15, 15, 24, 24)));

    expect(pixel($buffer, 13, 20)[0])->toBeGreaterThan(0)
        ->and(pixel($buffer, 2, 2))->toBe([0, 0, 0, 255]);
});

it('draws a line, an arc and a triangle', function (): void {
    [$canvas, $buffer] = canvas(60, 60);
    $line = new lv_draw_line_dsc_t();
    lv_draw_line_dsc_init($line);
    $line->p1 = precise(0, 5);
    $line->p2 = precise(59, 5);
    $line->width = 3;
    $line->color = lv_color_hex(0xFF0000);

    $arc = new lv_draw_arc_dsc_t();
    lv_draw_arc_dsc_init($arc);
    $arc->center = point(30, 30);
    $arc->radius = 15;
    $arc->width = 4;
    $arc->start_angle = 0.0;
    $arc->end_angle = 360.0;
    $arc->color = lv_color_hex(0x00FF00);

    $tri = new lv_draw_triangle_dsc_t();
    lv_draw_triangle_dsc_init($tri);
    $tri->p = [precise(0, 59), precise(20, 59), precise(0, 39)];
    $tri->color = lv_color_hex(0x0000FF);
    $tri->opa = LV_OPA_COVER;

    drawOn($canvas, static function (lv_layer_t $l) use ($line, $arc, $tri): void {
        lv_draw_line($l, $line);
        lv_draw_arc($l, $arc);
        lv_draw_triangle($l, $tri);
    });

    expect(pixel($buffer, 30, 5))->toBe([255, 0, 0, 255])
        ->and(pixel($buffer, 44, 30)[1])->toBeGreaterThan(200)
        ->and(pixel($buffer, 30, 30))->toBe([0, 0, 0, 255])
        ->and(pixel($buffer, 3, 56))->toBe([0, 0, 255, 255]);
});

it('fills with a horizontal gradient from its stops', function (): void {
    [$canvas, $buffer] = canvas(64, 8);
    $grad = new lv_grad_dsc_t();
    lv_grad_init_stops($grad, [lv_color_hex(0xFF0000), lv_color_hex(0x0000FF)], null, null, 2);
    lv_grad_horizontal_init($grad);
    $dsc = new lv_draw_fill_dsc_t();
    lv_draw_fill_dsc_init($dsc);
    $dsc->grad = $grad;
    drawOn($canvas, static fn (lv_layer_t $l) => lv_draw_fill($l, $dsc, area(0, 0, 63, 7)));

    [$r0, , $b0] = pixel($buffer, 0, 4);
    [$r1, , $b1] = pixel($buffer, 63, 4);
    expect($r0)->toBeGreaterThan(240)->and($b0)->toBeLessThan(15)
        ->and($r1)->toBeLessThan(15)->and($b1)->toBeGreaterThan(240);
});

it('draws a draw buffer as an image', function (): void {
    [$canvas, $buffer] = canvas(32, 32);
    $src = lv_draw_buf_create(8, 8, LV_COLOR_FORMAT_ARGB8888, 0);
    [$srcCanvas] = canvas(8, 8, 0xFFFF00);
    lv_canvas_set_draw_buf($srcCanvas, $src);
    lv_canvas_fill_bg($srcCanvas, lv_color_hex(0xFFFF00), LV_OPA_COVER);
    $img = new lv_draw_image_dsc_t();
    lv_draw_image_dsc_init($img);
    expect($img->scale_x)->toBe(LV_SCALE_NONE)
        ->and($img->scale_y)->toBe(LV_SCALE_NONE)
        ->and(LV_SCALE_NONE)->toBe(256);
    $img->src = $src;
    drawOn($canvas, static fn (lv_layer_t $l) => lv_draw_image($l, $img, area(4, 4, 11, 11)));

    expect(pixel($buffer, 7, 7))->toBe([255, 255, 0, 255])
        ->and(pixel($buffer, 20, 20))->toBe([0, 0, 0, 255]);
});

it('refuses a triangle descriptor whose points are not three lv_point_precise_t', function (): void {
    [$canvas] = canvas(8, 8);
    $tri = new lv_draw_triangle_dsc_t();
    lv_draw_triangle_dsc_init($tri);
    $tri->p = [precise(0, 0)];

    drawOn($canvas, static fn (lv_layer_t $l) => expect(fn () => lv_draw_triangle($l, $tri))->toThrow(TypeError::class, 'three lv_point_precise_t'));
});

it('answers the area an arc covers', function (): void {
    $a = new lv_area_t();
    lv_draw_arc_get_area(50, 50, 10, 0.0, 360.0, 2, false, $a);

    expect([$a->x1, $a->y1, $a->x2, $a->y2])->toBe([40, 40, 60, 60]);
});

it('converts 1-bit pixels to ARGB8888 between addresses', function (): void {
    $i1 = lv_draw_buf_create(8, 1, LV_COLOR_FORMAT_A8, 0);
    [$i1Canvas] = canvas(8, 1);
    lv_canvas_set_draw_buf($i1Canvas, $i1);
    lv_canvas_fill_bg($i1Canvas, lv_color_hex(0xFFFFFF), 0xF0);
    $out = lv_draw_buf_create(8, 1, LV_COLOR_FORMAT_ARGB8888, 0);

    // 0xF0: the first four pixels are index 1, the last four index 0.
    lv_draw_i1_to_argb8888(lv_draw_buf_goto_xy($i1, 0, 0), lv_draw_buf_goto_xy($out, 0, 0), 8, 1, 1, 32, 0xFF000000, 0xFFFFFFFF);

    expect(pixel($out, 0, 0))->toBe([255, 255, 255, 255])
        ->and(pixel($out, 7, 0))->toBe([0, 0, 0, 255]);
});
