<?php

declare(strict_types=1);

/*
 * Each fixture is 32 x 32 in four flat 16 x 16 quarters. opaque.png: red, green, blue, white.
 * alpha.png: opaque red, half-clear green, half-clear blue, fully clear. opaque.jpg: opaque.png as a JPEG.
 */

beforeEach(function (): void {
    lv_display_create(64, 64);
});

function imageFile(string $file): string
{
    return 'A:'.__DIR__."/fixtures/{$file}";
}

it('reads an image file\'s header through the POSIX file system, with libpng and libjpeg-turbo', function (): void {
    $png = new lv_image_header_t();
    $jpg = new lv_image_header_t();

    expect(lv_image_decoder_get_info(imageFile('alpha.png'), $png))->toBe(LV_RESULT_OK)
        ->and([$png->w, $png->h, $png->cf])->toBe([32, 32, LV_COLOR_FORMAT_ARGB8888])
        ->and(lv_image_decoder_get_info(imageFile('opaque.jpg'), $jpg))->toBe(LV_RESULT_OK)
        ->and([$jpg->w, $jpg->h, $jpg->cf])->toBe([32, 32, LV_COLOR_FORMAT_RGB888])
        ->and(lv_image_decoder_get_info(imageFile('missing.png'), new lv_image_header_t()))->toBe(LV_RESULT_INVALID);
});

it('opens a decoding session on a whole file and refuses one cut short', function (): void {
    $cut = sys_get_temp_dir().'/lvgl-cut-'.getmypid().'.png';
    file_put_contents($cut, substr(file_get_contents(__DIR__.'/fixtures/alpha.png'), 0, 60));

    try {
        $whole = null;
        $broken = null;

        expect(lv_image_decoder_open($whole, imageFile('alpha.png'), null))->toBe(LV_RESULT_OK)
            ->and($whole)->toBeInstanceOf(lv_image_decoder_dsc_t::class)
            ->and(lv_image_decoder_open($broken, "A:{$cut}", null))->toBe(LV_RESULT_INVALID);

        lv_image_decoder_close($whole);
        lv_image_decoder_close($broken);
    } finally {
        unlink($cut);
    }
});

it('draws a PNG and a JPEG from their paths', function (): void {
    [$canvas, $buffer] = canvas(64, 32);
    lv_draw_buf_clear($buffer, null);
    $png = new lv_draw_image_dsc_t();
    lv_draw_image_dsc_init($png);
    $png->src = imageFile('alpha.png');
    $jpg = new lv_draw_image_dsc_t();
    lv_draw_image_dsc_init($jpg);
    $jpg->src = imageFile('opaque.jpg');

    drawOn($canvas, static function (lv_layer_t $l) use ($png, $jpg): void {
        lv_draw_image($l, $png, area(0, 0, 31, 31));
        lv_draw_image($l, $jpg, area(32, 0, 63, 31));
    });

    expect(pixel($buffer, 8, 8))->toBe([255, 0, 0, 255])
        ->and(pixel($buffer, 24, 8)[3])->toBeGreaterThanOrEqual(127)->toBeLessThanOrEqual(128)
        ->and(pixel($buffer, 24, 24)[3])->toBe(0)
        ->and(array_map(fn (int $c, int $want) => abs($c - $want) <= 2, pixel($buffer, 40, 24), [0, 0, 255, 255]))
        ->toBe([true, true, true, true]);
});
