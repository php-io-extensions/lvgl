<?php

declare(strict_types=1);

// Site lvgl-point-count (outcome 1): lv_point_array_transform reads and writes count points as a size_t. A
// negative count is a size no copy holds: LVGL runs off its end.

beforeEach(function (): void {
    requireProbeBuild();
    requireGuardPages();
});

it('refuses a negative count, with which LVGL runs off the copy (SIGBUS or SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $points = [new lv_point_t()];
        lv_point_array_transform($points, -1, 900, 256, 256, new lv_point_t(), false);

        return 'transformed';
    PHP;

    $kept = lvChild($code);
    $off = lvChild($code, 'lvgl-point-count');

    expect($kept['threw'])->toBe('ValueError: lv_point_array_transform(): Argument #2 ($count) must be greater than or equal to 0')
        ->and($off['signal'])->toBeIn([PROBE_SIGBUS, PROBE_SIGSEGV]);
});
