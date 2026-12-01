<?php

/** @generate-class-entries */

final class lv_area_t
{
    public int $x1 = 0;
    public int $y1 = 0;
    public int $x2 = 0;
    public int $y2 = 0;
}

final class lv_point_t
{
    public int $x = 0;
    public int $y = 0;
}

/** lv_value_precise_t is float in this build (LV_USE_FLOAT 1). */
final class lv_point_precise_t
{
    public float $x = 0.0;
    public float $y = 0.0;
}

function lv_area_set(lv_area_t $area_p, int $x1, int $y1, int $x2, int $y2): void {}

function lv_area_copy(lv_area_t $dest, lv_area_t $src): void {}

function lv_area_get_width(lv_area_t $area_p): int {}

function lv_area_get_height(lv_area_t $area_p): int {}

function lv_area_set_width(lv_area_t $area_p, int $w): void {}

function lv_area_set_height(lv_area_t $area_p, int $h): void {}

function lv_area_get_size(lv_area_t $area_p): int {}

function lv_area_increase(lv_area_t $area, int $w_extra, int $h_extra): void {}

function lv_area_move(lv_area_t $area, int $x_ofs, int $y_ofs): void {}

function lv_area_align(lv_area_t $base, lv_area_t $to_align, int $align, int $ofs_x, int $ofs_y): void {}

function lv_point_transform(lv_point_t $point, int $angle, int $scale_x, int $scale_y, lv_point_t $pivot, bool $zoom_first): void {}

/**
 * The first $count points are transformed in place.
 *
 * $points is a list of lv_point_t.
 */
function lv_point_array_transform(array $points, int $count, int $angle, int $scale_x, int $scale_y, lv_point_t $pivot, bool $zoom_first): void {}

function lv_point_from_precise(lv_point_precise_t $p): lv_point_t {}

function lv_point_to_precise(lv_point_t $p): lv_point_precise_t {}

function lv_point_set(lv_point_t $p, int $x, int $y): void {}

function lv_point_precise_set(lv_point_precise_t $p, float $x, float $y): void {}

function lv_point_swap(lv_point_t $p1, lv_point_t $p2): void {}

function lv_point_precise_swap(lv_point_precise_t $p1, lv_point_precise_t $p2): void {}

function lv_pct(int $x): int {}

function lv_pct_to_px(int $v, int $base): int {}
