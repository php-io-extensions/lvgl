/*
 * lvgl: 1:1 bindings of LVGL 9.6.0, compiled into the extension: the core, displays with their buffers,
 * flush callback and partial refresh, the software renderer's draw calls, draw buffers, colors, areas and
 * the canvas widget. Functions, handles, structs and constants keep their C names. LVGL runs on the PHP
 * thread that calls it (LV_OS_NONE); its callbacks call PHP on that thread, inside the LVGL call.
 */

#include "runtime.h"
/* LV_INV_BUF_SIZE, a constant this module states, is defined only in LVGL's private display header */
#include "src/display/lv_display_private.h"
#include "ext/standard/info.h"
#include "../stubs/lvgl_arginfo.h"

ZEND_DECLARE_MODULE_GLOBALS(lvgl)

static void phplv_flush_cb_dtor(zval *zv)
{
	zval_ptr_dtor(zv);
}

static PHP_GINIT_FUNCTION(lvgl)
{
#if defined(COMPILE_DL_LVGL) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&lvgl_globals->boxes, 64, NULL, NULL, 1);
	zend_hash_init(&lvgl_globals->flush_cbs, 8, NULL, phplv_flush_cb_dtor, 1);
	ZVAL_UNDEF(&lvgl_globals->tick_cb);
	lvgl_globals->scoped = NULL;
	lvgl_globals->scoped_count = 0;
	lvgl_globals->scoped_size = 0;
	lvgl_globals->quiet = false;
	lvgl_globals->lv = phplv_global_new();
}

static PHP_GSHUTDOWN_FUNCTION(lvgl)
{
	zend_hash_destroy(&lvgl_globals->boxes);
	zend_hash_destroy(&lvgl_globals->flush_cbs);
	phplv_global_free(lvgl_globals->lv);
}

PHP_MINIT_FUNCTION(lvgl)
{
	register_lvgl_symbols(module_number);
#ifdef ZTS
	phplv_thorvg_lock_init();
#endif
#ifdef PHPLV_PROBES
	/* A probe build: env PHPLV_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPLV_PROBES", true, CONST_PERSISTENT);
#endif
	phplv_register_core(module_number);
	phplv_register_display(module_number);
	phplv_register_area(module_number);
	phplv_register_color(module_number);
	phplv_register_draw(module_number);
	phplv_register_draw_buf(module_number);
	phplv_register_canvas(module_number);
	phplv_register_vector(module_number);
	phplv_register_font(module_number);

	return SUCCESS;
}

PHP_MSHUTDOWN_FUNCTION(lvgl)
{
#ifdef ZTS
	phplv_thorvg_lock_destroy();
#endif
	return SUCCESS;
}

PHP_RINIT_FUNCTION(lvgl)
{
#if defined(COMPILE_DL_LVGL) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

/* LVGL holds PHP callables and values, which die with the request: LVGL is deinitialized with it. */
PHP_RSHUTDOWN_FUNCTION(lvgl)
{
	phplv_teardown();
	if (PHPLV_G(scoped) != NULL) {
		efree(PHPLV_G(scoped));
		PHPLV_G(scoped) = NULL;
		PHPLV_G(scoped_size) = 0;
	}

	return SUCCESS;
}

PHP_MINFO_FUNCTION(lvgl)
{
	char version[32];

	snprintf(version, sizeof(version), "%d.%d.%d", lv_version_major(), lv_version_minor(), lv_version_patch());
	php_info_print_table_start();
	php_info_print_table_row(2, "lvgl support", "enabled");
	php_info_print_table_row(2, "Version", PHP_LVGL_VERSION);
	php_info_print_table_row(2, "LVGL", version);
	php_info_print_table_row(2, "LVGL commit", PHP_LVGL_UPSTREAM_COMMIT);
	php_info_print_table_end();
}

zend_module_entry lvgl_module_entry = {
	STANDARD_MODULE_HEADER,
	"lvgl",
	NULL,
	PHP_MINIT(lvgl),
	PHP_MSHUTDOWN(lvgl),
	PHP_RINIT(lvgl),
	PHP_RSHUTDOWN(lvgl),
	PHP_MINFO(lvgl),
	PHP_LVGL_VERSION,
	PHP_MODULE_GLOBALS(lvgl),
	PHP_GINIT(lvgl),
	PHP_GSHUTDOWN(lvgl),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_LVGL
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(lvgl)
#endif
