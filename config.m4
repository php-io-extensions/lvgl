PHP_ARG_ENABLE([lvgl],
  [whether to enable lvgl support],
  [AS_HELP_STRING([--enable-lvgl], [Enable the LVGL 9.6.0 bindings])],
  [no])

PHP_ARG_ENABLE([lvgl-probes],
  [whether to build the lvgl probe switch],
  [AS_HELP_STRING([--enable-lvgl-probes],
    [Build the PHPLV_PROBE_OFF switch that tests/Probes drives: env PHPLV_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_LVGL" != "no"; then
  PHP_REQUIRE_CXX()

  if test "$PHP_LVGL_PROBES" != "no"; then
    AC_DEFINE([PHPLV_PROBES], [1], [Kept refusal sites can be turned off through env PHPLV_PROBE_OFF])
  fi

  dnl LVGL's libpng and libjpeg-turbo decoders use the system's libpng and libjpeg. 1.6.0 is the
  dnl libpng that has png_image_begin_read_from_memory, which lv_libpng.c calls. Its FreeType font
  dnl loader uses the system's FreeType.
  PKG_CHECK_MODULES([LVGL_DEPS], [libpng >= 1.6.0 libjpeg freetype2])

  dnl The binding's own C, built with warnings.
  LVGL_GLUE="src/lvgl.c src/runtime.c src/global.c src/core.c src/display.c src/area.c src/color.c src/draw.c src/draw_dsc.c src/draw_buf.c src/canvas.c src/vector.c src/font.c"

  dnl LVGL 9.6.0's C: every source outside the GPU renderers and the drivers; LVGL compiles out
  dnl what src/lvgl-config/lv_conf.h turns off. lib/lvgl is never edited.
  LVGL_C=" \
    lib/lvgl/src/core/lv_group.c \
    lib/lvgl/src/core/lv_obj.c \
    lib/lvgl/src/core/lv_obj_class.c \
    lib/lvgl/src/core/lv_obj_draw.c \
    lib/lvgl/src/core/lv_obj_event.c \
    lib/lvgl/src/core/lv_obj_id_builtin.c \
    lib/lvgl/src/core/lv_obj_pos.c \
    lib/lvgl/src/core/lv_obj_property.c \
    lib/lvgl/src/core/lv_obj_scroll.c \
    lib/lvgl/src/core/lv_obj_style.c \
    lib/lvgl/src/core/lv_obj_style_gen.c \
    lib/lvgl/src/core/lv_obj_tree.c \
    lib/lvgl/src/core/lv_observer.c \
    lib/lvgl/src/core/lv_refr.c \
    lib/lvgl/src/debugging/monkey/lv_monkey.c \
    lib/lvgl/src/debugging/profiler/lv_profiler_builtin.c \
    lib/lvgl/src/debugging/profiler/lv_profiler_builtin_posix.c \
    lib/lvgl/src/debugging/sysmon/lv_sysmon.c \
    lib/lvgl/src/debugging/test/lv_test_display.c \
    lib/lvgl/src/debugging/test/lv_test_display_egl.c \
    lib/lvgl/src/debugging/test/lv_test_fs.c \
    lib/lvgl/src/debugging/test/lv_test_helpers.c \
    lib/lvgl/src/debugging/test/lv_test_indev.c \
    lib/lvgl/src/debugging/test/lv_test_indev_gesture.c \
    lib/lvgl/src/debugging/test/lv_test_screenshot_compare.c \
    lib/lvgl/src/debugging/vg_lite_tvg/vg_lite_matrix.c \
    lib/lvgl/src/display/lv_display.c \
    lib/lvgl/src/draw/convert/helium/lv_draw_buf_convert_helium.c \
    lib/lvgl/src/draw/convert/lv_draw_buf_convert.c \
    lib/lvgl/src/draw/convert/neon/lv_draw_buf_convert_neon.c \
    lib/lvgl/src/draw/lv_draw.c \
    lib/lvgl/src/draw/lv_draw_3d.c \
    lib/lvgl/src/draw/lv_draw_arc.c \
    lib/lvgl/src/draw/lv_draw_blur.c \
    lib/lvgl/src/draw/lv_draw_buf.c \
    lib/lvgl/src/draw/lv_draw_image.c \
    lib/lvgl/src/draw/lv_draw_label.c \
    lib/lvgl/src/draw/lv_draw_line.c \
    lib/lvgl/src/draw/lv_draw_mask.c \
    lib/lvgl/src/draw/lv_draw_rect.c \
    lib/lvgl/src/draw/lv_draw_triangle.c \
    lib/lvgl/src/draw/lv_draw_utils.c \
    lib/lvgl/src/draw/lv_draw_vector.c \
    lib/lvgl/src/draw/snapshot/lv_snapshot.c \
    lib/lvgl/src/draw/sw/blend/arm2d/lv_blend_arm2d.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_a8.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_al88.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_argb8888_premultiplied.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_i1.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_l8.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_rgb565_swapped.c \
    lib/lvgl/src/draw/sw/blend/lv_draw_sw_blend_to_rgb888.c \
    lib/lvgl/src/draw/sw/blend/neon/lv_draw_sw_blend_neon_to_rgb565.c \
    lib/lvgl/src/draw/sw/blend/neon/lv_draw_sw_blend_neon_to_rgb888.c \
    lib/lvgl/src/draw/sw/blend/riscv_v/lv_draw_sw_blend_riscv_v_to_rgb888.c \
    lib/lvgl/src/draw/sw/blend/sve2/lv_draw_sw_blend_sve2_to_rgb888.c \
    lib/lvgl/src/draw/sw/lv_draw_sw.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_arc.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_blur.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_border.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_box_shadow.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_fill.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_grad.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_img.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_letter.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_line.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_mask.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_mask_rect.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_transform.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_triangle.c \
    lib/lvgl/src/draw/sw/lv_draw_sw_vector.c \
    lib/lvgl/src/font/binfont_loader/lv_binfont_loader.c \
    lib/lvgl/src/font/fmt_txt/lv_font_fmt_txt.c \
    lib/lvgl/src/font/font_manager/lv_font_manager.c \
    lib/lvgl/src/font/font_manager/lv_font_manager_recycle.c \
    lib/lvgl/src/font/freetype/lv_freetype.c \
    lib/lvgl/src/font/freetype/lv_freetype_glyph.c \
    lib/lvgl/src/font/freetype/lv_freetype_image.c \
    lib/lvgl/src/font/freetype/lv_freetype_outline.c \
    lib/lvgl/src/font/freetype/lv_ftsystem.c \
    lib/lvgl/src/font/imgfont/lv_imgfont.c \
    lib/lvgl/src/font/lv_font.c \
    lib/lvgl/src/font/lv_font_dejavu_16_persian_hebrew.c \
    lib/lvgl/src/font/lv_font_montserrat_10.c \
    lib/lvgl/src/font/lv_font_montserrat_12.c \
    lib/lvgl/src/font/lv_font_montserrat_14.c \
    lib/lvgl/src/font/lv_font_montserrat_14_aligned.c \
    lib/lvgl/src/font/lv_font_montserrat_16.c \
    lib/lvgl/src/font/lv_font_montserrat_18.c \
    lib/lvgl/src/font/lv_font_montserrat_20.c \
    lib/lvgl/src/font/lv_font_montserrat_22.c \
    lib/lvgl/src/font/lv_font_montserrat_24.c \
    lib/lvgl/src/font/lv_font_montserrat_26.c \
    lib/lvgl/src/font/lv_font_montserrat_28.c \
    lib/lvgl/src/font/lv_font_montserrat_28_compressed.c \
    lib/lvgl/src/font/lv_font_montserrat_30.c \
    lib/lvgl/src/font/lv_font_montserrat_32.c \
    lib/lvgl/src/font/lv_font_montserrat_34.c \
    lib/lvgl/src/font/lv_font_montserrat_36.c \
    lib/lvgl/src/font/lv_font_montserrat_38.c \
    lib/lvgl/src/font/lv_font_montserrat_40.c \
    lib/lvgl/src/font/lv_font_montserrat_42.c \
    lib/lvgl/src/font/lv_font_montserrat_44.c \
    lib/lvgl/src/font/lv_font_montserrat_46.c \
    lib/lvgl/src/font/lv_font_montserrat_48.c \
    lib/lvgl/src/font/lv_font_montserrat_8.c \
    lib/lvgl/src/font/lv_font_source_han_sans_sc_14_cjk.c \
    lib/lvgl/src/font/lv_font_source_han_sans_sc_16_cjk.c \
    lib/lvgl/src/font/lv_font_unscii_16.c \
    lib/lvgl/src/font/lv_font_unscii_8.c \
    lib/lvgl/src/font/tiny_ttf/lv_tiny_ttf.c \
    lib/lvgl/src/fs/lv_fs.c \
    lib/lvgl/src/fs/lv_fs_fatfs.c \
    lib/lvgl/src/fs/lv_fs_frogfs.c \
    lib/lvgl/src/fs/lv_fs_littlefs.c \
    lib/lvgl/src/fs/lv_fs_memfs.c \
    lib/lvgl/src/fs/lv_fs_posix.c \
    lib/lvgl/src/fs/lv_fs_stdio.c \
    lib/lvgl/src/fs/lv_fs_uefi.c \
    lib/lvgl/src/fs/lv_fs_win32.c \
    lib/lvgl/src/image/lv_bin_decoder.c \
    lib/lvgl/src/image/lv_bmp.c \
    lib/lvgl/src/image/lv_image_decoder.c \
    lib/lvgl/src/image/lv_libjpeg_turbo.c \
    lib/lvgl/src/image/lv_libpng.c \
    lib/lvgl/src/image/lv_libwebp.c \
    lib/lvgl/src/image/lv_lodepng.c \
    lib/lvgl/src/image/lv_tjpgd.c \
    lib/lvgl/src/image/svg/lv_svg.c \
    lib/lvgl/src/image/svg/lv_svg_decoder.c \
    lib/lvgl/src/image/svg/lv_svg_parser.c \
    lib/lvgl/src/image/svg/lv_svg_render.c \
    lib/lvgl/src/image/svg/lv_svg_token.c \
    lib/lvgl/src/indev/lv_gridnav.c \
    lib/lvgl/src/indev/lv_indev.c \
    lib/lvgl/src/indev/lv_indev_gesture.c \
    lib/lvgl/src/indev/lv_indev_scroll.c \
    lib/lvgl/src/layouts/flex/lv_flex.c \
    lib/lvgl/src/layouts/grid/lv_grid.c \
    lib/lvgl/src/layouts/lv_layout.c \
    lib/lvgl/src/libs/lz4/lz4.c \
    lib/lvgl/src/libs/rle/lv_rle.c \
    lib/lvgl/src/logging/lv_log.c \
    lib/lvgl/src/lv_init.c \
    lib/lvgl/src/misc/cache/class/lv_cache_lru_ll.c \
    lib/lvgl/src/misc/cache/class/lv_cache_lru_rb.c \
    lib/lvgl/src/misc/cache/class/lv_cache_sc_da.c \
    lib/lvgl/src/misc/cache/instance/lv_image_cache.c \
    lib/lvgl/src/misc/cache/instance/lv_image_header_cache.c \
    lib/lvgl/src/misc/cache/lv_cache.c \
    lib/lvgl/src/misc/cache/lv_cache_entry.c \
    lib/lvgl/src/misc/lv_anim.c \
    lib/lvgl/src/misc/lv_anim_timeline.c \
    lib/lvgl/src/misc/lv_area.c \
    lib/lvgl/src/misc/lv_array.c \
    lib/lvgl/src/misc/lv_async.c \
    lib/lvgl/src/misc/lv_bidi.c \
    lib/lvgl/src/misc/lv_bidi_common.c \
    lib/lvgl/src/misc/lv_circle_buf.c \
    lib/lvgl/src/misc/lv_color.c \
    lib/lvgl/src/misc/lv_color_op.c \
    lib/lvgl/src/misc/lv_event.c \
    lib/lvgl/src/misc/lv_grad.c \
    lib/lvgl/src/misc/lv_iter.c \
    lib/lvgl/src/misc/lv_ll.c \
    lib/lvgl/src/misc/lv_lru.c \
    lib/lvgl/src/misc/lv_math.c \
    lib/lvgl/src/misc/lv_matrix.c \
    lib/lvgl/src/misc/lv_palette.c \
    lib/lvgl/src/misc/lv_pending.c \
    lib/lvgl/src/misc/lv_rb.c \
    lib/lvgl/src/misc/lv_style.c \
    lib/lvgl/src/misc/lv_style_gen.c \
    lib/lvgl/src/misc/lv_templ.c \
    lib/lvgl/src/misc/lv_text.c \
    lib/lvgl/src/misc/lv_text_ap.c \
    lib/lvgl/src/misc/lv_timer.c \
    lib/lvgl/src/misc/lv_tree.c \
    lib/lvgl/src/misc/lv_utils.c \
    lib/lvgl/src/osal/lv_cmsis_rtos2.c \
    lib/lvgl/src/osal/lv_freertos.c \
    lib/lvgl/src/osal/lv_linux.c \
    lib/lvgl/src/osal/lv_mqx.c \
    lib/lvgl/src/osal/lv_os.c \
    lib/lvgl/src/osal/lv_os_none.c \
    lib/lvgl/src/osal/lv_pthread.c \
    lib/lvgl/src/osal/lv_rtthread.c \
    lib/lvgl/src/osal/lv_sdl2.c \
    lib/lvgl/src/osal/lv_windows.c \
    lib/lvgl/src/others/file_explorer/lv_file_explorer.c \
    lib/lvgl/src/others/fragment/lv_fragment.c \
    lib/lvgl/src/others/fragment/lv_fragment_manager.c \
    lib/lvgl/src/others/translation/lv_translation.c \
    lib/lvgl/src/stdlib/builtin/lv_mem_core_builtin.c \
    lib/lvgl/src/stdlib/builtin/lv_sprintf_builtin.c \
    lib/lvgl/src/stdlib/builtin/lv_string_builtin.c \
    lib/lvgl/src/stdlib/builtin/lv_tlsf.c \
    lib/lvgl/src/stdlib/clib/lv_mem_core_clib.c \
    lib/lvgl/src/stdlib/clib/lv_sprintf_clib.c \
    lib/lvgl/src/stdlib/clib/lv_string_clib.c \
    lib/lvgl/src/stdlib/lv_mem.c \
    lib/lvgl/src/stdlib/micropython/lv_mem_core_micropython.c \
    lib/lvgl/src/stdlib/rtthread/lv_mem_core_rtthread.c \
    lib/lvgl/src/stdlib/rtthread/lv_sprintf_rtthread.c \
    lib/lvgl/src/stdlib/rtthread/lv_string_rtthread.c \
    lib/lvgl/src/stdlib/uefi/lv_mem_core_uefi.c \
    lib/lvgl/src/themes/default/lv_theme_default.c \
    lib/lvgl/src/themes/lv_theme.c \
    lib/lvgl/src/themes/mono/lv_theme_mono.c \
    lib/lvgl/src/themes/simple/lv_theme_simple.c \
    lib/lvgl/src/tick/lv_tick.c \
    lib/lvgl/src/widgets/3dtexture/lv_3dtexture.c \
    lib/lvgl/src/widgets/animimage/lv_animimage.c \
    lib/lvgl/src/widgets/arc/lv_arc.c \
    lib/lvgl/src/widgets/arclabel/lv_arclabel.c \
    lib/lvgl/src/widgets/bar/lv_bar.c \
    lib/lvgl/src/widgets/barcode/lv_barcode.c \
    lib/lvgl/src/widgets/button/lv_button.c \
    lib/lvgl/src/widgets/buttonmatrix/lv_buttonmatrix.c \
    lib/lvgl/src/widgets/calendar/lv_calendar.c \
    lib/lvgl/src/widgets/calendar/lv_calendar_chinese.c \
    lib/lvgl/src/widgets/calendar/lv_calendar_header_arrow.c \
    lib/lvgl/src/widgets/calendar/lv_calendar_header_dropdown.c \
    lib/lvgl/src/widgets/canvas/lv_canvas.c \
    lib/lvgl/src/widgets/chart/lv_chart.c \
    lib/lvgl/src/widgets/checkbox/lv_checkbox.c \
    lib/lvgl/src/widgets/dropdown/lv_dropdown.c \
    lib/lvgl/src/widgets/ffmpeg/lv_ffmpeg.c \
    lib/lvgl/src/widgets/gif/lv_gif.c \
    lib/lvgl/src/widgets/gstreamer/lv_gstreamer.c \
    lib/lvgl/src/widgets/image/lv_image.c \
    lib/lvgl/src/widgets/imagebutton/lv_imagebutton.c \
    lib/lvgl/src/widgets/ime/lv_ime_pinyin.c \
    lib/lvgl/src/widgets/keyboard/lv_keyboard.c \
    lib/lvgl/src/widgets/label/lv_label.c \
    lib/lvgl/src/widgets/led/lv_led.c \
    lib/lvgl/src/widgets/line/lv_line.c \
    lib/lvgl/src/widgets/list/lv_list.c \
    lib/lvgl/src/widgets/lottie/lv_lottie.c \
    lib/lvgl/src/widgets/menu/lv_menu.c \
    lib/lvgl/src/widgets/msgbox/lv_msgbox.c \
    lib/lvgl/src/widgets/objx_templ/lv_objx_templ.c \
    lib/lvgl/src/widgets/property/lv_animimage_properties.c \
    lib/lvgl/src/widgets/property/lv_arc_properties.c \
    lib/lvgl/src/widgets/property/lv_bar_properties.c \
    lib/lvgl/src/widgets/property/lv_buttonmatrix_properties.c \
    lib/lvgl/src/widgets/property/lv_chart_properties.c \
    lib/lvgl/src/widgets/property/lv_checkbox_properties.c \
    lib/lvgl/src/widgets/property/lv_dropdown_properties.c \
    lib/lvgl/src/widgets/property/lv_image_properties.c \
    lib/lvgl/src/widgets/property/lv_keyboard_properties.c \
    lib/lvgl/src/widgets/property/lv_label_properties.c \
    lib/lvgl/src/widgets/property/lv_led_properties.c \
    lib/lvgl/src/widgets/property/lv_line_properties.c \
    lib/lvgl/src/widgets/property/lv_menu_properties.c \
    lib/lvgl/src/widgets/property/lv_obj_properties.c \
    lib/lvgl/src/widgets/property/lv_roller_properties.c \
    lib/lvgl/src/widgets/property/lv_scale_properties.c \
    lib/lvgl/src/widgets/property/lv_slider_properties.c \
    lib/lvgl/src/widgets/property/lv_span_properties.c \
    lib/lvgl/src/widgets/property/lv_spinbox_properties.c \
    lib/lvgl/src/widgets/property/lv_spinner_properties.c \
    lib/lvgl/src/widgets/property/lv_style_properties.c \
    lib/lvgl/src/widgets/property/lv_switch_properties.c \
    lib/lvgl/src/widgets/property/lv_table_properties.c \
    lib/lvgl/src/widgets/property/lv_tabview_properties.c \
    lib/lvgl/src/widgets/property/lv_textarea_properties.c \
    lib/lvgl/src/widgets/qrcode/lv_qrcode.c \
    lib/lvgl/src/widgets/roller/lv_roller.c \
    lib/lvgl/src/widgets/scale/lv_scale.c \
    lib/lvgl/src/widgets/slider/lv_slider.c \
    lib/lvgl/src/widgets/span/lv_span.c \
    lib/lvgl/src/widgets/spinbox/lv_spinbox.c \
    lib/lvgl/src/widgets/spinner/lv_spinner.c \
    lib/lvgl/src/widgets/switch/lv_switch.c \
    lib/lvgl/src/widgets/table/lv_table.c \
    lib/lvgl/src/widgets/tabview/lv_tabview.c \
    lib/lvgl/src/widgets/textarea/lv_textarea.c \
    lib/lvgl/src/widgets/tileview/lv_tileview.c \
    lib/lvgl/src/widgets/win/lv_win.c"

  dnl LVGL's internal ThorVG, C++, for lv_draw_vector.
  LVGL_CXX=" \
    lib/lvgl/src/libs/thorvg/tvgAccessor.cpp \
    lib/lvgl/src/libs/thorvg/tvgAnimation.cpp \
    lib/lvgl/src/libs/thorvg/tvgCanvas.cpp \
    lib/lvgl/src/libs/thorvg/tvgCapi.cpp \
    lib/lvgl/src/libs/thorvg/tvgCompressor.cpp \
    lib/lvgl/src/libs/thorvg/tvgFill.cpp \
    lib/lvgl/src/libs/thorvg/tvgGlCanvas.cpp \
    lib/lvgl/src/libs/thorvg/tvgInitializer.cpp \
    lib/lvgl/src/libs/thorvg/tvgLoader.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieAnimation.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieBuilder.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieExpressions.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieInterpolator.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieLoader.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieModel.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieModifier.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieParser.cpp \
    lib/lvgl/src/libs/thorvg/tvgLottieParserHandler.cpp \
    lib/lvgl/src/libs/thorvg/tvgMath.cpp \
    lib/lvgl/src/libs/thorvg/tvgPaint.cpp \
    lib/lvgl/src/libs/thorvg/tvgPicture.cpp \
    lib/lvgl/src/libs/thorvg/tvgRawLoader.cpp \
    lib/lvgl/src/libs/thorvg/tvgRender.cpp \
    lib/lvgl/src/libs/thorvg/tvgSaver.cpp \
    lib/lvgl/src/libs/thorvg/tvgScene.cpp \
    lib/lvgl/src/libs/thorvg/tvgShape.cpp \
    lib/lvgl/src/libs/thorvg/tvgStr.cpp \
    lib/lvgl/src/libs/thorvg/tvgSvgCssStyle.cpp \
    lib/lvgl/src/libs/thorvg/tvgSvgLoader.cpp \
    lib/lvgl/src/libs/thorvg/tvgSvgPath.cpp \
    lib/lvgl/src/libs/thorvg/tvgSvgSceneBuilder.cpp \
    lib/lvgl/src/libs/thorvg/tvgSvgUtil.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwCanvas.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwFill.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwImage.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwMath.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwMemPool.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwPostEffect.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwRaster.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwRenderer.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwRle.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwShape.cpp \
    lib/lvgl/src/libs/thorvg/tvgSwStroke.cpp \
    lib/lvgl/src/libs/thorvg/tvgTaskScheduler.cpp \
    lib/lvgl/src/libs/thorvg/tvgText.cpp \
    lib/lvgl/src/libs/thorvg/tvgWgCanvas.cpp \
    lib/lvgl/src/libs/thorvg/tvgXmlParser.cpp"

  PHP_NEW_EXTENSION([lvgl], [$LVGL_GLUE], [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -DLV_CONF_INCLUDE_SIMPLE -I$ext_srcdir/src/lvgl-config -I$ext_srcdir/lib/lvgl -Wall -Wextra -Wno-unused-parameter])
  dnl $ext_srcdir is known from here on.
  LVGL_INC="-DLV_CONF_INCLUDE_SIMPLE -I$ext_srcdir/src/lvgl-config -I$ext_srcdir/lib/lvgl $LVGL_DEPS_CFLAGS"
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
  for lvgl_src in $LVGL_C $LVGL_CXX; do
    PHP_ADD_BUILD_DIR([$ext_builddir/$(dirname $lvgl_src)])
  done
  dnl Built as a module, LVGL's sources are the module's objects. Compiled into PHP, they are
  dnl PHP's own, or the binary links the glue with no LVGL behind it.
  if test "$ext_shared" = "yes"; then
    PHP_ADD_SOURCES_X([PHP_EXT_DIR([lvgl])], [$LVGL_C], [$LVGL_INC -O2 -w], [shared_objects_lvgl], [yes])
    PHP_ADD_SOURCES_X([PHP_EXT_DIR([lvgl])], [$LVGL_CXX], [$LVGL_INC -std=c++14 -O2 -fno-exceptions -fno-rtti -w], [shared_objects_lvgl], [yes])
  else
    PHP_ADD_SOURCES_X([PHP_EXT_DIR([lvgl])], [$LVGL_C], [$LVGL_INC -O2 -w], [PHP_GLOBAL_OBJS])
    PHP_ADD_SOURCES_X([PHP_EXT_DIR([lvgl])], [$LVGL_CXX], [$LVGL_INC -std=c++14 -O2 -fno-exceptions -fno-rtti -w], [PHP_GLOBAL_OBJS])
  fi

  dnl Export get_module only: LVGL and its ThorVG stay local, so another ThorVG in the process
  dnl (ext-thorvg's) can neither take this binding's calls nor be taken by them.
  case $host_os in
    darwin*)
      LVGL_SHARED_LIBADD="-Wl,-exported_symbol,_get_module -lc++"
      ;;
    *)
      LVGL_SHARED_LIBADD="-Wl,--version-script=$ext_srcdir/src/lvgl.map -lstdc++"
      PHP_ADD_LIBRARY([m],, [LVGL_SHARED_LIBADD])
      ;;
  esac
  PHP_EVAL_LIBLINE([$LVGL_DEPS_LIBS], [LVGL_SHARED_LIBADD])
  PHP_SUBST([LVGL_SHARED_LIBADD])
fi
