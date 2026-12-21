<?php

declare(strict_types=1);

it('hands the callable its event, and the user data it was added with', function (): void {
    ['display' => $display] = panel(32, 32);
    $obj = lv_obj_create(lv_screen_active());
    $got = [];
    $dsc = lv_obj_add_event_cb($obj, static function (lv_event_t $e) use (&$got): void {
        $got[] = [lv_event_get_code($e), lv_event_get_target_obj($e), lv_event_get_user_data($e)];
    }, LV_EVENT_SIZE_CHANGED, ['answer' => 42]);

    lv_obj_set_size($obj, 20, 20);
    lv_refr_now($display);

    expect($got)->toBe([[LV_EVENT_SIZE_CHANGED, $obj, ['answer' => 42]]])
        ->and(lv_event_dsc_get_user_data($dsc))->toBe(['answer' => 42]);
});

it('releases the event and its layer when the callback returns', function (): void {
    ['display' => $display] = panel(10, 10);
    $kept = [];
    onDraw(static function (lv_layer_t $layer) use (&$kept): void {
        $kept[] = $layer;
    });

    lv_refr_now($display);

    expect($kept)->not->toBeEmpty()
        ->and($kept[0]->pointer())->toBe(0);
});

it('stops calling a callable once its descriptor is removed', function (): void {
    ['display' => $display] = panel(32, 32);
    $obj = lv_obj_create(lv_screen_active());
    $calls = 0;
    $kept = 0;
    lv_obj_add_event_cb($obj, static function () use (&$kept): void {
        $kept++;
    }, LV_EVENT_SIZE_CHANGED, null);
    $dsc = lv_obj_add_event_cb($obj, static function () use (&$calls): void {
        $calls++;
    }, LV_EVENT_SIZE_CHANGED, null);

    expect(lv_obj_remove_event_dsc($obj, $dsc))->toBeTrue();
    lv_obj_set_size($obj, 30, 30);
    lv_refr_now($display);

    expect($kept)->toBe(1)
        ->and($calls)->toBe(0)
        ->and($dsc->pointer())->toBe(0);
});

it('releases a display callback when its event index is removed', function (): void {
    $display = lv_display_create(32, 32);
    $index = lv_display_get_event_count($display);
    $descriptor = lv_display_add_event_cb($display, static function (): void {}, LV_EVENT_SIZE_CHANGED, null);

    expect(lv_display_remove_event($display, $index))->toBeTrue()
        ->and($descriptor->pointer())->toBe(0)
        ->and(lv_display_get_event_count($display))->toBe($index);
});

it('runs a delete callable and then releases the object and its descriptors', function (): void {
    lv_display_create(32, 32);
    $obj = lv_obj_create(lv_screen_active());
    $deleted = false;
    $dsc = lv_obj_add_event_cb($obj, static function () use (&$deleted): void {
        $deleted = true;
    }, LV_EVENT_DELETE, null);

    lv_obj_delete($obj);

    expect($deleted)->toBeTrue()
        ->and($obj->pointer())->toBe(0)
        ->and($dsc->pointer())->toBe(0)
        ->and(lv_obj_invalidate($obj))->toBe(LV_RESULT_INVALID);
});

it('releases the children of a deleted object too', function (): void {
    lv_display_create(32, 32);
    $parent = lv_obj_create(lv_screen_active());
    $child = lv_obj_create($parent);

    lv_obj_clean($parent);

    expect($child->pointer())->toBe(0)
        ->and($parent->pointer())->not->toBe(0);
});

it('names event codes as LVGL does', function (): void {
    expect(lv_event_code_get_name(LV_EVENT_CLICKED))->toBe('EVENT_CLICKED');
});

it('leaves every handle holding NULL after lv_deinit', function (): void {
    $display = lv_display_create(10, 10);
    $obj = lv_obj_create(lv_screen_active());

    lv_deinit();
    lv_init();

    expect($display->pointer())->toBe(0)
        ->and($obj->pointer())->toBe(0);
});
