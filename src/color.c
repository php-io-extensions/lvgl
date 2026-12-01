#include "runtime.h"
#include "../stubs/lv_color_arginfo.h"

zend_class_entry *phplv_ce_lv_color_t;
zend_class_entry *phplv_ce_lv_color32_t;
zend_class_entry *phplv_ce_lv_color16_t;
zend_class_entry *phplv_ce_lv_color_hsv_t;
zend_class_entry *phplv_ce_lv_grad_dsc_t;

static bool phplv_rgb_in(zval *obj, zend_long *r, zend_long *g, zend_long *b)
{
	return phplv_prop_long(obj, "red", r) && phplv_prop_long(obj, "green", g) && phplv_prop_long(obj, "blue", b);
}

bool phplv_color_in(zval *obj, lv_color_t *out)
{
	zend_long r, g, b;

	if (!phplv_rgb_in(obj, &r, &g, &b)) {
		return false;
	}
	out->red = (uint8_t) r;
	out->green = (uint8_t) g;
	out->blue = (uint8_t) b;
	return true;
}

void phplv_color_new(zval *rv, lv_color_t in)
{
	object_init_ex(rv, phplv_ce_lv_color_t);
	phplv_set_long(rv, "blue", in.blue);
	phplv_set_long(rv, "green", in.green);
	phplv_set_long(rv, "red", in.red);
}

bool phplv_color32_in(zval *obj, lv_color32_t *out)
{
	zend_long r, g, b, a;

	if (!phplv_rgb_in(obj, &r, &g, &b) || !phplv_prop_long(obj, "alpha", &a)) {
		return false;
	}
	out->red = (uint8_t) r;
	out->green = (uint8_t) g;
	out->blue = (uint8_t) b;
	out->alpha = (uint8_t) a;
	return true;
}

void phplv_color32_out(zval *obj, lv_color32_t in)
{
	phplv_set_long(obj, "blue", in.blue);
	phplv_set_long(obj, "green", in.green);
	phplv_set_long(obj, "red", in.red);
	phplv_set_long(obj, "alpha", in.alpha);
}

void phplv_color32_new(zval *rv, lv_color32_t in)
{
	object_init_ex(rv, phplv_ce_lv_color32_t);
	phplv_color32_out(rv, in);
}

bool phplv_color16_in(zval *obj, lv_color16_t *out)
{
	zend_long r, g, b;

	if (!phplv_rgb_in(obj, &r, &g, &b)) {
		return false;
	}
	out->red = (uint16_t) r;
	out->green = (uint16_t) g;
	out->blue = (uint16_t) b;
	return true;
}

void phplv_color16_out(zval *obj, lv_color16_t in)
{
	phplv_set_long(obj, "blue", in.blue);
	phplv_set_long(obj, "green", in.green);
	phplv_set_long(obj, "red", in.red);
}

void phplv_color_hsv_new(zval *rv, lv_color_hsv_t in)
{
	object_init_ex(rv, phplv_ce_lv_color_hsv_t);
	phplv_set_long(rv, "h", in.h);
	phplv_set_long(rv, "s", in.s);
	phplv_set_long(rv, "v", in.v);
}

/* lv_grad_dsc_t: the C struct inside the PHP object, zeroed by new. */
typedef struct {
	lv_grad_dsc_t grad;
	zend_object std;
} phplv_grad;

static zend_object_handlers phplv_grad_handlers;

static zend_object *phplv_grad_create(zend_class_entry *ce)
{
	phplv_grad *intern = zend_object_alloc(sizeof(phplv_grad), ce);

	memset(&intern->grad, 0, sizeof(intern->grad));
	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = &phplv_grad_handlers;
	return &intern->std;
}

lv_grad_dsc_t *phplv_grad_ptr(zval *obj)
{
	return &((phplv_grad *) ((char *) Z_OBJ_P(obj) - XtOffsetOf(phplv_grad, std)))->grad;
}

void phplv_grad_new(zval *rv, const lv_grad_dsc_t *in)
{
	object_init_ex(rv, phplv_ce_lv_grad_dsc_t);
	*phplv_grad_ptr(rv) = *in;
}

ZEND_FUNCTION(lv_color_format_get_bpp)
{
	zend_long cf;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(cf)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_color_format_get_bpp((lv_color_format_t) cf));
}

ZEND_FUNCTION(lv_color_format_get_size)
{
	zend_long cf;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(cf)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_color_format_get_size((lv_color_format_t) cf));
}

ZEND_FUNCTION(lv_color_format_has_alpha)
{
	zend_long src_cf;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(src_cf)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_BOOL(lv_color_format_has_alpha((lv_color_format_t) src_cf));
}

ZEND_FUNCTION(lv_color_to_32)
{
	zval *color;
	lv_color_t c_color;
	zend_long opa;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
		Z_PARAM_LONG(opa)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	phplv_color32_new(return_value, lv_color_to_32(c_color, (lv_opa_t) opa));
}

ZEND_FUNCTION(lv_color_to_int)
{
	zval *c;
	lv_color_t c_c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(c, &c_c)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_color_to_int(c_c));
}

ZEND_FUNCTION(lv_color_eq)
{
	zval *c1;
	lv_color_t c_c1;
	zval *c2;
	lv_color_t c_c2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(c1, phplv_ce_lv_color_t)
		Z_PARAM_OBJECT_OF_CLASS(c2, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(c1, &c_c1)) {
		RETURN_THROWS();
	}
	if (!phplv_color_in(c2, &c_c2)) {
		RETURN_THROWS();
	}
	RETVAL_BOOL(lv_color_eq(c_c1, c_c2));
}

ZEND_FUNCTION(lv_color32_eq)
{
	zval *c1;
	lv_color32_t c_c1;
	zval *c2;
	lv_color32_t c_c2;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(c1, phplv_ce_lv_color32_t)
		Z_PARAM_OBJECT_OF_CLASS(c2, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color32_in(c1, &c_c1)) {
		RETURN_THROWS();
	}
	if (!phplv_color32_in(c2, &c_c2)) {
		RETURN_THROWS();
	}
	RETVAL_BOOL(lv_color32_eq(c_c1, c_c2));
}

ZEND_FUNCTION(lv_color_hex)
{
	zend_long c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(c)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_new(return_value, lv_color_hex((uint32_t) c));
}

ZEND_FUNCTION(lv_color_make)
{
	zend_long r;
	zend_long g;
	zend_long b;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(r)
		Z_PARAM_LONG(g)
		Z_PARAM_LONG(b)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_new(return_value, lv_color_make((uint8_t) r, (uint8_t) g, (uint8_t) b));
}

ZEND_FUNCTION(lv_color32_make)
{
	zend_long r;
	zend_long g;
	zend_long b;
	zend_long a;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(r)
		Z_PARAM_LONG(g)
		Z_PARAM_LONG(b)
		Z_PARAM_LONG(a)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color32_new(return_value, lv_color32_make((uint8_t) r, (uint8_t) g, (uint8_t) b, (uint8_t) a));
}

ZEND_FUNCTION(lv_color_hex3)
{
	zend_long c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(c)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_new(return_value, lv_color_hex3((uint32_t) c));
}

ZEND_FUNCTION(lv_color_to_u16)
{
	zval *color;
	lv_color_t c_color;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_color_to_u16(c_color));
}

ZEND_FUNCTION(lv_color_to_u32)
{
	zval *color;
	lv_color_t c_color;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_color_to_u32(c_color));
}

ZEND_FUNCTION(lv_color_16_16_mix)
{
	zend_long c1;
	zend_long c2;
	zend_long mix;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(c1)
		Z_PARAM_LONG(c2)
		Z_PARAM_LONG(mix)
	ZEND_PARSE_PARAMETERS_END();

	RETVAL_LONG((zend_long) lv_color_16_16_mix((uint16_t) c1, (uint16_t) c2, (uint8_t) mix));
}

ZEND_FUNCTION(lv_color_lighten)
{
	zval *c;
	lv_color_t c_c;
	zend_long lvl;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color_t)
		Z_PARAM_LONG(lvl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(c, &c_c)) {
		RETURN_THROWS();
	}
	phplv_color_new(return_value, lv_color_lighten(c_c, (lv_opa_t) lvl));
}

ZEND_FUNCTION(lv_color_darken)
{
	zval *c;
	lv_color_t c_c;
	zend_long lvl;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color_t)
		Z_PARAM_LONG(lvl)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(c, &c_c)) {
		RETURN_THROWS();
	}
	phplv_color_new(return_value, lv_color_darken(c_c, (lv_opa_t) lvl));
}

ZEND_FUNCTION(lv_color_hsv_to_rgb)
{
	zend_long h;
	zend_long s;
	zend_long v;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(h)
		Z_PARAM_LONG(s)
		Z_PARAM_LONG(v)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_new(return_value, lv_color_hsv_to_rgb((uint16_t) h, (uint8_t) s, (uint8_t) v));
}

ZEND_FUNCTION(lv_color_rgb_to_hsv)
{
	zend_long r8;
	zend_long g8;
	zend_long b8;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(r8)
		Z_PARAM_LONG(g8)
		Z_PARAM_LONG(b8)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_hsv_new(return_value, lv_color_rgb_to_hsv((uint8_t) r8, (uint8_t) g8, (uint8_t) b8));
}

ZEND_FUNCTION(lv_color_to_hsv)
{
	zval *color;
	lv_color_t c_color;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(color, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(color, &c_color)) {
		RETURN_THROWS();
	}
	phplv_color_hsv_new(return_value, lv_color_to_hsv(c_color));
}

ZEND_FUNCTION(lv_color_white)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_color_new(return_value, lv_color_white());
}

ZEND_FUNCTION(lv_color_black)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phplv_color_new(return_value, lv_color_black());
}

ZEND_FUNCTION(lv_color_premultiply)
{
	zval *c;
	lv_color32_t c_c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color32_in(c, &c_c)) {
		RETURN_THROWS();
	}
	lv_color_premultiply(&c_c);
	phplv_color32_out(c, c_c);
}

ZEND_FUNCTION(lv_color16_premultiply)
{
	zval *c;
	lv_color16_t c_c;
	zend_long a;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color16_t)
		Z_PARAM_LONG(a)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color16_in(c, &c_c)) {
		RETURN_THROWS();
	}
	lv_color16_premultiply(&c_c, (lv_opa_t) a);
	phplv_color16_out(c, c_c);
}

ZEND_FUNCTION(lv_color_luminance)
{
	zval *c;
	lv_color_t c_c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(c, &c_c)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_color_luminance(c_c));
}

ZEND_FUNCTION(lv_color16_luminance)
{
	zval *c;
	lv_color16_t c_c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color16_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color16_in(c, &c_c)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_color16_luminance(c_c));
}

ZEND_FUNCTION(lv_color32_luminance)
{
	zval *c;
	lv_color32_t c_c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color32_in(c, &c_c)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_color32_luminance(c_c));
}

ZEND_FUNCTION(lv_color_mix)
{
	zval *c1;
	lv_color_t c_c1;
	zval *c2;
	lv_color_t c_c2;
	zend_long mix;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(c1, phplv_ce_lv_color_t)
		Z_PARAM_OBJECT_OF_CLASS(c2, phplv_ce_lv_color_t)
		Z_PARAM_LONG(mix)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(c1, &c_c1)) {
		RETURN_THROWS();
	}
	if (!phplv_color_in(c2, &c_c2)) {
		RETURN_THROWS();
	}
	phplv_color_new(return_value, lv_color_mix(c_c1, c_c2, (uint8_t) mix));
}

ZEND_FUNCTION(lv_color_mix32)
{
	zval *fg;
	lv_color32_t c_fg;
	zval *bg;
	lv_color32_t c_bg;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(fg, phplv_ce_lv_color32_t)
		Z_PARAM_OBJECT_OF_CLASS(bg, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color32_in(fg, &c_fg)) {
		RETURN_THROWS();
	}
	if (!phplv_color32_in(bg, &c_bg)) {
		RETURN_THROWS();
	}
	phplv_color32_new(return_value, lv_color_mix32(c_fg, c_bg));
}

ZEND_FUNCTION(lv_color_mix32_premultiplied)
{
	zval *fg;
	lv_color32_t c_fg;
	zval *bg;
	lv_color32_t c_bg;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(fg, phplv_ce_lv_color32_t)
		Z_PARAM_OBJECT_OF_CLASS(bg, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color32_in(fg, &c_fg)) {
		RETURN_THROWS();
	}
	if (!phplv_color32_in(bg, &c_bg)) {
		RETURN_THROWS();
	}
	phplv_color32_new(return_value, lv_color_mix32_premultiplied(c_fg, c_bg));
}

ZEND_FUNCTION(lv_color_brightness)
{
	zval *c;
	lv_color_t c_c;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(c, phplv_ce_lv_color_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color_in(c, &c_c)) {
		RETURN_THROWS();
	}
	RETVAL_LONG((zend_long) lv_color_brightness(c_c));
}

ZEND_FUNCTION(lv_color_over32)
{
	zval *fg;
	lv_color32_t c_fg;
	zval *bg;
	lv_color32_t c_bg;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(fg, phplv_ce_lv_color32_t)
		Z_PARAM_OBJECT_OF_CLASS(bg, phplv_ce_lv_color32_t)
	ZEND_PARSE_PARAMETERS_END();

	if (!phplv_color32_in(fg, &c_fg)) {
		RETURN_THROWS();
	}
	if (!phplv_color32_in(bg, &c_bg)) {
		RETURN_THROWS();
	}
	phplv_color32_new(return_value, lv_color_over32(c_fg, c_bg));
}

ZEND_FUNCTION(lv_palette_main)
{
	zend_long p;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(p)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_new(return_value, lv_palette_main((lv_palette_t) p));
}

ZEND_FUNCTION(lv_palette_lighten)
{
	zend_long p;
	zend_long lvl;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(p)
		Z_PARAM_LONG(lvl)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_new(return_value, lv_palette_lighten((lv_palette_t) p, (uint8_t) lvl));
}

ZEND_FUNCTION(lv_palette_darken)
{
	zend_long p;
	zend_long lvl;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(p)
		Z_PARAM_LONG(lvl)
	ZEND_PARSE_PARAMETERS_END();

	phplv_color_new(return_value, lv_palette_darken((lv_palette_t) p, (uint8_t) lvl));
}

ZEND_FUNCTION(lv_grad_horizontal_init)
{
	zval *dsc;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_grad_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_grad_horizontal_init(phplv_grad_ptr(dsc));
}

ZEND_FUNCTION(lv_grad_vertical_init)
{
	zval *dsc;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_grad_dsc_t)
	ZEND_PARSE_PARAMETERS_END();

	lv_grad_vertical_init(phplv_grad_ptr(dsc));
}

ZEND_FUNCTION(lv_grad_linear_init)
{
	zval *dsc;
	zend_long from_x;
	zend_long from_y;
	zend_long to_x;
	zend_long to_y;
	zend_long extend;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_grad_dsc_t)
		Z_PARAM_LONG(from_x)
		Z_PARAM_LONG(from_y)
		Z_PARAM_LONG(to_x)
		Z_PARAM_LONG(to_y)
		Z_PARAM_LONG(extend)
	ZEND_PARSE_PARAMETERS_END();

	lv_grad_linear_init(phplv_grad_ptr(dsc), (int32_t) from_x, (int32_t) from_y, (int32_t) to_x, (int32_t) to_y, (lv_grad_extend_t) extend);
}

ZEND_FUNCTION(lv_grad_radial_init)
{
	zval *dsc;
	zend_long center_x;
	zend_long center_y;
	zend_long to_x;
	zend_long to_y;
	zend_long extend;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_grad_dsc_t)
		Z_PARAM_LONG(center_x)
		Z_PARAM_LONG(center_y)
		Z_PARAM_LONG(to_x)
		Z_PARAM_LONG(to_y)
		Z_PARAM_LONG(extend)
	ZEND_PARSE_PARAMETERS_END();

	lv_grad_radial_init(phplv_grad_ptr(dsc), (int32_t) center_x, (int32_t) center_y, (int32_t) to_x, (int32_t) to_y, (lv_grad_extend_t) extend);
}

ZEND_FUNCTION(lv_grad_radial_set_focal)
{
	zval *dsc;
	zend_long center_x;
	zend_long center_y;
	zend_long radius;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_grad_dsc_t)
		Z_PARAM_LONG(center_x)
		Z_PARAM_LONG(center_y)
		Z_PARAM_LONG(radius)
	ZEND_PARSE_PARAMETERS_END();

	lv_grad_radial_set_focal(phplv_grad_ptr(dsc), (int32_t) center_x, (int32_t) center_y, (int32_t) radius);
}

ZEND_FUNCTION(lv_grad_conical_init)
{
	zval *dsc;
	zend_long center_x;
	zend_long center_y;
	zend_long start_angle;
	zend_long end_angle;
	zend_long extend;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_OBJECT_OF_CLASS(dsc, phplv_ce_lv_grad_dsc_t)
		Z_PARAM_LONG(center_x)
		Z_PARAM_LONG(center_y)
		Z_PARAM_LONG(start_angle)
		Z_PARAM_LONG(end_angle)
		Z_PARAM_LONG(extend)
	ZEND_PARSE_PARAMETERS_END();

	lv_grad_conical_init(phplv_grad_ptr(dsc), (int32_t) center_x, (int32_t) center_y, (int32_t) start_angle, (int32_t) end_angle, (lv_grad_extend_t) extend);
}

ZEND_FUNCTION(lv_grad_init_stops)
{
	zval *grad, *item;
	HashTable *colors, *opa = NULL, *fracs = NULL;
	zend_long num_stops;
	lv_color_t c_colors[LV_GRADIENT_MAX_STOPS];
	lv_opa_t c_opa[LV_GRADIENT_MAX_STOPS];
	uint8_t c_fracs[LV_GRADIENT_MAX_STOPS];
	uint32_t n;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_OBJECT_OF_CLASS(grad, phplv_ce_lv_grad_dsc_t)
		Z_PARAM_ARRAY_HT(colors)
		Z_PARAM_ARRAY_HT_OR_NULL(opa)
		Z_PARAM_ARRAY_HT_OR_NULL(fracs)
		Z_PARAM_LONG(num_stops)
	ZEND_PARSE_PARAMETERS_END();

	/* LVGL returns without reading when num_stops is below 2 or past LV_GRADIENT_MAX_STOPS, and otherwise
	 * reads num_stops entries of each array: the copies hold LV_GRADIENT_MAX_STOPS entries, zero past a list. */
	memset(c_colors, 0, sizeof(c_colors));
	memset(c_opa, 0, sizeof(c_opa));
	memset(c_fracs, 0, sizeof(c_fracs));
	n = 0;
	ZEND_HASH_FOREACH_VAL(colors, item) {
		if (n == LV_GRADIENT_MAX_STOPS) {
			break;
		}
		ZVAL_DEREF(item);
		if (Z_TYPE_P(item) != IS_OBJECT || Z_OBJCE_P(item) != phplv_ce_lv_color_t) {
			zend_argument_type_error(2, "must be a list of lv_color_t");
			RETURN_THROWS();
		}
		if (!phplv_color_in(item, &c_colors[n++])) {
			RETURN_THROWS();
		}
	} ZEND_HASH_FOREACH_END();
	n = 0;
	if (opa != NULL) {
		ZEND_HASH_FOREACH_VAL(opa, item) {
			if (n == LV_GRADIENT_MAX_STOPS) {
				break;
			}
			c_opa[n++] = (lv_opa_t) zval_get_long(item);
		} ZEND_HASH_FOREACH_END();
	}
	n = 0;
	if (fracs != NULL) {
		ZEND_HASH_FOREACH_VAL(fracs, item) {
			if (n == LV_GRADIENT_MAX_STOPS) {
				break;
			}
			c_fracs[n++] = (uint8_t) zval_get_long(item);
		} ZEND_HASH_FOREACH_END();
	}
	lv_grad_init_stops(phplv_grad_ptr(grad), c_colors, opa != NULL ? c_opa : NULL, fracs != NULL ? c_fracs : NULL, (int) num_stops);
}

void phplv_register_color(int module_number)
{
	phplv_ce_lv_color_t = register_class_lv_color_t();
	phplv_struct_setup(phplv_ce_lv_color_t);
	phplv_ce_lv_color32_t = register_class_lv_color32_t();
	phplv_struct_setup(phplv_ce_lv_color32_t);
	phplv_ce_lv_color16_t = register_class_lv_color16_t();
	phplv_struct_setup(phplv_ce_lv_color16_t);
	phplv_ce_lv_color_hsv_t = register_class_lv_color_hsv_t();
	phplv_struct_setup(phplv_ce_lv_color_hsv_t);
	phplv_ce_lv_grad_dsc_t = register_class_lv_grad_dsc_t();
	memcpy(&phplv_grad_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	phplv_grad_handlers.offset = XtOffsetOf(phplv_grad, std);
	phplv_grad_handlers.clone_obj = NULL;
	phplv_ce_lv_grad_dsc_t->create_object = phplv_grad_create;
	phplv_ce_lv_grad_dsc_t->default_object_handlers = &phplv_grad_handlers;
	phplv_ce_lv_grad_dsc_t->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}
