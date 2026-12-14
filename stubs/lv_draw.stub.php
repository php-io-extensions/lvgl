<?php

/** @generate-class-entries */

/**
 * An lv_layer_t: one an event hands a callback (valid while it runs), one lv_draw_layer_create() made (lv_draw_layer_delete() releases it), or one lv_layer_init() or lv_canvas_init_layer() initialized, which is storage the PHP object owns.
 */
final class lv_layer_t
{
    /** The struct's _clip_area: the clip, in absolute coordinates, LVGL copies into each draw task and vector scissor added to the layer. Read as a new lv_area_t from the struct each time; assign a whole lv_area_t to set it. An all-zero area for a handle holding NULL, which cannot be assigned. */
    public lv_area_t $_clip_area;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * The fields of lv_draw_dsc_base_t a caller sets. obj, layer, dsc_size and user_data are LVGL's and are not read.
 */
final class lv_draw_dsc_base_t
{
    public int $part = 0;
    public int $id1 = 0;
    public int $id2 = 0;
    public int $drop_shadow_ofs_x = 0;
    public int $drop_shadow_ofs_y = 0;
    public lv_color_t $drop_shadow_color;
    public int $drop_shadow_opa = 0;
    public int $drop_shadow_blur_radius = 0;
    public int $drop_shadow_quality = 0;
}

/**
 * lv_draw_rect_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_rect_dsc_t
{
    public lv_draw_dsc_base_t $base;
    public int $radius = 0;
    public int $bg_opa = 0;
    public lv_color_t $bg_color;
    public lv_grad_dsc_t $bg_grad;
    public ?lv_draw_buf_t $bg_image_src = null;
    public lv_color_t $bg_image_recolor;
    public int $bg_image_opa = 0;
    public int $bg_image_recolor_opa = 0;
    public int $bg_image_tiled = 0;
    public int $border_opa = 0;
    public lv_color_t $border_color;
    public int $border_width = 0;
    public int $border_side = 0;
    public int $border_post = 0;
    public int $outline_opa = 0;
    public lv_color_t $outline_color;
    public int $outline_width = 0;
    public int $outline_pad = 0;
    public int $shadow_opa = 0;
    public lv_color_t $shadow_color;
    public int $shadow_width = 0;
    public int $shadow_offset_x = 0;
    public int $shadow_offset_y = 0;
    public int $shadow_spread = 0;
}

/**
 * lv_draw_fill_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_fill_dsc_t
{
    public lv_draw_dsc_base_t $base;
    public int $radius = 0;
    public int $opa = 0;
    public lv_color_t $color;
    public lv_grad_dsc_t $grad;
}

/**
 * lv_draw_border_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_border_dsc_t
{
    public lv_draw_dsc_base_t $base;
    public int $radius = 0;
    public lv_color_t $color;
    public int $width = 0;
    public int $opa = 0;
    public int $side = 0;
}

/**
 * lv_draw_box_shadow_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_box_shadow_dsc_t
{
    public lv_draw_dsc_base_t $base;
    public int $radius = 0;
    public lv_color_t $color;
    public int $width = 0;
    public int $spread = 0;
    public int $ofs_x = 0;
    public int $ofs_y = 0;
    public int $opa = 0;
    public int $bg_cover = 0;
}

/**
 * lv_draw_line_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_line_dsc_t
{
    public lv_draw_dsc_base_t $base;
    public lv_point_precise_t $p1;
    public lv_point_precise_t $p2;
    public lv_color_t $color;
    public int $width = 0;
    public int $dash_width = 0;
    public int $dash_gap = 0;
    public int $opa = 0;
    public int $round_start = 0;
    public int $round_end = 0;
    public int $raw_end = 0;
}

/**
 * lv_draw_arc_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_arc_dsc_t
{
    public lv_draw_dsc_base_t $base;
    public lv_color_t $color;
    public int $width = 0;
    public float $start_angle = 0.0;
    public float $end_angle = 0.0;
    public lv_point_t $center;
    public ?lv_draw_buf_t $img_src = null;
    public int $radius = 0;
    public int $opa = 0;
    public int $rounded = 0;
}

/**
 * lv_draw_triangle_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_triangle_dsc_t
{
    public lv_draw_dsc_base_t $base;
    /** @var list<lv_point_precise_t> three points */
    public array $p = [];
    public lv_color_t $color;
    public int $opa = 0;
    public lv_grad_dsc_t $grad;
}

/**
 * lv_draw_image_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_image_dsc_t
{
    public lv_draw_dsc_base_t $base;
    /** A draw buffer (its pointer), a file path LVGL opens through its file system ("A:/abs/path"), or null. A path is kept as an interned copy until the request ends, since LVGL reads it from the draw task after the call returns. */
    public lv_draw_buf_t|lv_layer_t|string|null $src = null;
    public int $clip_radius = 0;
    public int $rotation = 0;
    public int $scale_x = 0;
    public int $scale_y = 0;
    public int $skew_x = 0;
    public int $skew_y = 0;
    public lv_point_t $pivot;
    public lv_color_t $recolor;
    public int $recolor_opa = 0;
    public int $opa = 0;
    public int $blend_mode = 0;
    public int $antialias = 0;
    public int $tile = 0;
    public lv_area_t $image_area;
    /** An A8 or L8 image that lv_draw_layer() masks the layer with, centered on it: an lv_draw_buf_t (its pointer) or null. */
    public ?lv_draw_buf_t $bitmap_mask_src = null;
}

/**
 * lv_draw_label_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call. hint is LVGL's and is not read.
 */
final class lv_draw_label_dsc_t
{
    public lv_draw_dsc_base_t $base;
    /** The text, read as LVGL reads it: with $text_local 1, lv_draw_label() copies it into the draw task; with $text_local 0, LVGL keeps the pointer and reads it after the call returns, so it is handed over as an interned copy that lives until the request ends. */
    public ?string $text = null;
    public lv_point_t $text_size;
    public ?lv_font_t $font = null;
    public lv_color_t $color;
    public int $line_space = 0;
    public int $letter_space = 0;
    public int $ofs_x = 0;
    public int $ofs_y = 0;
    public int $rotation = 0;
    public int $sel_start = 0;
    public int $sel_end = 0;
    public lv_color_t $sel_color;
    public lv_color_t $sel_bg_color;
    public int $text_length = 0;
    public int $align = 0;
    public int $bidi_dir = 0;
    public int $opa = 0;
    public int $outline_stroke_opa = 0;
    public int $decor = 0;
    public int $flag = 0;
    public int $text_local = 0;
    public int $text_static = 0;
    public int $has_bided = 0;
    public lv_color_t $outline_stroke_color;
    public int $outline_stroke_width = 0;
}

/**
 * lv_draw_mask_rect_dsc_t. The init call fills every property; a draw call copies them into a C struct made by the same init call.
 */
final class lv_draw_mask_rect_dsc_t
{
    public lv_draw_dsc_base_t $base;
    public lv_area_t $area;
    public int $radius = 0;
}

/** The C call initializes a caller's lv_layer_t: $layer receives a new handle owning that struct. */
function lv_layer_init(?lv_layer_t &$layer): void {}

function lv_layer_reset(lv_layer_t $layer): void {}

function lv_draw_layer_create(lv_layer_t $parent_layer, int $color_format, lv_area_t $area): ?lv_layer_t {}

function lv_draw_layer_delete(lv_layer_t $layer): void {}

function lv_draw_dispatch(): void {}

function lv_draw_wait_for_finish(): void {}

function lv_draw_rect_dsc_init(lv_draw_rect_dsc_t $dsc): void {}

function lv_draw_rect(lv_layer_t $layer, lv_draw_rect_dsc_t $dsc, lv_area_t $coords): void {}

function lv_draw_fill_dsc_init(lv_draw_fill_dsc_t $dsc): void {}

function lv_draw_fill(lv_layer_t $layer, lv_draw_fill_dsc_t $dsc, lv_area_t $coords): void {}

function lv_draw_border_dsc_init(lv_draw_border_dsc_t $dsc): void {}

function lv_draw_border(lv_layer_t $layer, lv_draw_border_dsc_t $dsc, lv_area_t $coords): void {}

function lv_draw_box_shadow_dsc_init(lv_draw_box_shadow_dsc_t $dsc): void {}

function lv_draw_box_shadow(lv_layer_t $layer, lv_draw_box_shadow_dsc_t $dsc, lv_area_t $coords): void {}

function lv_draw_line_dsc_init(lv_draw_line_dsc_t $dsc): void {}

function lv_draw_line(lv_layer_t $layer, lv_draw_line_dsc_t $dsc): void {}

function lv_draw_arc_dsc_init(lv_draw_arc_dsc_t $dsc): void {}

function lv_draw_arc(lv_layer_t $layer, lv_draw_arc_dsc_t $dsc): void {}

function lv_draw_arc_get_area(int $x, int $y, int $radius, float $start_angle, float $end_angle, int $w, bool $rounded, lv_area_t $area): void {}

function lv_draw_triangle_dsc_init(lv_draw_triangle_dsc_t $draw_dsc): void {}

function lv_draw_triangle(lv_layer_t $layer, lv_draw_triangle_dsc_t $draw_dsc): void {}

/**
 * lv_image_header_t. lv_image_decoder_get_info() fills every property.
 */
final class lv_image_header_t
{
    public int $cf = 0;
    public int $flags = 0;
    public int $w = 0;
    public int $h = 0;
    public int $stride = 0;
}

/** $src is a draw buffer (its pointer) or a file path LVGL opens through its file system. */
function lv_image_decoder_get_info(lv_draw_buf_t|string $src, lv_image_header_t $header): int {}

/**
 * An lv_image_decoder_dsc_t, a decoding session: storage the PHP object owns, which lv_image_decoder_open() fills and lv_image_decoder_close() ends.
 */
final class lv_image_decoder_dsc_t
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * $dsc receives a new session. $src is a draw buffer (its pointer) or a file path LVGL opens through its file system, kept as an interned copy until the request ends, since the session holds it. $args is NULL: LVGL's default parameters, as lv_image_decoder_args_t is not bound.
 */
function lv_image_decoder_open(?lv_image_decoder_dsc_t &$dsc, lv_draw_buf_t|string $src, null $args): int {}

function lv_image_decoder_close(?lv_image_decoder_dsc_t $dsc): void {}

function lv_draw_image_dsc_init(lv_draw_image_dsc_t $dsc): void {}

function lv_draw_image(lv_layer_t $layer, lv_draw_image_dsc_t $dsc, lv_area_t $coords): void {}

/** Draws a layer made by lv_draw_layer_create() onto its parent; $dsc->src is not read. */
function lv_draw_layer(lv_layer_t $layer, lv_draw_image_dsc_t $dsc, lv_area_t $coords): void {}

function lv_draw_label_dsc_init(lv_draw_label_dsc_t $dsc): void {}

function lv_draw_label(lv_layer_t $layer, lv_draw_label_dsc_t $dsc, lv_area_t $coords): void {}

function lv_draw_mask_rect_dsc_init(lv_draw_mask_rect_dsc_t $dsc): void {}

function lv_draw_mask_rect(lv_layer_t $layer, lv_draw_mask_rect_dsc_t $dsc): void {}

/** The buffers are addresses, trusted to hold what the conversion reads and writes. */
function lv_draw_i1_to_argb8888(int $buf_i1, int $buf_argb8888, int $width, int $height, int $buf_i1_stride, int $buf_argb8888_stride, int $index0_color, int $index1_color): void {}

function lv_draw_rgb565_swap(int $buf, int $buf_size_px): void {}

function lv_draw_i1_invert(int $buf, int $buf_size): void {}

function lv_draw_i1_convert_to_vtiled(int $buf, int $buf_size, int $width, int $height, int $out_buf, int $out_buf_size, bool $bit_order_lsb): void {}

function lv_draw_rotate(int $src, int $dest, int $src_width, int $src_height, int $src_stride, int $dest_stride, int $rotation, int $color_format): void {}
