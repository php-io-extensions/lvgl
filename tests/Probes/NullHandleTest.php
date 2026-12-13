<?php

declare(strict_types=1);

// Site lvgl-null-handle (outcome 1): LVGL checks NULL arguments itself in most functions; tools/sweep.php
// finds the two it dereferences NULL in. A handle that holds NULL (freed by LVGL, released when its
// callback returned, or made by fromPointer(0)) gives it NULL.

beforeEach(fn () => requireProbeBuild());

it('refuses a parent layer holding NULL, which lv_draw_layer_create dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $area = new lv_area_t();
        lv_area_set($area, 0, 0, 9, 9);

        return lv_draw_layer_create(lv_layer_t::fromPointer(0), LV_COLOR_FORMAT_ARGB8888, $area);
    PHP;

    $kept = lvChild($code);
    $off = lvChild($code, 'lvgl-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: lv_draw_layer_create(): Argument #1 ($parent_layer) holds NULL: LVGL freed it, its callback returned, or it was made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses an event whose callback returned, which lv_event_get_user_data dereferences (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $kept = null;
        $obj = lv_obj_create(lv_screen_active());
        lv_obj_add_event_cb($obj, static function (lv_event_t $e) use (&$kept): void {
            $kept = $e;
        }, LV_EVENT_DELETE, 'data');
        lv_obj_delete($obj);

        return lv_event_get_user_data($kept);
    PHP;

    $kept = lvChild($code);
    $off = lvChild($code, 'lvgl-null-handle');

    expect($kept['threw'])->toBe('ValueError: lv_event_get_user_data(): Argument #1 ($e) holds NULL: LVGL freed it, its callback returned, or it was made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses assigning the clip area of a layer holding NULL, which writes through NULL (SIGSEGV) without the refusal', function (): void {
    $code = <<<'PHP'
        $area = new lv_area_t();
        lv_area_set($area, 0, 0, 9, 9);
        lv_layer_t::fromPointer(0)->_clip_area = $area;

        return true;
    PHP;

    $kept = lvChild($code);
    $off = lvChild($code, 'lvgl-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('Error: lv_layer_t::$_clip_area cannot be assigned: the layer holds NULL: LVGL freed it, its callback returned, or it was made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});
