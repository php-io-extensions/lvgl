<?php

declare(strict_types=1);

// Site lvgl-null-layer-clip (outcome 1): assigning lv_layer_t::$_clip_area copies the area into the layer
// struct. A handle that holds NULL (freed by LVGL, or made by fromPointer(0)) makes that a write through NULL.

beforeEach(fn () => requireProbeBuild());

it('refuses assigning the clip area of a layer holding NULL, which writes through NULL (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $area = new lv_area_t();
        lv_area_set($area, 0, 0, 9, 9);
        lv_layer_t::fromPointer(0)->_clip_area = $area;

        return true;
    PHP;

    $kept = lvChild($code);
    $off = lvChild($code, 'lvgl-null-layer-clip');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('Error: lv_layer_t::$_clip_area cannot be assigned: the layer holds NULL: LVGL freed it, its callback returned, or it was made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
