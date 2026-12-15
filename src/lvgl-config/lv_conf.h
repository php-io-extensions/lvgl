/*
 * The LVGL 9.6.0 configuration this extension builds. LVGL reads it through LV_CONF_INCLUDE_SIMPLE;
 * every option not set here keeps lv_conf_internal.h's default. Only the parts the extension binds are
 * built: the core, displays, the software renderer with LVGL's internal ThorVG for vector graphics, draw
 * buffers, images, the canvas widget, and fonts opened from files by LVGL's FreeType and TinyTTF loaders.
 */
#ifndef LV_CONF_H
#define LV_CONF_H

/* XRGB8888 for a new display; each display sets its own format with lv_display_set_color_format. */
#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_XRGB8888

/* The C library's allocator and string functions, so LVGL's memory is ordinary process memory. */
#define LV_USE_STDLIB_MALLOC LV_STDLIB_CLIB
#define LV_USE_STDLIB_STRING LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_CLIB

/* No OS layer: the PHP thread that calls LVGL is the only thread that runs it. */
#define LV_USE_OS LV_OS_NONE

/* LVGL's state comes from lv_global_default(), which the extension supplies: one lv_global_t for each PHP
 * thread, kept in the module globals (src/global.c). Each thread under ZTS then has an LVGL of its own. */
#define LV_ENABLE_GLOBAL_CUSTOM 1

/* The software renderer with rounded corners, shadows, arcs, masks and radial and conic gradients. */
#define LV_USE_DRAW_SW 1
#define LV_DRAW_SW_COMPLEX 1
#define LV_USE_DRAW_SW_COMPLEX_GRADIENTS 1

/* LVGL's NEON blending on 32-bit ARM, where the compiler was told the processor has NEON (-mfpu=neon):
 * the RGB565 and RGB888 blends and the indexed premultiply, about a quarter faster on a Cortex-A7.
 * 64-bit ARM keeps the plain C, which its compilers already vectorise. */
#if defined(__arm__) && defined(__ARM_NEON)
#define LV_USE_DRAW_SW_ASM LV_DRAW_SW_ASM_NEON
#endif

/* Up to eight stops in a gradient (LVGL defaults to two). */
#define LV_GRADIENT_MAX_STOPS 16

/* Vector graphics: lv_draw_vector through LVGL's internal copy of ThorVG, which needs the 3x3 matrix
 * API, which needs floating point (lv_value_precise_t is float). */
#define LV_USE_FLOAT 1
#define LV_USE_MATRIX 1
#define LV_USE_VECTOR_GRAPHIC 1
#define LV_USE_THORVG 1
#define LV_USE_THORVG_INTERNAL 1

#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_DEFAULT &lv_font_montserrat_14

/* Fonts from files, by LVGL's two loaders. FreeType: the system's FreeType, found by pkg-config, which
 * lv_init() starts and lv_deinit() stops; LVGL's own file access for it (LV_FREETYPE_USE_LVGL_PORT) stays
 * off, so FreeType opens its files itself and no FreeType function is replaced. TinyTTF: LVGL's copy of
 * stb_truetype, compiled static into lv_tiny_ttf.c, reading a file through the POSIX file system or a font
 * held in memory. */
#define LV_USE_FREETYPE 1
#define LV_USE_TINY_TTF 1
#define LV_TINY_TTF_FILE_SUPPORT 1

#define LV_USE_THEME_DEFAULT 0
#define LV_USE_THEME_SIMPLE 0
#define LV_USE_THEME_MONO 0
#define LV_USE_FLEX 0
#define LV_USE_GRID 0
#define LV_USE_OBSERVER 0
#define LV_USE_LOG 0

/* Image files: the POSIX file system as drive 'A', so "A:/abs/path" opens /abs/path, and the libpng and
 * libjpeg-turbo decoders, which open a file through it and decode the whole image at once. */
#define LV_USE_FS_POSIX 1
#define LV_FS_POSIX_LETTER 'A'
#define LV_USE_LIBPNG 1
#define LV_USE_LIBJPEG_TURBO 1

#define LV_USE_IMAGE 1
#define LV_USE_CANVAS 1
#define LV_USE_ANIMIMG 0
#define LV_USE_ARC 0
#define LV_USE_ARCLABEL 0
#define LV_USE_BAR 0
#define LV_USE_BUTTON 0
#define LV_USE_BUTTONMATRIX 0
#define LV_USE_CALENDAR 0
#define LV_USE_CHART 0
#define LV_USE_CHECKBOX 0
#define LV_USE_DROPDOWN 0
#define LV_USE_IMAGEBUTTON 0
#define LV_USE_KEYBOARD 0
#define LV_USE_LABEL 0
#define LV_USE_LED 0
#define LV_USE_LINE 0
#define LV_USE_LIST 0
#define LV_USE_MENU 0
#define LV_USE_MSGBOX 0
#define LV_USE_ROLLER 0
#define LV_USE_SCALE 0
#define LV_USE_SLIDER 0
#define LV_USE_SPAN 0
#define LV_USE_SPINBOX 0
#define LV_USE_SPINNER 0
#define LV_USE_SWITCH 0
#define LV_USE_TEXTAREA 0
#define LV_USE_TABLE 0
#define LV_USE_TABVIEW 0
#define LV_USE_TILEVIEW 0
#define LV_USE_WIN 0
#define LV_USE_CALENDAR_HEADER_ARROW 0
#define LV_USE_CALENDAR_HEADER_DROPDOWN 0

#define LV_BUILD_EXAMPLES 0
#define LV_BUILD_DEMOS 0

#endif
