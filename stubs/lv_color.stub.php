<?php

/** @generate-class-entries */

final class lv_color_t
{
    public int $blue = 0;
    public int $green = 0;
    public int $red = 0;
}

final class lv_color32_t
{
    public int $blue = 0;
    public int $green = 0;
    public int $red = 0;
    public int $alpha = 0;
}

final class lv_color16_t
{
    public int $blue = 0;
    public int $green = 0;
    public int $red = 0;
}

final class lv_color_hsv_t
{
    public int $h = 0;
    public int $s = 0;
    public int $v = 0;
}

/**
 * An lv_grad_dsc_t, held whole inside the PHP object, zeroed when made with new. The lv_grad_* calls set
 * it; the rectangle, fill and triangle descriptors copy it.
 */
final class lv_grad_dsc_t
{
}

function lv_color_format_get_bpp(int $cf): int {}

function lv_color_format_get_size(int $cf): int {}

function lv_color_format_has_alpha(int $src_cf): bool {}

function lv_color_to_32(lv_color_t $color, int $opa): lv_color32_t {}

function lv_color_to_int(lv_color_t $c): int {}

function lv_color_eq(lv_color_t $c1, lv_color_t $c2): bool {}

function lv_color32_eq(lv_color32_t $c1, lv_color32_t $c2): bool {}

function lv_color_hex(int $c): lv_color_t {}

function lv_color_make(int $r, int $g, int $b): lv_color_t {}

function lv_color32_make(int $r, int $g, int $b, int $a): lv_color32_t {}

function lv_color_hex3(int $c): lv_color_t {}

function lv_color_to_u16(lv_color_t $color): int {}

function lv_color_to_u32(lv_color_t $color): int {}

function lv_color_16_16_mix(int $c1, int $c2, int $mix): int {}

function lv_color_lighten(lv_color_t $c, int $lvl): lv_color_t {}

function lv_color_darken(lv_color_t $c, int $lvl): lv_color_t {}

function lv_color_hsv_to_rgb(int $h, int $s, int $v): lv_color_t {}

function lv_color_rgb_to_hsv(int $r8, int $g8, int $b8): lv_color_hsv_t {}

function lv_color_to_hsv(lv_color_t $color): lv_color_hsv_t {}

function lv_color_white(): lv_color_t {}

function lv_color_black(): lv_color_t {}

function lv_color_premultiply(lv_color32_t $c): void {}

function lv_color16_premultiply(lv_color16_t $c, int $a): void {}

function lv_color_luminance(lv_color_t $c): int {}

function lv_color16_luminance(lv_color16_t $c): int {}

function lv_color32_luminance(lv_color32_t $c): int {}

function lv_color_mix(lv_color_t $c1, lv_color_t $c2, int $mix): lv_color_t {}

function lv_color_mix32(lv_color32_t $fg, lv_color32_t $bg): lv_color32_t {}

function lv_color_mix32_premultiplied(lv_color32_t $fg, lv_color32_t $bg): lv_color32_t {}

function lv_color_brightness(lv_color_t $c): int {}

function lv_color_over32(lv_color32_t $fg, lv_color32_t $bg): lv_color32_t {}

function lv_palette_main(int $p): lv_color_t {}

function lv_palette_lighten(int $p, int $lvl): lv_color_t {}

function lv_palette_darken(int $p, int $lvl): lv_color_t {}

/**
 * $colors is a list of lv_color_t; $opa (null: every stop opaque) and $fracs (null: stops spread evenly) lists of ints.
 */
function lv_grad_init_stops(lv_grad_dsc_t $grad, array $colors, ?array $opa, ?array $fracs, int $num_stops): void {}

function lv_grad_horizontal_init(lv_grad_dsc_t $dsc): void {}

function lv_grad_vertical_init(lv_grad_dsc_t $dsc): void {}

function lv_grad_linear_init(lv_grad_dsc_t $dsc, int $from_x, int $from_y, int $to_x, int $to_y, int $extend): void {}

function lv_grad_radial_init(lv_grad_dsc_t $dsc, int $center_x, int $center_y, int $to_x, int $to_y, int $extend): void {}

function lv_grad_radial_set_focal(lv_grad_dsc_t $dsc, int $center_x, int $center_y, int $radius): void {}

function lv_grad_conical_init(lv_grad_dsc_t $dsc, int $center_x, int $center_y, int $start_angle, int $end_angle, int $extend): void {}
