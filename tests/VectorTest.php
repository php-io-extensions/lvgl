<?php

declare(strict_types=1);

beforeEach(function (): void {
    lv_display_create(64, 64);
});

it('fills a circle path through LVGL\'s ThorVG, and frees the path and descriptor after drawing', function (): void {
    [$canvas, $buffer] = canvas(64, 64);
    drawOn($canvas, static function (lv_layer_t $layer): void {
        $dsc = lv_draw_vector_dsc_create($layer);
        $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_HIGH);
        lv_vector_path_append_circle($path, fpoint(32, 32), 20, 20);
        lv_draw_vector_dsc_set_fill_color($dsc, lv_color_hex(0xFF8000));
        lv_draw_vector_dsc_add_path($dsc, $path);
        lv_draw_vector($dsc);
        lv_vector_path_delete($path);
        lv_draw_vector_dsc_delete($dsc);
        expect($path->pointer())->toBe(0)->and($dsc->pointer())->toBe(0);
    });

    [$r, $g, $b] = pixel($buffer, 32, 32);
    expect($r)->toBeGreaterThan(250)->and($g)->toBeGreaterThan(120)->and($g)->toBeLessThan(135)->and($b)->toBe(0)
        ->and(pixel($buffer, 4, 4))->toBe([0, 0, 0, 255]);
});

it('strokes a dashed line path with a width and a transform', function (): void {
    [$canvas, $buffer] = canvas(64, 64);
    drawOn($canvas, static function (lv_layer_t $layer): void {
        $dsc = lv_draw_vector_dsc_create($layer);
        $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_HIGH);
        lv_vector_path_move_to($path, fpoint(0, 10));
        lv_vector_path_line_to($path, fpoint(60, 10));
        lv_draw_vector_dsc_set_fill_opa($dsc, LV_OPA_TRANSP);
        lv_draw_vector_dsc_set_stroke_color($dsc, lv_color_hex(0x00FF00));
        lv_draw_vector_dsc_set_stroke_opa($dsc, LV_OPA_COVER);
        lv_draw_vector_dsc_set_stroke_width($dsc, 4.0);
        lv_draw_vector_dsc_set_stroke_dash($dsc, [10.0, 10.0], 2);
        lv_draw_vector_dsc_translate($dsc, 0.0, 20.0);
        lv_draw_vector_dsc_add_path($dsc, $path);
        lv_draw_vector($dsc);
        lv_vector_path_delete($path);
        lv_draw_vector_dsc_delete($dsc);
    });

    expect(pixel($buffer, 5, 30)[1])->toBeGreaterThan(200)
        ->and(pixel($buffer, 15, 30))->toBe([0, 0, 0, 255])
        ->and(pixel($buffer, 5, 10))->toBe([0, 0, 0, 255]);
});

it('fills with a linear gradient from its stops', function (): void {
    [$canvas, $buffer] = canvas(64, 16);
    $red = new lv_grad_stop_t();
    $red->color = lv_color_hex(0xFF0000);
    $red->opa = LV_OPA_COVER;
    $red->frac = 0;
    $blue = new lv_grad_stop_t();
    $blue->color = lv_color_hex(0x0000FF);
    $blue->opa = LV_OPA_COVER;
    $blue->frac = 255;
    drawOn($canvas, static function (lv_layer_t $layer) use ($red, $blue): void {
        $dsc = lv_draw_vector_dsc_create($layer);
        $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_HIGH);
        lv_vector_path_append_rectangle($path, 0, 0, 64, 16, 0, 0);
        lv_draw_vector_dsc_set_fill_linear_gradient($dsc, 0, 0, 64, 0);
        lv_draw_vector_dsc_set_fill_gradient_color_stops($dsc, [$red, $blue], 2);
        lv_draw_vector_dsc_add_path($dsc, $path);
        lv_draw_vector($dsc);
        lv_vector_path_delete($path);
        lv_draw_vector_dsc_delete($dsc);
    });

    expect(pixel($buffer, 1, 8)[0])->toBeGreaterThan(240)
        ->and(pixel($buffer, 62, 8)[2])->toBeGreaterThan(240);
});

it('answers a path\'s bounding box', function (): void {
    $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_MEDIUM);
    lv_vector_path_append_rectangle($path, 10, 20, 30, 40, 0, 0);
    $box = new lv_area_t();

    lv_vector_path_get_bounding($path, $box);

    expect([$box->x1, $box->y1, $box->x2, $box->y2])->toBe([10, 20, 40, 60]);
    lv_vector_path_delete($path);
});

it('composes and applies matrices', function (): void {
    $m = new lv_matrix_t();
    lv_matrix_identity($m);
    expect(lv_matrix_is_identity($m))->toBeTrue();

    lv_matrix_translate($m, 5.0, 7.0);
    $p = fpoint(1, 2);
    lv_matrix_transform_point($m, $p);
    expect([$p->x, $p->y])->toBe([6.0, 9.0])
        ->and(lv_matrix_is_identity_or_translation($m))->toBeTrue();

    $inv = new lv_matrix_t();
    expect(lv_matrix_inverse($inv, $m))->toBeTrue();
    $q = lv_matrix_transform_precise_point($inv, precise(6, 9));
    expect([$q->x, $q->y])->toBe([1.0, 2.0]);
});

it('reads and writes the matrix field, the struct LVGL reads', function (): void {
    $m = new lv_matrix_t();
    expect($m->m)->toBe([0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0]);

    lv_matrix_identity($m);
    lv_matrix_translate($m, 5.0, 7.0);
    expect($m->m)->toBe([1.0, 0.0, 5.0, 0.0, 1.0, 7.0, 0.0, 0.0, 1.0]);

    $m->m = [2, 0, 3, 0, 4, 5, 0, 0, 1];
    expect($m->m)->toBe([2.0, 0.0, 3.0, 0.0, 4.0, 5.0, 0.0, 0.0, 1.0])
        ->and(lv_matrix_is_identity($m))->toBeFalse();

    $m->m = [1.5];
    expect($m->m)->toBe([1.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0]);
});

it('is collected in a cycle, and lists its matrix field after being listed once', function (): void {
    $holder = new stdClass();
    $holder->matrix = new lv_matrix_t();
    lv_matrix_identity($holder->matrix);
    $listed = get_object_vars($holder->matrix)['m'];
    $holder->self = $holder;
    unset($holder);

    expect(gc_collect_cycles())->toBeGreaterThanOrEqual(1)
        ->and($listed)->toBe([1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0]);

    $m = new lv_matrix_t();
    lv_matrix_identity($m);
    get_object_vars($m);
    lv_matrix_translate($m, 2.0, 3.0);
    expect(get_object_vars($m)['m'])->toBe([1.0, 0.0, 2.0, 0.0, 1.0, 3.0, 0.0, 0.0, 1.0]);
});

it('states how many stops a vector gradient holds, as the module was built', function (): void {
    expect(LV_GRADIENT_MAX_STOPS)->toBe(16);
});

it('states how many invalid areas a display holds before it refreshes the whole screen', function (): void {
    expect(LV_INV_BUF_SIZE)->toBe(32);
});

it('writes the struct on every assignment from one line, as LVGL then reads it', function (): void {
    foreach ([2.0, 3.0, 4.0] as $scale) {
        $m = new lv_matrix_t();
        $m->m = [$scale, 0, 0, 0, $scale, 0, 0, 0, 1];
        $p = fpoint(1, 1);
        lv_matrix_transform_point($m, $p);
        expect([$p->x, $p->y])->toBe([$scale, $scale]);
    }
});

it('maps an affine x\' = a·x + c·y + e, y\' = b·x + d·y + f onto m as [a, c, e, b, d, f, 0, 0, 1]', function (array $abcdef): void {
    [$a, $b, $c, $d, $e, $f] = $abcdef;
    $m = new lv_matrix_t();
    $m->m = [$a, $c, $e, $b, $d, $f, 0.0, 0.0, 1.0];

    foreach ([[0.0, 0.0], [10.0, 0.0], [0.0, 10.0], [3.0, -7.0]] as [$x, $y]) {
        $p = fpoint($x, $y);
        lv_matrix_transform_point($m, $p);
        expect($p->x)->toEqualWithDelta($a * $x + $c * $y + $e, 1e-4)
            ->and($p->y)->toEqualWithDelta($b * $x + $d * $y + $f, 1e-4);
    }
})->with([
    'translate' => [[1.0, 0.0, 0.0, 1.0, 12.0, -4.0]],
    'scale' => [[2.0, 0.0, 0.0, 3.0, 0.0, 0.0]],
    'rotate 30°' => [[cos(M_PI / 6), sin(M_PI / 6), -sin(M_PI / 6), cos(M_PI / 6), 0.0, 0.0]],
    'skew x by 0.5' => [[1.0, 0.0, 0.5, 1.0, 0.0, 0.0]],
]);
