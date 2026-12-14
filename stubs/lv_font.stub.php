<?php

/** @generate-class-entries */

/**
 * An lv_font_t: a font a loader made (lv_freetype_font_create(), lv_freetype_font_create_with_info(),
 * the lv_tiny_ttf_create_* calls), which lv_freetype_font_delete() or lv_tiny_ttf_destroy() releases, or a
 * font LVGL holds (lv_font_get_default(), a label descriptor's font after its init call). One PHP object per
 * native pointer.
 */
final class lv_font_t
{
    /** The struct's line_height: the height where any text of the font fits; 0 for a handle holding NULL. */
    public readonly int $line_height;

    /** The struct's base_line: the base line, measured from the bottom of line_height; 0 for a handle holding NULL. */
    public readonly int $base_line;

    /** The struct's cap_height; 0 for a handle holding NULL. */
    public readonly int $cap_height;

    /** The struct's x_height; 0 for a handle holding NULL. */
    public readonly int $x_height;

    /** The struct's underline_position: from the base line to the top of the underline, below it when negative; 0 for a handle holding NULL. */
    public readonly int $underline_position;

    /** The struct's underline_thickness; 0 for a handle holding NULL. */
    public readonly int $underline_thickness;

    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/**
 * lv_font_info_t: what lv_freetype_font_create_with_info() reads. lv_freetype_init_font_info() fills every
 * property; class_p is LVGL's and is not read. $name is read while the call runs: FreeType keeps a copy.
 */
final class lv_font_info_t
{
    public ?string $name = null;
    public int $size = 0;
    public int $render_mode = 0;
    public int $style = 0;
    public int $weight = 0;
    public int $kerning = 0;
}

function lv_font_get_glyph_width(lv_font_t $font, int $letter, int $letter_next): int {}

function lv_font_get_line_height(lv_font_t $font): int {}

function lv_font_set_kerning(lv_font_t $font, int $kerning): void {}

function lv_font_get_default(): ?lv_font_t {}

/** lv_init() starts FreeType itself; a second start answers LV_RESULT_INVALID. */
function lv_freetype_init(int $max_glyph_cnt): int {}

function lv_freetype_uninit(): void {}

function lv_freetype_init_font_info(lv_font_info_t $font_info): void {}

function lv_freetype_font_create_with_info(lv_font_info_t $font_info): ?lv_font_t {}

/** $pathname is a file path FreeType opens itself, not through LVGL's file system. */
function lv_freetype_font_create(string $pathname, int $render_mode, int $size, int $style): ?lv_font_t {}

function lv_freetype_font_delete(?lv_font_t $font): void {}

function lv_freetype_outline_get_scale(lv_font_t $font): int {}

function lv_freetype_is_outline_font(lv_font_t $font): bool {}

/** $path is opened through LVGL's file system ("A:/abs/path") while the call runs. */
function lv_tiny_ttf_create_file(string $path, int $font_size): ?lv_font_t {}

/** $path is opened through LVGL's file system ("A:/abs/path") while the call runs. */
function lv_tiny_ttf_create_file_ex(string $path, int $font_size, int $kerning, int $cache_size): ?lv_font_t {}

/** $data is an address, trusted to hold $data_size bytes of the font for as long as the font is used. */
function lv_tiny_ttf_create_data(int $data, int $data_size, int $font_size): ?lv_font_t {}

/** $data is an address, trusted to hold $data_size bytes of the font for as long as the font is used. */
function lv_tiny_ttf_create_data_ex(int $data, int $data_size, int $font_size, int $kerning, int $cache_size): ?lv_font_t {}

function lv_tiny_ttf_set_size(lv_font_t $font, int $font_size): void {}

function lv_tiny_ttf_destroy(?lv_font_t $font): void {}

/** The C call writes the size into $size_res. $text is read while the call runs. */
function lv_text_get_size(lv_point_t $size_res, string $text, ?lv_font_t $font, int $letter_space, int $line_space, int $max_width, int $flag): void {}
