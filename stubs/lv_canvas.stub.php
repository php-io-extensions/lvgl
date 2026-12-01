<?php

/** @generate-class-entries */

function lv_canvas_create(?lv_obj_t $parent): ?lv_obj_t {}

/** $buf is an address, trusted to hold the canvas's pixels while the canvas uses it. */
function lv_canvas_set_buffer(lv_obj_t $obj, int $buf, int $w, int $h, int $cf): void {}

function lv_canvas_set_draw_buf(lv_obj_t $obj, lv_draw_buf_t $draw_buf): void {}

function lv_canvas_set_px(lv_obj_t $obj, int $x, int $y, lv_color_t $color, int $opa): void {}

function lv_canvas_set_palette(lv_obj_t $obj, int $index, lv_color32_t $color): void {}

function lv_canvas_get_draw_buf(lv_obj_t $obj): ?lv_draw_buf_t {}

function lv_canvas_get_px(lv_obj_t $obj, int $x, int $y): lv_color32_t {}

/** The address of the canvas's pixels, or 0. */
function lv_canvas_get_buf(lv_obj_t $obj): int {}

function lv_canvas_copy_buf(lv_obj_t $obj, ?lv_area_t $canvas_area, lv_draw_buf_t $src_buf, ?lv_area_t $src_area): void {}

function lv_canvas_fill_bg(lv_obj_t $obj, lv_color_t $color, int $opa): void {}

/** The C call initializes a caller's lv_layer_t over the canvas: $layer receives a new handle owning it. */
function lv_canvas_init_layer(lv_obj_t $obj, ?lv_layer_t &$layer): void {}

function lv_canvas_finish_layer(lv_obj_t $canvas, lv_layer_t $layer): void {}

function lv_canvas_buf_size(int $w, int $h, int $bpp, int $stride): int {}
