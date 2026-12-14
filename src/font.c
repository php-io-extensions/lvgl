#include "runtime.h"
#include "../stubs/lv_font_arginfo.h"

zend_class_entry *phplv_ce_lv_font_t;
zend_class_entry *phplv_ce_lv_font_info_t;

PHPLV_HANDLE_METHODS(lv_font_t)

/* lv_font_info_t: the fields PHP sets copied over a struct lv_freetype_init_font_info() filled, so class_p
 * keeps LVGL's value. $name points into the PHP string while the call runs; FreeType keeps its own copy
 * (lv_freetype_req_face_id). */
static bool phplv_font_info_in(zval *obj, lv_font_info_t *info)
{
	zend_long l;
	zval tmp;
	zval *name = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), "name", sizeof("name") - 1, false, &tmp);

	if (EG(exception)) return false;
	ZVAL_DEREF(name);
	info->name = Z_TYPE_P(name) == IS_STRING ? Z_STRVAL_P(name) : NULL;
	if (!phplv_prop_long(obj, "size", &l)) return false;
	info->size = (uint32_t) l;
	if (!phplv_prop_long(obj, "render_mode", &l)) return false;
	info->render_mode = (uint32_t) l;
	if (!phplv_prop_long(obj, "style", &l)) return false;
	info->style = (uint32_t) l;
	if (!phplv_prop_long(obj, "weight", &l)) return false;
	info->weight = (int32_t) l;
	if (!phplv_prop_long(obj, "kerning", &l)) return false;
	info->kerning = (lv_font_kerning_t) l;
	return true;
}

static void phplv_font_info_out(zval *obj, const lv_font_info_t *info)
{
	zval name;

	if (info->name == NULL) {
		ZVAL_NULL(&name);
	} else {
		ZVAL_STRING(&name, info->name);
	}
	phplv_set_zval(obj, "name", &name);
	zval_ptr_dtor(&name);
	phplv_set_long(obj, "size", info->size);
	phplv_set_long(obj, "render_mode", info->render_mode);
	phplv_set_long(obj, "style", info->style);
	phplv_set_long(obj, "weight", info->weight);
	phplv_set_long(obj, "kerning", info->kerning);
}

ZEND_FUNCTION(lv_font_get_glyph_width)
{
	zval *font;
	zend_long letter, letter_next;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(font, phplv_ce_lv_font_t)
		Z_PARAM_LONG(letter)
		Z_PARAM_LONG(letter_next)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(lv_font_get_glyph_width(phplv_handle_ptr(font), (uint32_t) letter, (uint32_t) letter_next));
}

ZEND_FUNCTION(lv_font_get_line_height)
{
	zval *font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(font, phplv_ce_lv_font_t)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(lv_font_get_line_height(phplv_handle_ptr(font)));
}

ZEND_FUNCTION(lv_font_set_kerning)
{
	zval *font;
	zend_long kerning;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(font, phplv_ce_lv_font_t)
		Z_PARAM_LONG(kerning)
	ZEND_PARSE_PARAMETERS_END();

	lv_font_set_kerning(phplv_handle_ptr(font), (lv_font_kerning_t) kerning);
}

ZEND_FUNCTION(lv_font_get_default)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_box(return_value, (void *) lv_font_get_default(), phplv_ce_lv_font_t);
}

ZEND_FUNCTION(lv_freetype_init)
{
	zend_long max_glyph_cnt;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(max_glyph_cnt)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(lv_freetype_init((uint32_t) max_glyph_cnt));
}

ZEND_FUNCTION(lv_freetype_uninit)
{
	ZEND_PARSE_PARAMETERS_NONE();

	PHPLV_THORVG_LOCK();
	lv_freetype_uninit();
	PHPLV_THORVG_UNLOCK();
}

ZEND_FUNCTION(lv_freetype_init_font_info)
{
	zval *font_info;
	lv_font_info_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(font_info, phplv_ce_lv_font_info_t)
	ZEND_PARSE_PARAMETERS_END();

	memset(&c, 0, sizeof(c));
	lv_freetype_init_font_info(&c);
	phplv_font_info_out(font_info, &c);
}

ZEND_FUNCTION(lv_freetype_font_create_with_info)
{
	zval *font_info;
	lv_font_info_t c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(font_info, phplv_ce_lv_font_info_t)
	ZEND_PARSE_PARAMETERS_END();

	/* The C struct starts from LVGL's own init, which sets the field PHP does not see. */
	memset(&c, 0, sizeof(c));
	lv_freetype_init_font_info(&c);
	if (!phplv_font_info_in(font_info, &c)) {
		RETURN_THROWS();
	}
	phplv_box(return_value, lv_freetype_font_create_with_info(&c), phplv_ce_lv_font_t);
}

ZEND_FUNCTION(lv_freetype_font_create)
{
	zend_string *pathname;
	zend_long render_mode, size, style;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(pathname)
		Z_PARAM_LONG(render_mode)
		Z_PARAM_LONG(size)
		Z_PARAM_LONG(style)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_freetype_font_create(ZSTR_VAL(pathname), (lv_freetype_font_render_mode_t) render_mode,
		(uint32_t) size, (lv_freetype_font_style_t) style), phplv_ce_lv_font_t);
}

ZEND_FUNCTION(lv_freetype_font_delete)
{
	zval *font = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(font, phplv_ce_lv_font_t)
	ZEND_PARSE_PARAMETERS_END();

	PHPLV_THORVG_LOCK();
	lv_freetype_font_delete(font == NULL ? NULL : phplv_handle_ptr(font));
	PHPLV_THORVG_UNLOCK();
	if (font != NULL) {
		phplv_release(Z_OBJ_P(font));
	}
}

ZEND_FUNCTION(lv_freetype_outline_get_scale)
{
	zval *font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(font, phplv_ce_lv_font_t)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(lv_freetype_outline_get_scale(phplv_handle_ptr(font)));
}

ZEND_FUNCTION(lv_freetype_is_outline_font)
{
	zval *font;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(font, phplv_ce_lv_font_t)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(lv_freetype_is_outline_font(phplv_handle_ptr(font)));
}

ZEND_FUNCTION(lv_tiny_ttf_create_file)
{
	zend_string *path;
	zend_long font_size;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(path)
		Z_PARAM_LONG(font_size)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_tiny_ttf_create_file(ZSTR_VAL(path), (int32_t) font_size), phplv_ce_lv_font_t);
}

ZEND_FUNCTION(lv_tiny_ttf_create_file_ex)
{
	zend_string *path;
	zend_long font_size, kerning, cache_size;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(path)
		Z_PARAM_LONG(font_size)
		Z_PARAM_LONG(kerning)
		Z_PARAM_LONG(cache_size)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_tiny_ttf_create_file_ex(ZSTR_VAL(path), (int32_t) font_size, (lv_font_kerning_t) kerning,
		(size_t) cache_size), phplv_ce_lv_font_t);
}

ZEND_FUNCTION(lv_tiny_ttf_create_data)
{
	zend_long data, data_size, font_size;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(data)
		Z_PARAM_LONG(data_size)
		Z_PARAM_LONG(font_size)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_tiny_ttf_create_data((const void *) (uintptr_t) data, (size_t) data_size,
		(int32_t) font_size), phplv_ce_lv_font_t);
}

ZEND_FUNCTION(lv_tiny_ttf_create_data_ex)
{
	zend_long data, data_size, font_size, kerning, cache_size;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_LONG(data)
		Z_PARAM_LONG(data_size)
		Z_PARAM_LONG(font_size)
		Z_PARAM_LONG(kerning)
		Z_PARAM_LONG(cache_size)
	ZEND_PARSE_PARAMETERS_END();

	phplv_box(return_value, lv_tiny_ttf_create_data_ex((const void *) (uintptr_t) data, (size_t) data_size,
		(int32_t) font_size, (lv_font_kerning_t) kerning, (size_t) cache_size), phplv_ce_lv_font_t);
}

ZEND_FUNCTION(lv_tiny_ttf_set_size)
{
	zval *font;
	zend_long font_size;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(font, phplv_ce_lv_font_t)
		Z_PARAM_LONG(font_size)
	ZEND_PARSE_PARAMETERS_END();

	lv_tiny_ttf_set_size(phplv_handle_ptr(font), (int32_t) font_size);
}

ZEND_FUNCTION(lv_tiny_ttf_destroy)
{
	zval *font = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(font, phplv_ce_lv_font_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_tiny_ttf_destroy(font == NULL ? NULL : phplv_handle_ptr(font));
	if (font != NULL) {
		phplv_release(Z_OBJ_P(font));
	}
}

ZEND_FUNCTION(lv_text_get_size)
{
	zval *size_res, *font = NULL;
	zend_string *text;
	zend_long letter_space, line_space, max_width, flag;
	lv_point_t c;

	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(size_res, phplv_ce_lv_point_t)
		Z_PARAM_STR(text)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(font, phplv_ce_lv_font_t)
		Z_PARAM_LONG(letter_space)
		Z_PARAM_LONG(line_space)
		Z_PARAM_LONG(max_width)
		Z_PARAM_LONG(flag)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_point_in(size_res, &c)) {
		RETURN_THROWS();
	}
	lv_text_get_size(&c, ZSTR_VAL(text), font == NULL ? NULL : phplv_handle_ptr(font), (int32_t) letter_space,
		(int32_t) line_space, (int32_t) max_width, (lv_text_flag_t) flag);
	phplv_point_out(size_res, &c);
}

/* The six metrics: the struct's fields (lv_font.h, struct _lv_font_t), read from it each time through this handler
 * and never cached, so a size TinyTTF changes is read as it is now; 0 for a handle holding NULL, as pointer()
 * answers. */
static zend_object_handlers phplv_font_handlers;
static zend_object *(*phplv_font_create_handle)(zend_class_entry *ce);

static zval *phplv_font_read_property(zend_object *obj, zend_string *name, int type, void **cache_slot, zval *rv)
{
	const lv_font_t *font = phplv_handle_from(obj)->ptr;

	if (zend_string_equals_literal(name, "line_height")) {
		ZVAL_LONG(rv, font == NULL ? 0 : font->line_height);
		return rv;
	}
	if (zend_string_equals_literal(name, "base_line")) {
		ZVAL_LONG(rv, font == NULL ? 0 : font->base_line);
		return rv;
	}
	if (zend_string_equals_literal(name, "cap_height")) {
		ZVAL_LONG(rv, font == NULL ? 0 : font->cap_height);
		return rv;
	}
	if (zend_string_equals_literal(name, "x_height")) {
		ZVAL_LONG(rv, font == NULL ? 0 : font->x_height);
		return rv;
	}
	if (zend_string_equals_literal(name, "underline_position")) {
		ZVAL_LONG(rv, font == NULL ? 0 : font->underline_position);
		return rv;
	}
	if (zend_string_equals_literal(name, "underline_thickness")) {
		ZVAL_LONG(rv, font == NULL ? 0 : font->underline_thickness);
		return rv;
	}
	return zend_std_read_property(obj, name, type, cache_slot, rv);
}

static zend_object *phplv_font_create_object(zend_class_entry *ce)
{
	zend_object *obj = phplv_font_create_handle(ce);
	static bool ready = false;

	if (!ready) {
		memcpy(&phplv_font_handlers, obj->handlers, sizeof(zend_object_handlers));
		phplv_font_handlers.read_property = phplv_font_read_property;
		ready = true;
	}
	obj->handlers = &phplv_font_handlers;
	return obj;
}

void phplv_register_font(int module_number)
{
	phplv_ce_lv_font_t = register_class_lv_font_t();
	phplv_handle_setup(phplv_ce_lv_font_t);
	phplv_font_create_handle = phplv_ce_lv_font_t->create_object;
	phplv_ce_lv_font_t->create_object = phplv_font_create_object;
	phplv_ce_lv_font_info_t = register_class_lv_font_info_t();
	phplv_struct_setup(phplv_ce_lv_font_info_t);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
