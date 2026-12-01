<?php

declare(strict_types=1);

/**
 * Bytes written into LVGL-owned memory through an ARGB8888 canvas, four a pixel in B, G, R, A order. Returns
 * the buffer (keep it alive) and its address.
 *
 * @return array{lv_draw_buf_t, int}
 */
function lvBytes(string $bytes): array
{
    $pixels = intdiv(strlen($bytes) + 3, 4);
    $bytes = str_pad($bytes, $pixels * 4, "\0");
    $buffer = lv_draw_buf_create($pixels, 1, LV_COLOR_FORMAT_ARGB8888, 0);
    $canvas = lv_canvas_create(lv_screen_active());
    lv_canvas_set_draw_buf($canvas, $buffer);
    foreach (str_split($bytes, 4) as $x => $pixel) {
        lv_canvas_set_px($canvas, $x, 0, lv_color_make(ord($pixel[2]), ord($pixel[1]), ord($pixel[0])), ord($pixel[3]));
    }

    return [$buffer, lv_draw_buf_goto_xy($buffer, 0, 0)];
}

beforeEach(function (): void {
    lv_init();
    lv_display_create(8, 8);
});

afterEach(fn () => lv_deinit());

it('appends a path from memory with LVGL\'s own calls', function (): void {
    [$kindsBuffer, $kinds] = lvBytes('MLQCZ');
    [$numbersBuffer, $numbers] = lvBytes(pack('d*', 2, 3, 40, 3, 40, 20, 30, 30, 10, 40, 4, 50, 2, 30));

    $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_MEDIUM);
    lv_vector_path_append_segments($path, $kinds, 5, $numbers, 14);

    $area = new lv_area_t();
    lv_vector_path_get_bounding($path, $area);

    expect([$area->x1, $area->y1, $area->x2, $area->y2])->toBe([2, 3, 40, 50]);
});

it('matches the plain calls, segment for segment', function (): void {
    [$kindsBuffer, $kinds] = lvBytes('MLLZ');
    [$numbersBuffer, $numbers] = lvBytes(pack('d*', 1.5, 2.5, 20, 2.5, 20, 30.25));

    $helper = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_MEDIUM);
    lv_vector_path_append_segments($helper, $kinds, 4, $numbers, 6);

    $plain = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_MEDIUM);
    $point = static function (float $x, float $y): lv_fpoint_t {
        $p = new lv_fpoint_t();
        $p->x = $x;
        $p->y = $y;

        return $p;
    };
    lv_vector_path_move_to($plain, $point(1.5, 2.5));
    lv_vector_path_line_to($plain, $point(20, 2.5));
    lv_vector_path_line_to($plain, $point(20, 30.25));
    lv_vector_path_close($plain);

    $a = new lv_area_t();
    $b = new lv_area_t();
    lv_vector_path_get_bounding($helper, $a);
    lv_vector_path_get_bounding($plain, $b);

    expect([$a->x1, $a->y1, $a->x2, $a->y2])->toBe([$b->x1, $b->y1, $b->x2, $b->y2]);
});

it('changes nothing when given no segments', function (): void {
    $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_MEDIUM);
    lv_vector_path_append_segments($path, 0, 0, 0, 0);

    $area = new lv_area_t();
    lv_vector_path_get_bounding($path, $area);

    expect([$area->x1, $area->y1, $area->x2, $area->y2])->toBe([0, 0, 0, 0]);
});

it('refuses an unknown kind and kinds that take more numbers than given', function (string $kindBytes, array $values, string $message): void {
    [$kindsBuffer, $kinds] = lvBytes($kindBytes);
    [$numbersBuffer, $numbers] = lvBytes(pack('d*', ...$values));
    $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_MEDIUM);

    expect(fn () => lv_vector_path_append_segments($path, $kinds, strlen($kindBytes), $numbers, count($values)))
        ->toThrow(ValueError::class, $message);
})->with([
    'unknown kind' => ['MX', [1, 2], 'must hold the numbers the kinds M, L, Q, C and Z take: segment 1, byte 88, does not fit in the 2 given'],
    'too few numbers' => ['ML', [1, 2, 3], 'must hold the numbers the kinds M, L, Q, C and Z take: segment 1, byte 76, does not fit in the 3 given'],
]);
