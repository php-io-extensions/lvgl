<?php

/** @generate-class-entries */

/**
 * An lv_draw_buf_t. One PHP object per native pointer. lv_draw_buf_destroy() releases one LVGL made; one made by lv_draw_buf_init() is storage the PHP object owns.
 */
final class lv_draw_buf_t
{
    /** The struct's data: the address of the buffer's memory, a 1-bit buffer's palette first; 0 for a handle holding NULL. */
    public readonly int $data;

    /** The struct's data_size: the bytes at $data; 0 for a handle holding NULL. */
    public readonly int $data_size;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

function lv_draw_buf_create(int $w, int $h, int $cf, int $stride): ?lv_draw_buf_t {}

function lv_draw_buf_dup(lv_draw_buf_t $draw_buf): ?lv_draw_buf_t {}

/**
 * The C call initializes a caller's lv_draw_buf_t: $draw_buf receives a new handle owning that struct,
 * over the memory at address $data, which is trusted and must hold $data_size bytes while the buffer is used.
 */
function lv_draw_buf_init(?lv_draw_buf_t &$draw_buf, int $w, int $h, int $cf, int $stride, int $data, int $data_size): int {}

function lv_draw_buf_reshape(lv_draw_buf_t $draw_buf, int $cf, int $w, int $h, int $stride): ?lv_draw_buf_t {}

function lv_draw_buf_destroy(lv_draw_buf_t $draw_buf): void {}

function lv_draw_buf_clear(lv_draw_buf_t $draw_buf, ?lv_area_t $a): void {}

function lv_draw_buf_copy(lv_draw_buf_t $dest, ?lv_area_t $dest_area, lv_draw_buf_t $src, ?lv_area_t $src_area): void {}

/** The address of pixel ($x, $y), or 0. */
function lv_draw_buf_goto_xy(lv_draw_buf_t $buf, int $x, int $y): int {}

function lv_draw_buf_is_position_valid(lv_draw_buf_t $buf, int $x, int $y): bool {}

function lv_draw_buf_adjust_stride(lv_draw_buf_t $src, int $stride): int {}

function lv_draw_buf_premultiply(lv_draw_buf_t $draw_buf): int {}

function lv_draw_buf_has_flag(lv_draw_buf_t $draw_buf, int $flag): bool {}

function lv_draw_buf_set_flag(lv_draw_buf_t $draw_buf, int $flag): void {}

function lv_draw_buf_clear_flag(lv_draw_buf_t $draw_buf, int $flag): void {}

function lv_draw_buf_set_palette(lv_draw_buf_t $draw_buf, int $index, lv_color32_t $color): void {}

function lv_draw_buf_width_to_stride(int $w, int $cf): int {}

/** $buf is an address; answers the aligned address. */
function lv_draw_buf_align(int $buf, int $color_format): int {}

function lv_draw_buf_invalidate_cache(lv_draw_buf_t $draw_buf, ?lv_area_t $area): void {}

function lv_draw_buf_flush_cache(lv_draw_buf_t $draw_buf, ?lv_area_t $area): void {}
