<?php

declare(strict_types=1);

require_once __DIR__.'/../scripts/support.php';

it('counts the functions a header declares, across lines, sorted, once each, not inline, not in comments or macros', function (): void {
    $header = "void lv_display_delete(lv_display_t * disp);\n"
        ."lv_display_t * lv_display_create(int32_t hor_res,\n                                int32_t ver_res);\n"
        ."/* void lv_commented_out(void); */\n"
        ."#define LV_X(a) lv_macro(a);\n"
        ."static inline int32_t lv_inline(void) { return 0; }\n"
        ."typedef void (*lv_display_flush_cb_t)(lv_display_t * disp);\n";

    expect(support_counted(['display/lv_display.h' => $header]))
        ->toBe(['display/lv_display.h' => ['lv_display_create', 'lv_display_delete']]);
});

it('measures the headers this extension binds from, under the vendored include directory', function (): void {
    $headers = support_headers(dirname(__DIR__).'/lib/lvgl/include/lvgl');

    expect($headers)->toHaveKeys(['display/lv_display.h', 'draw/lv_draw_vector.h', 'widgets/lv_canvas.h', 'core/lv_matrix.h'])
        ->not->toHaveKey('widgets/lv_button.h');
});

it('reads the top-level functions of a stub, not class methods', function (): void {
    $stub = "<?php\nfunction lv_init(): void {}\nfinal class lv_obj_t { public function pointer(): int {} }\nfunction lv_deinit(): void {}\n";

    expect(support_functions($stub))->toBe(['lv_init', 'lv_deinit']);
});

it('renders one line per function and lists the bindings outside the measured headers', function (): void {
    $md = support_render(['core/lv_init.h' => ['lv_deinit', 'lv_init']], ['lv_init' => true, 'lv_obj_create' => true], 'LVGL 9.6.0', '2026-11-30');

    expect($md)->toContain('- [x] `lv_init`')
        ->toContain('- [ ] `lv_deinit`')
        ->toContain('## core/lv_init.h (1 / 2)')
        ->toContain('LVGL 9.6.0 — 1 / 2 members bound (50.0%) — 2026-11-30')
        ->toContain('- `lv_obj_create`');
});

it('computes the badge from the counts', function (): void {
    expect(support_badge('LVGL API', 19, 700))
        ->toBe('[![LVGL API](https://img.shields.io/badge/LVGL_API-2.7%25_%2819%2F700%29-blue?style=flat-square)](SUPPORT.md)');
});

it('compares a support list without its date', function (): void {
    expect(support_same("LVGL 9.6.0 — 2 / 4 members bound (50.0%) — 2026-11-05\n", "LVGL 9.6.0 — 2 / 4 members bound (50.0%) — 2026-11-09\n"))->toBeTrue();
});
