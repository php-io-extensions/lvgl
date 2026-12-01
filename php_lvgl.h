#ifndef PHP_LVGL_H
#define PHP_LVGL_H

extern zend_module_entry lvgl_module_entry;
#define phpext_lvgl_ptr &lvgl_module_entry

#define PHP_LVGL_VERSION "0.11.0"
/* The LVGL commit copied into lib/lvgl: tag v9.6.0. */
#define PHP_LVGL_UPSTREAM_COMMIT "80ca777e37a2b176770726a02e07a6fb79ef0b39"

#if defined(ZTS) && defined(COMPILE_DL_LVGL)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
