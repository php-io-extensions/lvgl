<?php

/** @generate-class-entries */

final class lv_fpoint_t
{
    public float $x = 0.0;
    public float $y = 0.0;
}

/** lv_grad_stop_t: one stop of a vector gradient. */
final class lv_grad_stop_t
{
    public lv_color_t $color;
    public int $opa = 0;
    public int $frac = 0;
}

/**
 * An lv_matrix_t, held whole inside the PHP object, zeroed when made with new. The lv_matrix_* calls set
 * and read it; the vector descriptor's transform calls copy it; $m reads and writes its field.
 */
final class lv_matrix_t
{
    /** m[3][3], nine floats in the struct's own order: m[0][0], m[0][1], m[0][2], m[1][0], ... Assign the whole list. */
    public array $m;
}

/**
 * An lv_vector_path_t. lv_vector_path_delete() releases it. Adding it to a vector descriptor copies it.
 */
final class lv_vector_path_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * An lv_draw_vector_dsc_t over a layer. lv_draw_vector() hands its paths to a draw task;
 * lv_draw_vector_dsc_delete() releases it.
 */
final class lv_draw_vector_dsc_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

function lv_matrix_identity(lv_matrix_t $matrix): void {}

function lv_matrix_translate(lv_matrix_t $matrix, float $tx, float $ty): void {}

function lv_matrix_scale(lv_matrix_t $matrix, float $scale_x, float $scale_y): void {}

function lv_matrix_rotate(lv_matrix_t $matrix, float $degree): void {}

function lv_matrix_skew(lv_matrix_t $matrix, float $skew_x, float $skew_y): void {}

function lv_matrix_multiply(lv_matrix_t $matrix, lv_matrix_t $mul): void {}

function lv_matrix_inverse(lv_matrix_t $matrix, lv_matrix_t $m): bool {}

function lv_matrix_transform_precise_point(lv_matrix_t $matrix, lv_point_precise_t $point): lv_point_precise_t {}

function lv_matrix_transform_area(lv_matrix_t $matrix, lv_area_t $area): lv_area_t {}

function lv_matrix_is_identity(lv_matrix_t $matrix): bool {}

function lv_matrix_is_identity_or_translation(lv_matrix_t $matrix): bool {}

function lv_matrix_transpose(lv_matrix_t $src, lv_matrix_t $dst): void {}

function lv_matrix_transform_point(lv_matrix_t $matrix, lv_fpoint_t $point): void {}

function lv_matrix_transform_path(lv_matrix_t $matrix, lv_vector_path_t $path): void {}

function lv_vector_path_create(int $quality): ?lv_vector_path_t {}

function lv_vector_path_copy(lv_vector_path_t $target_path, lv_vector_path_t $path): void {}

function lv_vector_path_clear(lv_vector_path_t $path): void {}

function lv_vector_path_delete(lv_vector_path_t $path): void {}

function lv_vector_path_move_to(lv_vector_path_t $path, lv_fpoint_t $p): void {}

function lv_vector_path_line_to(lv_vector_path_t $path, lv_fpoint_t $p): void {}

function lv_vector_path_quad_to(lv_vector_path_t $path, lv_fpoint_t $p1, lv_fpoint_t $p2): void {}

function lv_vector_path_cubic_to(lv_vector_path_t $path, lv_fpoint_t $p1, lv_fpoint_t $p2, lv_fpoint_t $p3): void {}

function lv_vector_path_arc_to(lv_vector_path_t $path, float $radius_x, float $radius_y, float $rotate_angle, bool $large_arc, bool $clockwise, lv_fpoint_t $p): void {}

function lv_vector_path_close(lv_vector_path_t $path): void {}

/**
 * Binding addition: appends a path's segments from memory at two addresses with LVGL's own move, line,
 * quad, cubic and close calls, in one call. $kinds: one byte a segment, M, L, Q, C or Z. $numbers: the
 * doubles they take, at most $count. Checked whole before the path changes.
 */
function lv_vector_path_append_segments(lv_vector_path_t $path, int $kinds, int $segments, int $numbers, int $count): void {}

function lv_vector_path_get_bounding(lv_vector_path_t $path, lv_area_t $area): void {}

function lv_vector_path_append_rectangle(lv_vector_path_t $path, float $x, float $y, float $w, float $h, float $rx, float $ry): void {}

function lv_vector_path_append_rect(lv_vector_path_t $path, lv_area_t $rect, float $rx, float $ry): void {}

function lv_vector_path_append_circle(lv_vector_path_t $path, lv_fpoint_t $c, float $rx, float $ry): void {}

function lv_vector_path_append_arc(lv_vector_path_t $path, lv_fpoint_t $c, float $radius, float $start_angle, float $sweep, bool $pie): void {}

function lv_vector_path_append_path(lv_vector_path_t $path, lv_vector_path_t $subpath): void {}

function lv_draw_vector_dsc_create(lv_layer_t $layer): ?lv_draw_vector_dsc_t {}

function lv_draw_vector_dsc_delete(lv_draw_vector_dsc_t $dsc): void {}

function lv_draw_vector_dsc_set_transform(lv_draw_vector_dsc_t $dsc, lv_matrix_t $matrix): void {}

function lv_draw_vector_dsc_set_blend_mode(lv_draw_vector_dsc_t $dsc, int $blend): void {}

function lv_draw_vector_dsc_set_fill_color32(lv_draw_vector_dsc_t $dsc, lv_color32_t $color): void {}

function lv_draw_vector_dsc_set_fill_color(lv_draw_vector_dsc_t $dsc, lv_color_t $color): void {}

function lv_draw_vector_dsc_set_fill_opa(lv_draw_vector_dsc_t $dsc, int $opa): void {}

function lv_draw_vector_dsc_set_fill_rule(lv_draw_vector_dsc_t $dsc, int $rule): void {}

function lv_draw_vector_dsc_set_fill_units(lv_draw_vector_dsc_t $dsc, int $units): void {}

/** The image descriptor is copied; its source draw buffer must live until the vector is drawn. */
function lv_draw_vector_dsc_set_fill_image(lv_draw_vector_dsc_t $dsc, lv_draw_image_dsc_t $img_dsc): void {}

function lv_draw_vector_dsc_set_fill_linear_gradient(lv_draw_vector_dsc_t $dsc, float $x1, float $y1, float $x2, float $y2): void {}

function lv_draw_vector_dsc_set_fill_radial_gradient(lv_draw_vector_dsc_t $dsc, float $cx, float $cy, float $radius): void {}

function lv_draw_vector_dsc_set_fill_gradient_spread(lv_draw_vector_dsc_t $dsc, int $spread): void {}

/**
 * $stops is a list of lv_grad_stop_t; $count of them are read.
 */
function lv_draw_vector_dsc_set_fill_gradient_color_stops(lv_draw_vector_dsc_t $dsc, array $stops, int $count): void {}

function lv_draw_vector_dsc_set_fill_transform(lv_draw_vector_dsc_t $dsc, lv_matrix_t $matrix): void {}

function lv_draw_vector_dsc_set_stroke_color32(lv_draw_vector_dsc_t $dsc, lv_color32_t $color): void {}

function lv_draw_vector_dsc_set_stroke_color(lv_draw_vector_dsc_t $dsc, lv_color_t $color): void {}

function lv_draw_vector_dsc_set_stroke_opa(lv_draw_vector_dsc_t $dsc, int $opa): void {}

function lv_draw_vector_dsc_set_stroke_width(lv_draw_vector_dsc_t $dsc, float $width): void {}

/**
 * $dash_pattern is a list of floats, $dash_count of them read; null clears the dash.
 */
function lv_draw_vector_dsc_set_stroke_dash(lv_draw_vector_dsc_t $dsc, ?array $dash_pattern, int $dash_count): void {}

function lv_draw_vector_dsc_set_stroke_cap(lv_draw_vector_dsc_t $dsc, int $cap): void {}

function lv_draw_vector_dsc_set_stroke_join(lv_draw_vector_dsc_t $dsc, int $join): void {}

function lv_draw_vector_dsc_set_stroke_miter_limit(lv_draw_vector_dsc_t $dsc, int $miter_limit): void {}

function lv_draw_vector_dsc_set_stroke_linear_gradient(lv_draw_vector_dsc_t $dsc, float $x1, float $y1, float $x2, float $y2): void {}

function lv_draw_vector_dsc_set_stroke_radial_gradient(lv_draw_vector_dsc_t $dsc, float $cx, float $cy, float $radius): void {}

function lv_draw_vector_dsc_set_stroke_gradient_spread(lv_draw_vector_dsc_t $dsc, int $spread): void {}

/**
 * $stops is a list of lv_grad_stop_t; $count of them are read.
 */
function lv_draw_vector_dsc_set_stroke_gradient_color_stops(lv_draw_vector_dsc_t $dsc, array $stops, int $count): void {}

function lv_draw_vector_dsc_set_stroke_transform(lv_draw_vector_dsc_t $dsc, lv_matrix_t $matrix): void {}

function lv_draw_vector_dsc_identity(lv_draw_vector_dsc_t $dsc): void {}

function lv_draw_vector_dsc_scale(lv_draw_vector_dsc_t $dsc, float $scale_x, float $scale_y): void {}

function lv_draw_vector_dsc_rotate(lv_draw_vector_dsc_t $dsc, float $degree): void {}

function lv_draw_vector_dsc_translate(lv_draw_vector_dsc_t $dsc, float $tx, float $ty): void {}

function lv_draw_vector_dsc_skew(lv_draw_vector_dsc_t $dsc, float $skew_x, float $skew_y): void {}

function lv_draw_vector_dsc_add_path(lv_draw_vector_dsc_t $dsc, lv_vector_path_t $path): void {}

function lv_draw_vector_dsc_clear_area(lv_draw_vector_dsc_t $dsc, lv_area_t $rect): void {}

function lv_draw_vector(lv_draw_vector_dsc_t $dsc): void {}
