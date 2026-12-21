#ifndef PHPLV_RUNTIME_H
#define PHPLV_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include <stddef.h>
#include "php.h"
#include "php_lvgl.h"
#include "lvgl.h"

ZEND_BEGIN_MODULE_GLOBALS(lvgl)
	HashTable boxes;               /* (native address, class) => zend_object*, live handles only, not refcounted */
	HashTable flush_cbs;           /* lv_display_t* => the PHP flush callback */
	zval tick_cb;                  /* the PHP tick callback, or undef */
	zend_object **scoped;          /* handles valid only while an LVGL callback runs */
	uint32_t scoped_count;
	uint32_t scoped_size;
	bool quiet;                    /* LVGL is being torn down: callbacks do not call PHP */
	void *lv;                      /* this thread's lv_global_t, answered by lv_global_default() */
ZEND_END_MODULE_GLOBALS(lvgl)

/* This thread's LVGL state, made with the thread's module globals and freed with them (src/global.c). */
void *phplv_global_new(void);
void phplv_global_free(void *lv);

/* The bundled ThorVG keeps its engine count, memory pool, task scheduler and loaders once for the
 * process. Under ZTS every bound call that can reach ThorVG holds this one lock, recursive for its
 * holder (the list and the path each takes are in .okf/architecture/threads.md). NTS has no lock. */
#ifdef ZTS
void phplv_thorvg_lock_init(void);
void phplv_thorvg_lock_destroy(void);
void phplv_thorvg_lock(void);
void phplv_thorvg_unlock(void);
# define PHPLV_THORVG_LOCK() phplv_thorvg_lock()
# define PHPLV_THORVG_UNLOCK() phplv_thorvg_unlock()
#else
# define PHPLV_THORVG_LOCK() ((void) 0)
# define PHPLV_THORVG_UNLOCK() ((void) 0)
#endif

ZEND_EXTERN_MODULE_GLOBALS(lvgl)
#define PHPLV_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(lvgl, v)

typedef struct {
	void *ptr;                     /* the native object; NULL once LVGL freed it, or from fromPointer(0) */
	void *own;                     /* storage the handle owns (a layer or draw buffer made by an init call), or NULL */
	zend_object std;
} phplv_handle;

static zend_always_inline phplv_handle *phplv_handle_from(zend_object *obj)
{
	return (phplv_handle *) ((char *) obj - offsetof(phplv_handle, std));
}

/* Handle class setup: object layout, no clone, not serializable, final. */
void phplv_handle_setup(zend_class_entry *ce);
/* Struct class setup: final, no clone, not serializable. */
void phplv_struct_setup(zend_class_entry *ce);
/* The PHP object holding ptr, or a new one of class ce; NULL ptr → null. */
void phplv_box(zval *rv, void *ptr, zend_class_entry *ce);
/* A new handle of class ce owning size zeroed bytes of storage, which it points at. */
void *phplv_box_owned(zval *rv, size_t size, zend_class_entry *ce);
/* The native pointer a handle holds, NULL included. */
void *phplv_handle_ptr(zval *zv);
/* The native pointer of handle parameter arg_num for an LVGL call that dereferences it: NULL, with a
 * ValueError, when the handle holds NULL. */
void *phplv_live_ptr(zval *zv, uint32_t arg_num);
/* The native object is gone: pointer cleared, identity entry dropped. */
void phplv_release(zend_object *obj);
/* Releases the handle boxing ptr in class ce, if there is one. */
void phplv_release_ptr(void *ptr, zend_class_entry *ce);
/* Boxes ptr as a handle valid only until the running LVGL callback returns. */
void phplv_box_scoped(zval *rv, void *ptr, zend_class_entry *ce);
/* Releases the scoped handles made since mark. */
void phplv_scope_end(uint32_t mark);
/* Calls a PHP callable from an LVGL callback, unless an exception is pending or LVGL is being torn down. */
void phplv_call(zval *callable, zval *rv, uint32_t argc, zval *argv);

#ifdef PHPLV_PROBES
bool phplv_probe_off(const char *id);
# define PHPLV_PROBE_OFF(id) phplv_probe_off(id)
#else
# define PHPLV_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() for a handle class. fromPointer(0) answers a
 * handle that holds NULL. Any other address is trusted. */
#define PHPLV_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phplv_handle_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		zend_class_entry *scope = zend_get_called_scope(execute_data); \
		if (p == 0) { object_init_ex(return_value, scope); return; } \
		phplv_box(return_value, (void *) (uintptr_t) p, scope); }

/* Handle classes. */
extern zend_class_entry *phplv_ce_lv_display_t;
extern zend_class_entry *phplv_ce_lv_obj_t;
extern zend_class_entry *phplv_ce_lv_event_t;
extern zend_class_entry *phplv_ce_lv_event_dsc_t;
extern zend_class_entry *phplv_ce_lv_layer_t;
extern zend_class_entry *phplv_ce_lv_draw_buf_t;
extern zend_class_entry *phplv_ce_lv_font_t;

/* Struct classes. */
extern zend_class_entry *phplv_ce_lv_area_t;
extern zend_class_entry *phplv_ce_lv_point_t;
extern zend_class_entry *phplv_ce_lv_point_precise_t;
extern zend_class_entry *phplv_ce_lv_color_t;
extern zend_class_entry *phplv_ce_lv_color32_t;
extern zend_class_entry *phplv_ce_lv_color16_t;
extern zend_class_entry *phplv_ce_lv_color_hsv_t;
extern zend_class_entry *phplv_ce_lv_grad_dsc_t;

/* Struct copies. A *_in reads the PHP object into the C struct and answers false, with the engine's
 * uninitialized-property Error pending, when a property was unset(). A *_out writes every field. */
bool phplv_area_in(zval *obj, lv_area_t *out);
void phplv_area_out(zval *obj, const lv_area_t *in);
void phplv_area_new(zval *rv, const lv_area_t *in);
bool phplv_point_in(zval *obj, lv_point_t *out);
void phplv_point_out(zval *obj, const lv_point_t *in);
void phplv_point_new(zval *rv, const lv_point_t *in);
bool phplv_point_precise_in(zval *obj, lv_point_precise_t *out);
void phplv_point_precise_out(zval *obj, const lv_point_precise_t *in);
void phplv_point_precise_new(zval *rv, const lv_point_precise_t *in);
bool phplv_color_in(zval *obj, lv_color_t *out);
void phplv_color_new(zval *rv, lv_color_t in);
bool phplv_color32_in(zval *obj, lv_color32_t *out);
void phplv_color32_out(zval *obj, lv_color32_t in);
void phplv_color32_new(zval *rv, lv_color32_t in);
bool phplv_color16_in(zval *obj, lv_color16_t *out);
void phplv_color16_out(zval *obj, lv_color16_t in);
void phplv_color_hsv_new(zval *rv, lv_color_hsv_t in);
/* lv_grad_dsc_t is a storage object: the C struct lives inside the PHP object. */
lv_grad_dsc_t *phplv_grad_ptr(zval *obj);
void phplv_grad_new(zval *rv, const lv_grad_dsc_t *in);

/* Property access for struct copies: a long or a double, or false with the Error pending. */
bool phplv_prop_long(zval *obj, const char *name, zend_long *out);
bool phplv_prop_double(zval *obj, const char *name, double *out);
/* A property holding an object of class ce: its zval, or NULL with the Error pending. */
zval *phplv_prop_object(zval *obj, const char *name, zend_class_entry *ce);
void phplv_set_long(zval *obj, const char *name, zend_long value);
void phplv_set_double(zval *obj, const char *name, double value);
void phplv_set_zval(zval *obj, const char *name, zval *value);

/* A declared property the extension brings up to date from its C struct (lv_matrix_t::$m,
 * lv_layer_t::$_clip_area). The sync stores a copy of value straight into the property's slot: the extension
 * built the value with the property's type, so PHP's write handler, whose type check holds and drops a
 * reference to the object, is not needed. The get_gc handler answers the properties as they stand, as
 * zend_std_get_gc does for a plain object, so a collection never runs the sync: the engine's get_gc calls
 * get_properties for an object that overrides it, while the object's refcount is lowered for the scan. */
void phplv_declared_property_sync(zend_object *obj, const char *name, size_t len, zval *value);
HashTable *phplv_declared_property_get_gc(zend_object *obj, zval **table, int *n);

void phplv_register_core(int module_number);
void phplv_register_display(int module_number);
void phplv_register_area(int module_number);
void phplv_register_color(int module_number);
void phplv_register_draw(int module_number);
void phplv_register_draw_buf(int module_number);
void phplv_register_canvas(int module_number);
void phplv_register_vector(int module_number);
void phplv_register_font(int module_number);

/* The C callbacks the extension hands LVGL. */
void phplv_flush_trampoline(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);
void phplv_event_trampoline(lv_event_t *e);
/* The PHP values an event descriptor of the extension carries (NULL for another), and their release. */
void *phplv_event_data_take(lv_event_dsc_t *dsc);
void phplv_event_data_free(void *data);
/* Frees the PHP callable and data an event descriptor of the extension carries, and releases its handle. */
void phplv_event_dsc_forget(lv_event_dsc_t *dsc);
/* An object LVGL is deleting: its handle and the callables of its events are released. */
void phplv_obj_deleted(lv_event_t *e);
/* Boxes an object and watches for its deletion. */
void phplv_box_obj(zval *rv, lv_obj_t *obj);
/* lv_deinit() without calling PHP, then every handle, callable and scoped value of the extension dropped. */
void phplv_teardown(void);

#endif
