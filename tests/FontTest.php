<?php

declare(strict_types=1);

/*
 * LVGL's own tests of its FreeType and TinyTTF loaders (tests/src/test_cases/libs/test_freetype.c and
 * test_tiny_ttf.c at v9.6.0), on a system font each CI image installs: Arial on macOS, DejaVu Sans on Linux.
 * Where LVGL compares a label widget's screenshot, the same text is drawn with lv_draw_label() on a canvas and
 * its ink is read back, since the widgets are not bound.
 */

function systemFont(): string
{
    return PHP_OS_FAMILY === 'Darwin'
        ? '/System/Library/Fonts/Supplemental/Arial.ttf'
        : '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf';
}

/** A FreeType font made from an lv_font_info_t, as LVGL's kerning tests make theirs. */
function freetypeFont(int $size, int $kerning): ?lv_font_t
{
    $info = new lv_font_info_t();
    lv_freetype_init_font_info($info);
    $info->name = systemFont();
    $info->size = $size;
    $info->render_mode = LV_FREETYPE_FONT_RENDER_MODE_BITMAP;
    $info->style = LV_FREETYPE_FONT_STYLE_NORMAL;
    $info->kerning = $kerning;

    return lv_freetype_font_create_with_info($info);
}

/** A label descriptor drawing $text in white with $font, its text copied into the draw task. */
function labelDsc(string $text, lv_font_t $font): lv_draw_label_dsc_t
{
    $dsc = new lv_draw_label_dsc_t();
    lv_draw_label_dsc_init($dsc);
    $dsc->text = $text;
    $dsc->text_local = 1;
    $dsc->font = $font;
    $dsc->color = lv_color_hex(0xFFFFFF);

    return $dsc;
}

/**
 * Draws the label on a canvas of $w x $h and counts the pixels it inked inside $box and outside it, read
 * through the canvas.
 *
 * @return array{inside: int, outside: int}
 */
function labelInk(lv_draw_label_dsc_t $dsc, lv_area_t $box, int $w, int $h): array
{
    [$canvas] = canvas($w, $h);
    drawOn($canvas, static fn (lv_layer_t $l) => lv_draw_label($l, $dsc, $box));
    $ink = ['inside' => 0, 'outside' => 0];

    for ($y = 0; $y < $h; $y++) {
        for ($x = 0; $x < $w; $x++) {
            if (lv_canvas_get_px($canvas, $x, $y)->red !== 0) {
                $inside = $x >= $box->x1 && $x <= $box->x2 && $y >= $box->y1 && $y <= $box->y2;
                $ink[$inside ? 'inside' : 'outside']++;
            }
        }
    }

    return $ink;
}

beforeEach(function (): void {
    lv_display_create(320, 96);
});

it('makes FreeType fonts in both render modes and every style, and refuses a missing path, an empty path and size 0', function (): void {
    foreach ([LV_FREETYPE_FONT_RENDER_MODE_BITMAP, LV_FREETYPE_FONT_RENDER_MODE_OUTLINE] as $mode) {
        $italic = lv_freetype_font_create(systemFont(), $mode, 24, LV_FREETYPE_FONT_STYLE_ITALIC);
        $normal = lv_freetype_font_create(systemFont(), $mode, 24, LV_FREETYPE_FONT_STYLE_NORMAL);
        $small = lv_freetype_font_create(systemFont(), $mode, 12, LV_FREETYPE_FONT_STYLE_NORMAL);
        $bold = lv_freetype_font_create(systemFont(), $mode, 24, LV_FREETYPE_FONT_STYLE_BOLD);

        expect($italic)->toBeInstanceOf(lv_font_t::class)
            ->and($normal)->toBeInstanceOf(lv_font_t::class)
            ->and($bold)->toBeInstanceOf(lv_font_t::class)
            ->and(lv_freetype_is_outline_font($normal))->toBe($mode === LV_FREETYPE_FONT_RENDER_MODE_OUTLINE)
            ->and($small->line_height)->toBeLessThan($normal->line_height)
            ->and($normal->line_height)->toBe(lv_font_get_line_height($normal))
            ->and(lv_freetype_font_create('ERROR_PATH', $mode, 24, LV_FREETYPE_FONT_STYLE_NORMAL))->toBeNull()
            ->and(lv_freetype_font_create('', $mode, 24, LV_FREETYPE_FONT_STYLE_NORMAL))->toBeNull()
            ->and(lv_freetype_font_create(systemFont(), $mode, 0, LV_FREETYPE_FONT_STYLE_NORMAL))->toBeNull();

        foreach ([$italic, $normal, $small, $bold] as $font) {
            lv_freetype_font_delete($font);
            expect($font->pointer())->toBe(0);
        }
    }
});

it('reads FreeType kerning as glyph widths, at every size LVGL tests', function (): void {
    $kerning = freetypeFont(32, LV_FONT_KERNING_NORMAL);
    $none = freetypeFont(32, LV_FONT_KERNING_NONE);

    expect(lv_font_get_glyph_width($kerning, ord('A'), ord('V')))->toBeGreaterThan(0)
        ->and(lv_font_get_glyph_width($none, ord('A'), ord('V')))->toBeGreaterThan(0)
        ->and(lv_font_get_glyph_width($kerning, ord('A'), ord('V')))->toBeLessThan(lv_font_get_glyph_width($none, ord('A'), ord('V')));

    lv_freetype_font_delete($kerning);
    lv_freetype_font_delete($none);

    foreach ([16, 24, 32, 48, 64] as $size) {
        $font = freetypeFont($size, LV_FONT_KERNING_NORMAL);

        expect(lv_font_get_glyph_width($font, ord('V'), ord('A')))->toBeGreaterThan(0)
            ->and(lv_font_get_glyph_width($font, ord('A'), ord('V')))->toBeGreaterThan(0)
            ->and(lv_font_get_glyph_width($font, ord('T'), ord('o')))->toBeGreaterThan(0)
            ->and(lv_font_get_glyph_width($font, ord('W'), ord('A')))->toBeGreaterThan(0);

        lv_freetype_font_delete($font);
    }
});

it('makes TinyTTF fonts from a file through the POSIX file system, kerned unless told not to', function (): void {
    $normal = lv_tiny_ttf_create_file('A:'.systemFont(), 60);
    $none = lv_tiny_ttf_create_file('A:'.systemFont(), 60);
    lv_font_set_kerning($none, LV_FONT_KERNING_NONE);
    $kerned = new lv_point_t();
    $plain = new lv_point_t();
    lv_text_get_size($kerned, 'AVATAR Ta Vo', $normal, 0, 0, 10000, LV_TEXT_FLAG_EXPAND);
    lv_text_get_size($plain, 'AVATAR Ta Vo', $none, 0, 0, 10000, LV_TEXT_FLAG_EXPAND);

    expect($normal)->toBeInstanceOf(lv_font_t::class)
        ->and($kerned->x)->toBeLessThan($plain->x)
        ->and($kerned->y)->toBe($normal->line_height)
        ->and(lv_tiny_ttf_create_file('A:/no/such/font.ttf', 60))->toBeNull();

    lv_tiny_ttf_set_size($normal, 30);

    expect($normal->line_height)->toBeLessThan($none->line_height);

    lv_tiny_ttf_destroy($normal);
    lv_tiny_ttf_destroy($none);
    expect($normal->pointer())->toBe(0);
});

it('makes TinyTTF fonts from a font held in memory, with and without a glyph cache', function (): void {
    if (! extension_loaded('posi')) {
        test()->markTestSkipped('the font bytes are put at an address with ext-posi, which is not loaded');
    }

    $bytes = file_get_contents(systemFont());
    $address = posi_mem_alloc(strlen($bytes));
    posi_mem_write($address, $bytes);

    try {
        foreach ([0, 1] as $cache_size) {
            $font = lv_tiny_ttf_create_data_ex($address, strlen($bytes), 30, LV_FONT_KERNING_NORMAL, $cache_size);

            expect($font)->toBeInstanceOf(lv_font_t::class)
                ->and(lv_font_get_glyph_width($font, ord('A'), 0))->toBeGreaterThan(0);

            lv_tiny_ttf_destroy($font);
        }

        $font = lv_tiny_ttf_create_data($address, strlen($bytes), 30);
        $ink = labelInk(labelDsc('Hello world', $font), area(4, 4, 315, 4 + $font->line_height - 1), 320, 96);

        expect($ink['inside'])->toBeGreaterThan(0)
            ->and($ink['outside'])->toBe(0);

        lv_tiny_ttf_destroy($font);
    } finally {
        posi_mem_free($address);
    }
});

it('draws a label in a FreeType font and a TinyTTF font inside its box, whether LVGL copies the text or keeps it', function (): void {
    $freetype = lv_freetype_font_create(systemFont(), LV_FREETYPE_FONT_RENDER_MODE_BITMAP, 30, LV_FREETYPE_FONT_STYLE_NORMAL);
    $tiny = lv_tiny_ttf_create_file('A:'.systemFont(), 30);

    foreach ([$freetype, $tiny] as $font) {
        $size = new lv_point_t();
        lv_text_get_size($size, 'Hamburgefonstiv', $font, 0, 0, 10000, LV_TEXT_FLAG_EXPAND);
        $box = area(8, 8, 8 + $size->x - 1, 8 + $size->y - 1);
        $copied = labelDsc('Hamburgefonstiv', $font);
        $kept = labelDsc('Hamburgefonstiv', $font);
        $kept->text_local = 0;
        $copied_ink = labelInk($copied, $box, 320, 96);

        expect($copied_ink['inside'])->toBeGreaterThan(0)
            ->and($copied_ink['outside'])->toBe(0)
            ->and(labelInk($kept, $box, 320, 96))->toBe($copied_ink);
    }

    lv_freetype_font_delete($freetype);
    lv_tiny_ttf_destroy($tiny);
});

it('starts a label descriptor with LVGL\'s default font, the same handle lv_font_get_default() answers', function (): void {
    $dsc = new lv_draw_label_dsc_t();
    lv_draw_label_dsc_init($dsc);

    expect($dsc->font)->toBe(lv_font_get_default())
        ->and($dsc->font->line_height)->toBe(lv_font_get_line_height($dsc->font))
        ->and($dsc->text)->toBeNull()
        ->and($dsc->opa)->toBe(LV_OPA_COVER)
        ->and($dsc->sel_start)->toBe(LV_DRAW_LABEL_NO_TXT_SEL)
        ->and(lv_freetype_init(LV_FREETYPE_CACHE_FT_GLYPH_CNT))->toBe(LV_RESULT_INVALID);
});
