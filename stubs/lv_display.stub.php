<?php

/** @generate-class-entries */

/**
 * An lv_display_t. One PHP object per native pointer. lv_display_delete() and lv_deinit() release it.
 */
final class lv_display_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

function lv_display_create(int $hor_res, int $ver_res): ?lv_display_t {}

function lv_display_delete(lv_display_t $disp): void {}

function lv_display_set_default(lv_display_t $disp): void {}

function lv_display_get_default(): ?lv_display_t {}

function lv_display_get_next(?lv_display_t $disp): ?lv_display_t {}

function lv_display_set_resolution(lv_display_t $disp, int $hor_res, int $ver_res): void {}

function lv_display_set_physical_resolution(lv_display_t $disp, int $hor_res, int $ver_res): void {}

function lv_display_set_offset(lv_display_t $disp, int $x, int $y): void {}

function lv_display_set_rotation(lv_display_t $disp, int $rotation): void {}

function lv_display_set_dpi(lv_display_t $disp, int $dpi): void {}

function lv_display_get_horizontal_resolution(?lv_display_t $disp): int {}

function lv_display_get_vertical_resolution(?lv_display_t $disp): int {}

function lv_display_get_original_horizontal_resolution(?lv_display_t $disp): int {}

function lv_display_get_original_vertical_resolution(?lv_display_t $disp): int {}

function lv_display_get_physical_horizontal_resolution(?lv_display_t $disp): int {}

function lv_display_get_physical_vertical_resolution(?lv_display_t $disp): int {}

function lv_display_get_offset_x(?lv_display_t $disp): int {}

function lv_display_get_offset_y(?lv_display_t $disp): int {}

function lv_display_get_rotation(?lv_display_t $disp): int {}

function lv_display_get_dpi(?lv_display_t $disp): int {}

/**
 * $buf1 and $buf2 are memory addresses (0 for none) that LVGL renders into; they are trusted, and must
 * hold $buf_size bytes for as long as the display uses them.
 */
function lv_display_set_buffers(lv_display_t $disp, int $buf1, int $buf2, int $buf_size, int $render_mode): void {}

function lv_display_set_buffers_with_stride(lv_display_t $disp, int $buf1, int $buf2, int $buf_size, int $stride, int $render_mode): void {}

function lv_display_set_draw_buffers(lv_display_t $disp, lv_draw_buf_t $buf1, ?lv_draw_buf_t $buf2): void {}

function lv_display_set_3rd_draw_buffer(lv_display_t $disp, lv_draw_buf_t $buf3): void {}

function lv_display_set_render_mode(lv_display_t $disp, int $render_mode): void {}

/**
 * The callable receives the lv_display_t, the lv_area_t rendered, and the address of its pixels, and calls
 * lv_display_flush_ready() when it has sent them. null removes the callback.
 */
function lv_display_set_flush_cb(lv_display_t $disp, ?callable $flush_cb): void {}

function lv_display_set_color_format(lv_display_t $disp, int $color_format): void {}

function lv_display_get_color_format(lv_display_t $disp): int {}

function lv_display_set_tile_cnt(lv_display_t $disp, int $tile_cnt): void {}

function lv_display_get_tile_cnt(lv_display_t $disp): int {}

function lv_display_set_antialiasing(lv_display_t $disp, bool $en): void {}

function lv_display_get_antialiasing(lv_display_t $disp): bool {}

function lv_display_flush_ready(lv_display_t $disp): void {}

function lv_display_flush_is_last(lv_display_t $disp): bool {}

function lv_display_is_double_buffered(lv_display_t $disp): bool {}

function lv_display_get_render_mode(lv_display_t $disp): int {}

function lv_display_get_screen_active(?lv_display_t $disp): ?lv_obj_t {}

function lv_display_get_screen_prev(?lv_display_t $disp): ?lv_obj_t {}

function lv_display_get_layer_top(?lv_display_t $disp): ?lv_obj_t {}

function lv_display_get_layer_sys(?lv_display_t $disp): ?lv_obj_t {}

function lv_display_get_layer_bottom(?lv_display_t $disp): ?lv_obj_t {}

/** As lv_obj_add_event_cb(), for a display. */
function lv_display_add_event_cb(lv_display_t $disp, callable $event_cb, int $filter, mixed $user_data): lv_event_dsc_t {}

function lv_display_get_event_count(lv_display_t $disp): int {}

function lv_display_remove_event(lv_display_t $disp, int $index): bool {}

function lv_display_get_inactive_time(?lv_display_t $disp): int {}

function lv_display_trigger_activity(?lv_display_t $disp): void {}

function lv_display_enable_invalidation(?lv_display_t $disp, bool $en): void {}

function lv_display_is_invalidation_enabled(?lv_display_t $disp): bool {}

function lv_display_get_buf_active(?lv_display_t $disp): ?lv_draw_buf_t {}

function lv_display_rotate_area(lv_display_t $disp, lv_area_t $area): void {}

function lv_display_get_draw_buf_size(lv_display_t $disp): int {}

function lv_display_get_invalidated_draw_buf_size(lv_display_t $disp, int $width, int $height): int {}

function lv_dpx(int $n): int {}

function lv_display_dpx(?lv_display_t $disp, int $n): int {}
