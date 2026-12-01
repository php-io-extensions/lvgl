<?php

declare(strict_types=1);

// Site lvgl-path-memory (outcome 1): lv_vector_path_append_segments reads $segments kind bytes and the
// numbers they take from two addresses. A kind whose numbers fall past the $count given sends the read past
// what the caller described.

beforeEach(fn () => requireProbeBuild());

it('refuses a cubic with no numbers given, whose six numbers it would read at address 0 (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $buffer = lv_draw_buf_create(1, 1, LV_COLOR_FORMAT_ARGB8888, 0);
        $canvas = lv_canvas_create(lv_screen_active());
        lv_canvas_set_draw_buf($canvas, $buffer);
        // ARGB8888 stores B, G, R, A: blue 0x43 makes the first byte 'C'.
        lv_canvas_set_px($canvas, 0, 0, lv_color_make(0, 0, 0x43), 255);

        $path = lv_vector_path_create(LV_VECTOR_PATH_QUALITY_MEDIUM);
        lv_vector_path_append_segments($path, lv_draw_buf_goto_xy($buffer, 0, 0), 1, 0, 0);

        return 'appended';
    PHP;

    $kept = lvChild($code);
    $off = lvChild($code, 'lvgl-path-memory');

    expect($kept['threw'])->toBe('ValueError: lv_vector_path_append_segments(): Argument #5 ($count) must hold the numbers the kinds M, L, Q, C and Z take: segment 0, byte 67, does not fit in the 0 given')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
