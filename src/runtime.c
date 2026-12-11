#include "runtime.h"
#include "zend_exceptions.h"

static zend_object_handlers phplv_handle_handlers;
static zend_object_handlers phplv_struct_handlers;

static zend_object *phplv_create_object(zend_class_entry *ce)
{
	phplv_handle *intern = zend_object_alloc(sizeof(phplv_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = &phplv_handle_handlers;
	intern->ptr = NULL;
	intern->own = NULL;

	return &intern->std;
}

/* The boxes key: one PHP object per native address and class, so a fromPointer() of another class at the
 * same address does not clear a live handle. */
typedef struct {
	void *ptr;
	zend_class_entry *ce;
} phplv_box_key;

static void phplv_forget(phplv_handle *intern)
{
	phplv_box_key key = { intern->ptr, intern->std.ce };

	if (intern->ptr != NULL
		&& zend_hash_str_find_ptr(&PHPLV_G(boxes), (const char *) &key, sizeof(key)) == &intern->std) {
		zend_hash_str_del(&PHPLV_G(boxes), (const char *) &key, sizeof(key));
	}
}

static void phplv_free_object(zend_object *object)
{
	phplv_handle *intern = phplv_handle_from(object);

	phplv_forget(intern);
	intern->ptr = NULL;
	if (intern->own != NULL) {
		efree(intern->own);
		intern->own = NULL;
	}
	zend_object_std_dtor(object);
}

void phplv_handle_setup(zend_class_entry *ce)
{
	static bool ready = false;

	if (!ready) {
		memcpy(&phplv_handle_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		phplv_handle_handlers.offset = XtOffsetOf(phplv_handle, std);
		phplv_handle_handlers.free_obj = phplv_free_object;
		phplv_handle_handlers.clone_obj = NULL;
		ready = true;
	}
	ce->create_object = phplv_create_object;
	ce->default_object_handlers = &phplv_handle_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

void phplv_struct_setup(zend_class_entry *ce)
{
	static bool ready = false;

	if (!ready) {
		memcpy(&phplv_struct_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		phplv_struct_handlers.clone_obj = NULL;
		ready = true;
	}
	ce->default_object_handlers = &phplv_struct_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

void phplv_box(zval *rv, void *ptr, zend_class_entry *ce)
{
	phplv_box_key key = { ptr, ce };
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	existing = zend_hash_str_find_ptr(&PHPLV_G(boxes), (const char *) &key, sizeof(key));
	if (existing != NULL) {
		ZVAL_OBJ_COPY(rv, existing);
		return;
	}
	object_init_ex(rv, ce);
	phplv_handle_from(Z_OBJ_P(rv))->ptr = ptr;
	zend_hash_str_update_ptr(&PHPLV_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));
}

void *phplv_box_owned(zval *rv, size_t size, zend_class_entry *ce)
{
	phplv_handle *intern;
	phplv_box_key key;

	object_init_ex(rv, ce);
	intern = phplv_handle_from(Z_OBJ_P(rv));
	intern->own = ecalloc(1, size);
	intern->ptr = intern->own;
	key.ptr = intern->ptr;
	key.ce = ce;
	zend_hash_str_update_ptr(&PHPLV_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));

	return intern->own;
}

void *phplv_handle_ptr(zval *zv)
{
	return phplv_handle_from(Z_OBJ_P(zv))->ptr;
}

void *phplv_live_ptr(zval *zv, uint32_t arg_num)
{
	void *ptr = phplv_handle_from(Z_OBJ_P(zv))->ptr;

	if (!PHPLV_PROBE_OFF("lvgl-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: LVGL freed it, its callback returned, or it was made from address 0"); /* binding:lvgl-null-handle */
	}
	return ptr;
}

void phplv_release(zend_object *obj)
{
	phplv_handle *intern = phplv_handle_from(obj);

	phplv_forget(intern);
	intern->ptr = NULL;
}

void phplv_release_ptr(void *ptr, zend_class_entry *ce)
{
	phplv_box_key key = { ptr, ce };
	zend_object *existing = zend_hash_str_find_ptr(&PHPLV_G(boxes), (const char *) &key, sizeof(key));

	if (existing != NULL) {
		phplv_release(existing);
	}
}

void phplv_box_scoped(zval *rv, void *ptr, zend_class_entry *ce)
{
	phplv_box(rv, ptr, ce);
	if (Z_TYPE_P(rv) != IS_OBJECT) {
		return;
	}
	if (PHPLV_G(scoped_count) == PHPLV_G(scoped_size)) {
		PHPLV_G(scoped_size) = PHPLV_G(scoped_size) == 0 ? 8 : PHPLV_G(scoped_size) * 2;
		PHPLV_G(scoped) = erealloc(PHPLV_G(scoped), PHPLV_G(scoped_size) * sizeof(zend_object *));
	}
	GC_ADDREF(Z_OBJ_P(rv));
	PHPLV_G(scoped)[PHPLV_G(scoped_count)++] = Z_OBJ_P(rv);
}

void phplv_scope_end(uint32_t mark)
{
	while (PHPLV_G(scoped_count) > mark) {
		zend_object *obj = PHPLV_G(scoped)[--PHPLV_G(scoped_count)];

		phplv_release(obj);
		OBJ_RELEASE(obj);
	}
}

void phplv_call(zval *callable, zval *rv, uint32_t argc, zval *argv)
{
	ZVAL_UNDEF(rv);
	if (EG(exception) || PHPLV_G(quiet)) {
		return;
	}
	call_user_function(NULL, NULL, callable, rv, argc, argv);
}

static zval *phplv_prop(zval *obj, const char *name)
{
	zval tmp;
	zval *value = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), false, &tmp);

	return EG(exception) ? NULL : value;
}

bool phplv_prop_long(zval *obj, const char *name, zend_long *out)
{
	zval *value = phplv_prop(obj, name);

	if (value == NULL) {
		return false;
	}
	*out = zval_get_long(value);
	return true;
}

bool phplv_prop_double(zval *obj, const char *name, double *out)
{
	zval *value = phplv_prop(obj, name);

	if (value == NULL) {
		return false;
	}
	*out = zval_get_double(value);
	return true;
}

zval *phplv_prop_object(zval *obj, const char *name, zend_class_entry *ce)
{
	zval *value = phplv_prop(obj, name);

	if (value == NULL) {
		return NULL;
	}
	ZVAL_DEREF(value);
	if (Z_TYPE_P(value) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(value), ce)) {
		zend_type_error("%s::$%s must be of type %s", ZSTR_VAL(Z_OBJCE_P(obj)->name), name, ZSTR_VAL(ce->name));
		return NULL;
	}
	return value;
}

void phplv_set_long(zval *obj, const char *name, zend_long value)
{
	zend_update_property_long(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), value);
}

void phplv_set_double(zval *obj, const char *name, double value)
{
	zend_update_property_double(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), value);
}

void phplv_set_zval(zval *obj, const char *name, zval *value)
{
	zend_update_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, strlen(name), value);
}

void phplv_declared_property_sync(zend_object *obj, const char *name, size_t len, zval *value)
{
	zend_property_info *info = zend_hash_str_find_ptr(&obj->ce->properties_info, name, len);
	zval *slot, old;

	ZEND_ASSERT(info != NULL && IS_VALID_PROPERTY_OFFSET(info->offset));
	slot = OBJ_PROP(obj, info->offset);
	ZVAL_COPY_VALUE(&old, slot);
	ZVAL_COPY(slot, value);
	Z_PROP_FLAG_P(slot) &= ~IS_PROP_UNINIT;
	zval_ptr_dtor(&old);
}

HashTable *phplv_declared_property_get_gc(zend_object *obj, zval **table, int *n)
{
	if (obj->properties != NULL) {
		*table = NULL;
		*n = 0;
		return obj->properties;
	}
	*table = obj->properties_table;
	*n = obj->ce->default_properties_count;
	return NULL;
}

#ifdef PHPLV_PROBES
bool phplv_probe_off(const char *id)
{
	const char *off = getenv("PHPLV_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
