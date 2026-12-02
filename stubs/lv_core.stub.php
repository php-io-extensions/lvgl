<?php

/** @generate-class-entries */

/**
 * An lv_obj_t. One PHP object per native pointer. The extension watches each object it boxes for LVGL's delete, after which the handle holds NULL.
 */
final class lv_obj_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An lv_event_t, valid only while the callback it was handed to runs; afterwards it holds NULL.
 */
final class lv_event_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An lv_event_dsc_t: one callback added to an object or display. It holds NULL once removed or once its owner is deleted.
 */
final class lv_event_dsc_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

function lv_init(): void {}

function lv_deinit(): void {}

function lv_is_initialized(): bool {}

function lv_tick_inc(int $tick_period): void {}

function lv_tick_get(): int {}

/** LVGL's allocator: the address of $size bytes, or 0 when LVGL has none. */
function lv_malloc(int $size): int {}

/** LVGL's allocator: the address of $size zeroed bytes, or 0 when LVGL has none. */
function lv_malloc_zeroed(int $size): int {}

/** Frees memory at an address lv_malloc() or lv_malloc_zeroed() returned. The address is trusted. */
function lv_free(int $data): void {}

function lv_tick_elaps(int $prev_tick): int {}

function lv_tick_diff(int $tick, int $prev_tick): int {}

/** The callable answers the milliseconds since an arbitrary start; null restores lv_tick_inc counting. */
function lv_tick_set_cb(?callable $cb): void {}

function lv_timer_handler(): int {}

function lv_timer_handler_run_in_period(int $period): int {}

function lv_timer_periodic_handler(): void {}

function lv_timer_get_time_until_next(): int {}

function lv_timer_get_idle(): int {}

function lv_timer_enable(bool $en): void {}

function lv_refr_now(?lv_display_t $disp): void {}

function lv_obj_create(?lv_obj_t $parent): ?lv_obj_t {}

function lv_obj_delete(lv_obj_t $obj): void {}

function lv_obj_clean(lv_obj_t $obj): void {}

function lv_obj_set_pos(lv_obj_t $obj, int $x, int $y): void {}

function lv_obj_set_size(lv_obj_t $obj, int $w, int $h): void {}

function lv_obj_set_style_bg_color(lv_obj_t $obj, lv_color_t $value, int $selector): void {}

function lv_obj_invalidate(lv_obj_t $obj): int {}

function lv_obj_invalidate_area(lv_obj_t $obj, lv_area_t $area): int {}

function lv_screen_active(): ?lv_obj_t {}

function lv_screen_load(lv_obj_t $scr): void {}

function lv_layer_top(): ?lv_obj_t {}

function lv_layer_sys(): ?lv_obj_t {}

function lv_layer_bottom(): ?lv_obj_t {}

/**
 * The callable receives the lv_event_t. $user_data is any PHP value; lv_event_get_user_data() and
 * lv_event_dsc_get_user_data() answer it.
 */
function lv_obj_add_event_cb(lv_obj_t $obj, callable $event_cb, int $filter, mixed $user_data): lv_event_dsc_t {}

function lv_obj_remove_event_dsc(lv_obj_t $obj, lv_event_dsc_t $dsc): bool {}

function lv_event_get_code(lv_event_t $e): int {}

function lv_event_get_target_obj(lv_event_t $e): ?lv_obj_t {}

function lv_event_get_current_target_obj(lv_event_t $e): ?lv_obj_t {}

/** The layer to draw on in an LV_EVENT_DRAW_* event, valid while the callback runs. */
function lv_event_get_layer(lv_event_t $e): ?lv_layer_t {}

function lv_event_get_user_data(lv_event_t $e): mixed {}

function lv_event_dsc_get_user_data(lv_event_dsc_t $dsc): mixed {}

/** A copy of the area of an LV_EVENT_INVALIDATE_AREA event, or null in another event. */
function lv_event_get_invalidated_area(lv_event_t $e): ?lv_area_t {}

function lv_event_stop_bubbling(lv_event_t $e): void {}

function lv_event_stop_processing(lv_event_t $e): void {}

function lv_event_code_get_name(int $code): string {}
