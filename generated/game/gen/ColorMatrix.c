/* com/quasimondo/geom/ColorMatrix.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */

As3List *ColorMatrix_COLOR_DEFICIENCY_TYPES;
Number ColorMatrix_LUMA_R = 0.212671;
Number ColorMatrix_LUMA_G = 0.71516;
Number ColorMatrix_LUMA_B = 0.072169;
Number ColorMatrix_LUMA_R2 = 0.3086;
Number ColorMatrix_LUMA_G2 = 0.6094;
Number ColorMatrix_LUMA_B2 = 0.0820;
Number ColorMatrix_ONETHIRD = NAN;
As3List *ColorMatrix_IDENTITY;
Number ColorMatrix_RAD = NAN;

static const As3GcRef ColorMatrix_gcRefs[] = {
	{(uint16_t)offsetof(ColorMatrix, matrix), 0},
	{(uint16_t)offsetof(ColorMatrix, preHue), 0},
	{(uint16_t)offsetof(ColorMatrix, postHue), 0},
};
const As3Class ColorMatrix_class = {
	"ColorMatrix", NULL, NULL,
	.gcRefs = ColorMatrix_gcRefs,
	.gcRefCount = 3,
};

ColorMatrix *ColorMatrix_new(Any mat)
{
	if (!ColorMatrix_inited)
		ColorMatrix_static_init();
	ColorMatrix *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ColorMatrix_class;
	ColorMatrix_ctor(self, mat);
	return self;
}

/*
 Function: ColorMatrix
 
 Constructor
 
 Parameters:
 
 mat - if omitted matrix gets initialized with an
 identity matrix. Alternatively it can be
 initialized with another ColorMatrix or
 an array (there is currently no check
 if the array is valid. A correct array
 contains 20 elements.)
 
 
 */
void ColorMatrix_ctor(ColorMatrix *self, Any mat)
{
	if (as3_is(any_to_inst(mat), &ColorMatrix_class)) {
		AS3_STORE_FIELD(As3List *, self, self->matrix, ((As3List *)any_to_obj(dyn_callv_site(&_dx2, &ColorMatrix_class, dyn_get_site(&_dx1, &ColorMatrix_class, mat, "matrix"), "concat", 0, NULL))));
	} else if (as3_is(any_to_inst(mat), &As3List_class)) {
		AS3_STORE_FIELD(As3List *, self, self->matrix, ((As3List *)any_to_obj(dyn_callv_site(&_dx3, &ColorMatrix_class, mat, "concat", 0, NULL))));
	} else {
		ColorMatrix_reset((ColorMatrix *)self);
	}
}

/*
 Function: reset
 
 resets the matrix to the neutral identity matrix. Applying this
 matrix to an image will not make any changes to it.
 
 Parameters:
 
 none
 
 Returns:
 
 nothing
 */
void ColorMatrix_reset(ColorMatrix *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->matrix, List_slice(AS3_NN(As3List *, ColorMatrix_IDENTITY), 0, 0x7fffffff));
}

ColorMatrix *ColorMatrix_clone(ColorMatrix *self)
{
	AS3_SELF(self);
	return ColorMatrix_new(any_obj(self->matrix));
	return NULL;
}

void ColorMatrix_invert(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num((-1)), any_num(0), any_num(0), any_num(0), any_num(255), any_num(0), any_num((-1)), any_num(0), any_num(0), any_num(255), any_num(0), any_num(0), any_num((-1)), any_num(0), any_num(255), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

/*
 Function: adjustSaturation
 
 changes the saturation
 
 Parameters:
 
 s - typical values come in the range 0.0 ... 2.0 where
 0.0 means 0% Saturation
 0.5 means 50% Saturation
 1.0 is 100% Saturation (aka no change)
 2.0 is 200% Saturation
 
 Other values outside of this range are possible
 -1.0 will invert the hue but keep the luminance
 
 
 Returns:
 
 nothing
 
 
 */
void ColorMatrix_adjustSaturation(ColorMatrix *self, Number s)
{
	Number sInv = NAN;
	Number irlum = NAN;
	Number iglum = NAN;
	Number iblum = NAN;
	AS3_SELF(self);
	sInv = ((1 - s));
	irlum = ((sInv * ColorMatrix_LUMA_R));
	iglum = ((sInv * ColorMatrix_LUMA_G));
	iblum = ((sInv * ColorMatrix_LUMA_B));
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(((irlum + s))), any_num(iglum), any_num(iblum), any_num(0), any_num(0), any_num(irlum), any_num(((iglum + s))), any_num(iblum), any_num(0), any_num(0), any_num(irlum), any_num(iglum), any_num(((iblum + s))), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

/*
 Function: adjustContrast
 
 changes the contrast
 
 Parameters:
 
 s - typical values come in the range -1.0 ... 1.0 where
 -1.0 means no contrast (grey)
 0 means no change
 1.0 is high contrast
 
 
 
 Returns:
 
 nothing
 
 
 */
void ColorMatrix_adjustContrast(ColorMatrix *self, Number r, Number g, Number b)
{
	AS3_SELF(self);
	if (isnan((Number)g)) {
		g = r;
	}
	if (isnan((Number)b)) {
		b = r;
	}
	r += 1;
	g += 1;
	b += 1;
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(r), any_num(0), any_num(0), any_num(0), any_num(((128 * ((1 - r))))), any_num(0), any_num(g), any_num(0), any_num(0), any_num(((128 * ((1 - g))))), any_num(0), any_num(0), any_num(b), any_num(0), any_num(((128 * ((1 - b))))), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_adjustBrightness(ColorMatrix *self, Number r, Number g, Number b)
{
	AS3_SELF(self);
	if (isnan((Number)g)) {
		g = r;
	}
	if (isnan((Number)b)) {
		b = r;
	}
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(1), any_num(0), any_num(0), any_num(0), any_num(r), any_num(0), any_num(1), any_num(0), any_num(0), any_num(g), any_num(0), any_num(0), any_num(1), any_num(0), any_num(b), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_toGreyscale(ColorMatrix *self, Number r, Number g, Number b)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(r), any_num(g), any_num(b), any_num(0), any_num(0), any_num(r), any_num(g), any_num(b), any_num(0), any_num(0), any_num(r), any_num(g), any_num(b), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_adjustHue(ColorMatrix *self, Number degrees)
{
	Number cos_ = NAN;
	Number sin_ = NAN;
	AS3_SELF(self);
	degrees *= ColorMatrix_RAD;
	cos_ = cos(degrees);
	sin_ = sin(degrees);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(((((ColorMatrix_LUMA_R + ((cos_ * ((1 - ColorMatrix_LUMA_R)))))) + ((sin_ * (-(ColorMatrix_LUMA_R))))))), any_num(((((ColorMatrix_LUMA_G + ((cos_ * (-(ColorMatrix_LUMA_G)))))) + ((sin_ * (-(ColorMatrix_LUMA_G))))))), any_num(((((ColorMatrix_LUMA_B + ((cos_ * (-(ColorMatrix_LUMA_B)))))) + ((sin_ * ((1 - ColorMatrix_LUMA_B))))))), any_num(0), any_num(0), any_num(((((ColorMatrix_LUMA_R + ((cos_ * (-(ColorMatrix_LUMA_R)))))) + ((sin_ * 0.143))))), any_num(((((ColorMatrix_LUMA_G + ((cos_ * ((1 - ColorMatrix_LUMA_G)))))) + ((sin_ * 0.14))))), any_num(((((ColorMatrix_LUMA_B + ((cos_ * (-(ColorMatrix_LUMA_B)))))) + ((sin_ * (-0.283)))))), any_num(0), any_num(0), any_num(((((ColorMatrix_LUMA_R + ((cos_ * (-(ColorMatrix_LUMA_R)))))) + ((sin_ * (-(((1 - ColorMatrix_LUMA_R))))))))), any_num(((((ColorMatrix_LUMA_G + ((cos_ * (-(ColorMatrix_LUMA_G)))))) + ((sin_ * ColorMatrix_LUMA_G))))), any_num(((((ColorMatrix_LUMA_B + ((cos_ * ((1 - ColorMatrix_LUMA_B)))))) + ((sin_ * ColorMatrix_LUMA_B))))), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_rotateHue(ColorMatrix *self, Number degrees)
{
	AS3_SELF(self);
	ColorMatrix_initHue((ColorMatrix *)self);
	ColorMatrix_concat((ColorMatrix *)self, AS3_NN(ColorMatrix *, self->preHue)->matrix);
	ColorMatrix_rotateBlue((ColorMatrix *)self, degrees);
	ColorMatrix_concat((ColorMatrix *)self, AS3_NN(ColorMatrix *, self->postHue)->matrix);
}

void ColorMatrix_luminance2Alpha(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(ColorMatrix_LUMA_R), any_num(ColorMatrix_LUMA_G), any_num(ColorMatrix_LUMA_B), any_num(0), any_num(0)));
}

void ColorMatrix_adjustAlphaContrast(ColorMatrix *self, Number amount)
{
	AS3_SELF(self);
	amount += 1;
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(amount), any_num(((128 * ((1 - amount)))))));
}

void ColorMatrix_colorize(ColorMatrix *self, uint32_t rgb, Number amount)
{
	Number a = NAN;
	Number r = NAN;
	Number g = NAN;
	Number b = NAN;
	Number inv_amount = NAN;
	AS3_SELF(self);
	a = (((Number)(AS3_SAR((int32_t)(rgb), 24)) / 0xFF));
	r = (((Number)(((AS3_SAR((int32_t)(rgb), 16)) & 0xFF)) / 0xFF));
	g = (((Number)(((AS3_SAR((int32_t)(rgb), 8)) & 0xFF)) / 0xFF));
	b = (((Number)(((int32_t)(rgb) & 0xFF)) / 0xFF));
	if (amount == (-1)) {
		amount = a;
	}
	inv_amount = ((1 - amount));
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(((inv_amount + ((((amount * r)) * ColorMatrix_LUMA_R))))), any_num(((((amount * r)) * ColorMatrix_LUMA_G))), any_num(((((amount * r)) * ColorMatrix_LUMA_B))), any_num(0), any_num(0), any_num(((((amount * g)) * ColorMatrix_LUMA_R))), any_num(((inv_amount + ((((amount * g)) * ColorMatrix_LUMA_G))))), any_num(((((amount * g)) * ColorMatrix_LUMA_B))), any_num(0), any_num(0), any_num(((((amount * b)) * ColorMatrix_LUMA_R))), any_num(((((amount * b)) * ColorMatrix_LUMA_G))), any_num(((inv_amount + ((((amount * b)) * ColorMatrix_LUMA_B))))), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_setChannels(ColorMatrix *self, int32_t r, int32_t g, int32_t b, int32_t a)
{
	Number rf = NAN;
	Number gf = NAN;
	Number bf = NAN;
	Number af = NAN;
	AS3_SELF(self);
	rf = ((as3_truthy((((as3_truthy(((((((((r & 1)) == 1))) ? 1 : (as3_truthy((0 + (Number)((((((r & 2)) == 2)))))) ? 1 : 0))) + (Number)((((((r & 4)) == 4)))))) ? 1 : 0)) + (Number)((((((r & 8)) == 8)))))) ? 1 : 0));
	if (rf > 0) {
		rf = (((Number)1 / rf));
	}
	gf = ((as3_truthy((((as3_truthy(((((((((g & 1)) == 1))) ? 1 : (as3_truthy((0 + (Number)((((((g & 2)) == 2)))))) ? 1 : 0))) + (Number)((((((g & 4)) == 4)))))) ? 1 : 0)) + (Number)((((((g & 8)) == 8)))))) ? 1 : 0));
	if (gf > 0) {
		gf = (((Number)1 / gf));
	}
	bf = ((as3_truthy((((as3_truthy(((((((((b & 1)) == 1))) ? 1 : (as3_truthy((0 + (Number)((((((b & 2)) == 2)))))) ? 1 : 0))) + (Number)((((((b & 4)) == 4)))))) ? 1 : 0)) + (Number)((((((b & 8)) == 8)))))) ? 1 : 0));
	if (bf > 0) {
		bf = (((Number)1 / bf));
	}
	af = ((as3_truthy((((as3_truthy(((((((((a & 1)) == 1))) ? 1 : (as3_truthy((0 + (Number)((((((a & 2)) == 2)))))) ? 1 : 0))) + (Number)((((((a & 4)) == 4)))))) ? 1 : 0)) + (Number)((((((a & 8)) == 8)))))) ? 1 : 0));
	if (af > 0) {
		af = (((Number)1 / af));
	}
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(((((((r & 1)) == 1))) ? rf : 0)), any_num(((((((r & 2)) == 2))) ? rf : 0)), any_num(((((((r & 4)) == 4))) ? rf : 0)), any_num(((((((r & 8)) == 8))) ? rf : 0)), any_num(0), any_num(((((((g & 1)) == 1))) ? gf : 0)), any_num(((((((g & 2)) == 2))) ? gf : 0)), any_num(((((((g & 4)) == 4))) ? gf : 0)), any_num(((((((g & 8)) == 8))) ? gf : 0)), any_num(0), any_num(((((((b & 1)) == 1))) ? bf : 0)), any_num(((((((b & 2)) == 2))) ? bf : 0)), any_num(((((((b & 4)) == 4))) ? bf : 0)), any_num(((((((b & 8)) == 8))) ? bf : 0)), any_num(0), any_num(((((((a & 1)) == 1))) ? af : 0)), any_num(((((((a & 2)) == 2))) ? af : 0)), any_num(((((((a & 4)) == 4))) ? af : 0)), any_num(((((((a & 8)) == 8))) ? af : 0)), any_num(0)));
}

void ColorMatrix_blend(ColorMatrix *self, ColorMatrix *mat, Number amount)
{
	Number inv_amount = NAN;
	int32_t i = 0;
	As3List *_t1;
	int32_t _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	AS3_SELF(self);
	inv_amount = ((1 - amount));
	i = 0;
	while (i < 20) {
		_t1 = self->matrix, _t2 = i, _t6 = ((_t4 = ((_t3 = inv_amount, (_t3 * any_to_num(List_get(self->matrix, i))))), (_t4 + ((_t5 = amount, (_t5 * any_to_num(List_get(AS3_NN(ColorMatrix *, mat)->matrix, i)))))))), List_set(_t1, _t2, any_num(_t6));
		i++;
	}
}

void ColorMatrix_average(ColorMatrix *self, Number r, Number g, Number b)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(r), any_num(g), any_num(b), any_num(0), any_num(0), any_num(r), any_num(g), any_num(b), any_num(0), any_num(0), any_num(r), any_num(g), any_num(b), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_threshold(ColorMatrix *self, Number threshold, Number factor)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(((ColorMatrix_LUMA_R * factor))), any_num(((ColorMatrix_LUMA_G * factor))), any_num(((ColorMatrix_LUMA_B * factor))), any_num(0), any_num((((-((factor - 1))) * threshold))), any_num(((ColorMatrix_LUMA_R * factor))), any_num(((ColorMatrix_LUMA_G * factor))), any_num(((ColorMatrix_LUMA_B * factor))), any_num(0), any_num((((-((factor - 1))) * threshold))), any_num(((ColorMatrix_LUMA_R * factor))), any_num(((ColorMatrix_LUMA_G * factor))), any_num(((ColorMatrix_LUMA_B * factor))), any_num(0), any_num((((-((factor - 1))) * threshold))), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_threshold_rgb(ColorMatrix *self, Number threshold, Number factor)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(factor), any_num(0), any_num(0), any_num(0), any_num((((-((factor - 1))) * threshold))), any_num(0), any_num(factor), any_num(0), any_num(0), any_num((((-((factor - 1))) * threshold))), any_num(0), any_num(0), any_num(factor), any_num(0), any_num((((-((factor - 1))) * threshold))), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_desaturate(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(ColorMatrix_LUMA_R), any_num(ColorMatrix_LUMA_G), any_num(ColorMatrix_LUMA_B), any_num(0), any_num(0), any_num(ColorMatrix_LUMA_R), any_num(ColorMatrix_LUMA_G), any_num(ColorMatrix_LUMA_B), any_num(0), any_num(0), any_num(ColorMatrix_LUMA_R), any_num(ColorMatrix_LUMA_G), any_num(ColorMatrix_LUMA_B), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_randomize(ColorMatrix *self, Number amount, bool normalize)
{
	Number inv_amount = NAN;
	Number r1 = NAN;
	Number g1 = NAN;
	Number b1 = NAN;
	Number o1 = NAN;
	Number r2 = NAN;
	Number g2 = NAN;
	Number b2 = NAN;
	Number o2 = NAN;
	Number r3 = NAN;
	Number g3 = NAN;
	Number b3 = NAN;
	Number o3 = NAN;
	Number _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	Number _t6;
	Number _t7;
	Number _t8;
	Number _t9;
	Number _t10;
	Number _t11;
	Number _t12;
	Number _t13;
	Number _t14;
	Number _t15;
	Number _t16;
	Number _t17;
	Number _t18;
	Number _t19;
	Number _t20;
	Number _t21;
	Number _t22;
	Number _t23;
	Number _t24;
	Number _t25;
	Number _t26;
	Number _t27;
	AS3_SELF(self);
	inv_amount = ((1 - amount));
	r1 = ((_t1 = inv_amount, (_t1 + ((_t2 = amount, (_t2 * ((_t3 = Math_random(), (_t3 - Math_random())))))))));
	g1 = ((_t4 = amount, (_t4 * ((_t5 = Math_random(), (_t5 - Math_random()))))));
	b1 = ((_t6 = amount, (_t6 * ((_t7 = Math_random(), (_t7 - Math_random()))))));
	o1 = ((_t8 = ((amount * 0xFF)), (_t8 * ((_t9 = Math_random(), (_t9 - Math_random()))))));
	r2 = ((_t10 = amount, (_t10 * ((_t11 = Math_random(), (_t11 - Math_random()))))));
	g2 = ((_t12 = inv_amount, (_t12 + ((_t13 = amount, (_t13 * ((_t14 = Math_random(), (_t14 - Math_random())))))))));
	b2 = ((_t15 = amount, (_t15 * ((_t16 = Math_random(), (_t16 - Math_random()))))));
	o2 = ((_t17 = ((amount * 0xFF)), (_t17 * ((_t18 = Math_random(), (_t18 - Math_random()))))));
	r3 = ((_t19 = amount, (_t19 * ((_t20 = Math_random(), (_t20 - Math_random()))))));
	g3 = ((_t21 = amount, (_t21 * ((_t22 = Math_random(), (_t22 - Math_random()))))));
	b3 = ((_t23 = inv_amount, (_t23 + ((_t24 = amount, (_t24 * ((_t25 = Math_random(), (_t25 - Math_random())))))))));
	o3 = ((_t26 = ((amount * 0xFF)), (_t26 * ((_t27 = Math_random(), (_t27 - Math_random()))))));
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(r1), any_num(g1), any_num(b1), any_num(0), any_num(o1), any_num(r2), any_num(g2), any_num(b2), any_num(0), any_num(o2), any_num(r3), any_num(g3), any_num(b3), any_num(0), any_num(o3), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
	if (normalize) {
		ColorMatrix_normalize((ColorMatrix *)self);
	}
}

void ColorMatrix_setMultiplicators(ColorMatrix *self, Number red, Number green, Number blue, Number alpha)
{
	As3List *mat = NULL;
	AS3_SELF(self);
	mat = LIST(any_num(red), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(green), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(blue), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(alpha), any_num(0));
	ColorMatrix_concat((ColorMatrix *)self, mat);
}

void ColorMatrix_clearChannels(ColorMatrix *self, bool red, bool green, bool blue, bool alpha)
{
	As3List *_t1;
	As3List *_t2;
	As3List *_t3;
	As3List *_t4;
	Any _t5;
	Any _t6;
	Any _t7;
	Any _t8;
	As3List *_t9;
	As3List *_t10;
	As3List *_t11;
	As3List *_t12;
	Any _t13;
	Any _t14;
	Any _t15;
	Any _t16;
	As3List *_t17;
	As3List *_t18;
	As3List *_t19;
	As3List *_t20;
	Any _t21;
	Any _t22;
	Any _t23;
	Any _t24;
	As3List *_t25;
	As3List *_t26;
	As3List *_t27;
	As3List *_t28;
	Any _t29;
	Any _t30;
	Any _t31;
	Any _t32;
	AS3_SELF(self);
	if (red) {
		_t1 = self->matrix, _t8 = (_t2 = self->matrix, _t7 = (_t3 = self->matrix, _t6 = (_t4 = self->matrix, _t5 = List_set(self->matrix, 4, any_num(0)), List_set(_t4, 3, _t5)), List_set(_t3, 2, _t6)), List_set(_t2, 1, _t7)), List_set(_t1, 0, _t8);
	}
	if (green) {
		_t9 = self->matrix, _t16 = (_t10 = self->matrix, _t15 = (_t11 = self->matrix, _t14 = (_t12 = self->matrix, _t13 = List_set(self->matrix, 9, any_num(0)), List_set(_t12, 8, _t13)), List_set(_t11, 7, _t14)), List_set(_t10, 6, _t15)), List_set(_t9, 5, _t16);
	}
	if (blue) {
		_t17 = self->matrix, _t24 = (_t18 = self->matrix, _t23 = (_t19 = self->matrix, _t22 = (_t20 = self->matrix, _t21 = List_set(self->matrix, 14, any_num(0)), List_set(_t20, 13, _t21)), List_set(_t19, 12, _t22)), List_set(_t18, 11, _t23)), List_set(_t17, 10, _t24);
	}
	if (alpha) {
		_t25 = self->matrix, _t32 = (_t26 = self->matrix, _t31 = (_t27 = self->matrix, _t30 = (_t28 = self->matrix, _t29 = List_set(self->matrix, 19, any_num(0)), List_set(_t28, 18, _t29)), List_set(_t27, 17, _t30)), List_set(_t26, 16, _t31)), List_set(_t25, 15, _t32);
	}
}

void ColorMatrix_thresholdAlpha(ColorMatrix *self, Number threshold, Number factor)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(factor), any_num((((-factor) * threshold)))));
}

void ColorMatrix_averageRGB2Alpha(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(ColorMatrix_ONETHIRD), any_num(ColorMatrix_ONETHIRD), any_num(ColorMatrix_ONETHIRD), any_num(0), any_num(0)));
}

void ColorMatrix_invertAlpha(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num((-1)), any_num(255)));
}

void ColorMatrix_rgb2Alpha(ColorMatrix *self, Number r, Number g, Number b)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(0), any_num(0), any_num(0), any_num(0), any_num(255), any_num(r), any_num(g), any_num(b), any_num(0), any_num(0)));
}

void ColorMatrix_setAlpha(ColorMatrix *self, Number alpha)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(alpha), any_num(0)));
}

ColorMatrixFilter *ColorMatrix_get_filter(ColorMatrix *self)
{
	AS3_SELF(self);
	return ColorMatrixFilter_new(self->matrix);
	return NULL;
}

void ColorMatrix_applyFilter(ColorMatrix *self, BitmapData *bitmapData)
{
	BitmapData *_t1;
	BitmapData *_t2;
	Rectangle _t3;
	Point *_t4;
	ColorMatrixFilter *_t5;
	AS3_SELF(self);
	_t1 = bitmapData, _t2 = bitmapData, _t3 = BitmapData_get_rect(bitmapData), _t4 = Point_alloc(0, 0), _t5 = ColorMatrix_get_filter(self), V_BitmapFilter_applyTo(_t5, _t1, _t2, &_t3, _t4);
}

void ColorMatrix_concat(ColorMatrix *self, As3List *mat)
{
	As3List *temp = NULL;
	int32_t i = 0;
	int32_t x = 0;
	int32_t y = 0;
	As3List *_t1;
	int32_t _t2;
	Number _t3;
	Number _t4;
	As3List *_t5;
	int32_t _t6;
	Number _t7;
	As3List *_t8;
	int32_t _t9;
	Number _t10;
	As3List *_t11;
	int32_t _t12;
	Number _t13;
	As3List *_t14;
	int32_t _t15;
	Number _t16;
	As3List *_t17;
	int32_t _t18;
	Number _t19;
	As3List *_t20;
	int32_t _t21;
	Number _t22;
	As3List *_t23;
	int32_t _t24;
	Number _t25;
	AS3_SELF(self);
	temp = List_new();
	i = 0;
	for (y = 0; y < 4; y++) {
		for (x = 0; x < 5; x++) {
			_t1 = temp, _t2 = (int32_t)(uint32_t)(((int64_t)i + x)), _t25 = (_t22 = (_t16 = (_t10 = (_t4 = (_t3 = any_to_num(List_get(mat, i)), (_t3 * any_to_num(List_get(self->matrix, x)))), (_t4 + (_t7 = any_to_num((_t5 = mat, _t6 = (int32_t)(uint32_t)(((int64_t)i + 1)), List_get(_t5, _t6))), (_t7 * any_to_num((_t8 = self->matrix, _t9 = (int32_t)(uint32_t)(((int64_t)x + 5)), List_get(_t8, _t9))))))), (_t10 + (_t13 = any_to_num((_t11 = mat, _t12 = (int32_t)(uint32_t)(((int64_t)i + 2)), List_get(_t11, _t12))), (_t13 * any_to_num((_t14 = self->matrix, _t15 = (int32_t)(uint32_t)(((int64_t)x + 10)), List_get(_t14, _t15))))))), (_t16 + (_t19 = any_to_num((_t17 = mat, _t18 = (int32_t)(uint32_t)(((int64_t)i + 3)), List_get(_t17, _t18))), (_t19 * any_to_num((_t20 = self->matrix, _t21 = (int32_t)(uint32_t)(((int64_t)x + 15)), List_get(_t20, _t21))))))), (_t22 + (((x == 4) ? any_to_num((_t23 = mat, _t24 = (int32_t)(uint32_t)(((int64_t)i + 4)), List_get(_t23, _t24))) : 0)))), List_set(_t1, _t2, any_num(_t25));
		}
		i += 5;
	}
	AS3_STORE_FIELD(As3List *, self, self->matrix, temp);
}

void ColorMatrix_rotateRed(ColorMatrix *self, Number degrees)
{
	AS3_SELF(self);
	ColorMatrix_rotateColor((ColorMatrix *)self, degrees, 2, 1);
}

void ColorMatrix_rotateGreen(ColorMatrix *self, Number degrees)
{
	AS3_SELF(self);
	ColorMatrix_rotateColor((ColorMatrix *)self, degrees, 0, 2);
}

void ColorMatrix_rotateBlue(ColorMatrix *self, Number degrees)
{
	AS3_SELF(self);
	ColorMatrix_rotateColor((ColorMatrix *)self, degrees, 1, 0);
}

void ColorMatrix_normalize(ColorMatrix *self)
{
	int32_t i = 0;
	Number sum = NAN;
	int32_t j = 0;
	AS3_SELF(self);
	for (i = 0; i < 4; i++) {
		sum = 0;
		for (j = 0; j < 4; j++) {
			sum += (any_to_num(List_get(self->matrix, AS3_INT((((Number)i * 5) + j)))) * any_to_num(List_get(self->matrix, AS3_INT((((Number)i * 5) + j)))));
		}
		sum = ((Number)1 / (Math_sqrt(sum)));
		if (sum != 1) {
			for (j = 0; j < 4; j++) {
				List_set(self->matrix, AS3_INT((((Number)i * 5) + j)), any_num((any_to_num(List_get(self->matrix, AS3_INT((((Number)i * 5) + j)))) * sum)));
			}
		}
	}
}

void ColorMatrix_fitRange(ColorMatrix *self)
{
	int32_t i = 0;
	Number minFactor = NAN;
	Number maxFactor = NAN;
	int32_t j = 0;
	Number range = NAN;
	Number rangeCorrection = NAN;
	Number worstMin = NAN;
	Number worstMax = NAN;
	As3List *_t1;
	int32_t _t2;
	As3List *_t3;
	int32_t _t4;
	Number _t5;
	As3List *_t6;
	int32_t _t7;
	Number _t8;
	As3List *_t9;
	int32_t _t10;
	As3List *_t11;
	int32_t _t12;
	As3List *_t13;
	int32_t _t14;
	Number _t15;
	As3List *_t16;
	int32_t _t17;
	Number _t18;
	As3List *_t19;
	int32_t _t20;
	Number _t21;
	AS3_SELF(self);
	for (i = 0; i < 4; i++) {
		minFactor = 0;
		maxFactor = 0;
		for (j = 0; j < 4; j++) {
			if (any_to_num((_t1 = self->matrix, _t2 = AS3_INT((((Number)i * 5) + j)), List_get(_t1, _t2))) < 0) {
				minFactor = any_to_num((_t5 = minFactor, any_add(any_num(_t5), (_t3 = self->matrix, _t4 = AS3_INT((((Number)i * 5) + j)), List_get(_t3, _t4)))));
			} else {
				maxFactor = any_to_num((_t8 = maxFactor, any_add(any_num(_t8), (_t6 = self->matrix, _t7 = AS3_INT((((Number)i * 5) + j)), List_get(_t6, _t7)))));
			}
		}
		range = ((maxFactor * 255) - (minFactor * 255));
		rangeCorrection = ((Number)255 / range);
		if (rangeCorrection != 1) {
			for (j = 0; j < 4; j++) {
				_t9 = self->matrix, _t10 = AS3_INT((((Number)i * 5) + j)), List_set(_t9, _t10, any_num((any_to_num(List_get(_t9, _t10)) * rangeCorrection)));
			}
		}
		minFactor = 0;
		maxFactor = 0;
		for (j = 0; j < 4; j++) {
			if (any_to_num((_t11 = self->matrix, _t12 = AS3_INT((((Number)i * 5) + j)), List_get(_t11, _t12))) < 0) {
				minFactor = any_to_num((_t15 = minFactor, any_add(any_num(_t15), (_t13 = self->matrix, _t14 = AS3_INT((((Number)i * 5) + j)), List_get(_t13, _t14)))));
			} else {
				maxFactor = any_to_num((_t18 = maxFactor, any_add(any_num(_t18), (_t16 = self->matrix, _t17 = AS3_INT((((Number)i * 5) + j)), List_get(_t16, _t17)))));
			}
		}
		worstMin = (minFactor * 255);
		worstMax = (maxFactor * 255);
		_t19 = self->matrix, _t20 = AS3_INT((((Number)i * 5) + 4)), _t21 = (-(((worstMin + (((worstMax - worstMin)) * 0.5)) - 127.5))), List_set(_t19, _t20, any_num(_t21));
	}
}

void ColorMatrix_shearRed(ColorMatrix *self, Number green, Number blue)
{
	AS3_SELF(self);
	ColorMatrix_shearColor((ColorMatrix *)self, 0, 1, green, 2, blue);
}

void ColorMatrix_shearGreen(ColorMatrix *self, Number red, Number blue)
{
	AS3_SELF(self);
	ColorMatrix_shearColor((ColorMatrix *)self, 1, 0, red, 2, blue);
}

void ColorMatrix_shearBlue(ColorMatrix *self, Number red, Number green)
{
	AS3_SELF(self);
	ColorMatrix_shearColor((ColorMatrix *)self, 2, 0, red, 1, green);
}

void ColorMatrix_applyColorDeficiency(ColorMatrix *self, const char *type)
{
	int _s1;
	const char *_t2;
	AS3_SELF(self);
	_t2 = type;
	_s1 = as3_streq(_t2, "Protanopia") ? 0 : as3_streq(_t2, "Protanomaly") ? 1 : as3_streq(_t2, "Deuteranopia") ? 2 : as3_streq(_t2, "Deuteranomaly") ? 3 : as3_streq(_t2, "Tritanopia") ? 4 : as3_streq(_t2, "Tritanomaly") ? 5 : as3_streq(_t2, "Achromatopsia") ? 6 : as3_streq(_t2, "Achromatomaly") ? 7 : -1;
	switch (_s1) {
	case 0:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.567), any_num(0.433), any_num(0), any_num(0), any_num(0), any_num(0.558), any_num(0.442), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0.242), any_num(0.758), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
	case 1:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.817), any_num(0.183), any_num(0), any_num(0), any_num(0), any_num(0.333), any_num(0.667), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0.125), any_num(0.875), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
	case 2:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.625), any_num(0.375), any_num(0), any_num(0), any_num(0), any_num(0.7), any_num(0.3), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0.3), any_num(0.7), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
	case 3:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.8), any_num(0.2), any_num(0), any_num(0), any_num(0), any_num(0.258), any_num(0.742), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0.142), any_num(0.858), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
	case 4:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.95), any_num(0.05), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0.433), any_num(0.567), any_num(0), any_num(0), any_num(0), any_num(0.475), any_num(0.525), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
	case 5:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.967), any_num(0.033), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0.733), any_num(0.267), any_num(0), any_num(0), any_num(0), any_num(0.183), any_num(0.817), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
	case 6:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.299), any_num(0.587), any_num(0.114), any_num(0), any_num(0), any_num(0.299), any_num(0.587), any_num(0.114), any_num(0), any_num(0), any_num(0.299), any_num(0.587), any_num(0.114), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
	case 7:
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.618), any_num(0.320), any_num(0.062), any_num(0), any_num(0), any_num(0.163), any_num(0.775), any_num(0.062), any_num(0), any_num(0), any_num(0.163), any_num(0.320), any_num(0.516), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		break;
		;
	}
}

void ColorMatrix_RGB2YUV(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.29900), any_num(0.58700), any_num(0.11400), any_num(0), any_num(0), any_num((-0.16874)), any_num((-0.33126)), any_num(0.50000), any_num(0), any_num(128), any_num(0.50000), any_num((-0.41869)), any_num((-0.08131)), any_num(0), any_num(128), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_YUV2RGB(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(1), any_num((-0.000007154783816076815)), any_num(1.4019975662231445), any_num(0), any_num((-179.45477266423404)), any_num(1), any_num((-0.3441331386566162)), any_num((-0.7141380310058594)), any_num(0), any_num(135.45870971679688), any_num(1), any_num(1.7720025777816772), any_num(0.00001542569043522235), any_num(0), any_num((-226.8183044444304)), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

void ColorMatrix_RGB2YIQ(ColorMatrix *self)
{
	AS3_SELF(self);
	ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0.2990), any_num(0.5870), any_num(0.1140), any_num(0), any_num(0), any_num(0.595716), any_num((-0.274453)), any_num((-0.321263)), any_num(0), any_num(128), any_num(0.211456), any_num((-0.522591)), any_num((-0.311135)), any_num(0), any_num(128), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
}

/*
 public function YIQ2RGB():void
 {
 concat([ 1, 			   ,-0.000007154783816076815, 1.4019975662231445    , 0, -179.45477266423404,
 1                 , -0.3441331386566162     , -0.7141380310058594   , 0,  135.45870971679688,
 1                 ,  1.7720025777816772     , 0.00001542569043522235, 0, -226.8183044444304,
 0                 ,  0                      , 0                     , 1,    0  ]);
 
 }
 */
void ColorMatrix_autoDesaturate(ColorMatrix *self, BitmapData *bitmapData, bool stretchLevels, bool outputToBlueOnly)
{
	As3List *histogram = NULL;
	Number sum_r = NAN;
	Number sum_g = NAN;
	Number sum_b = NAN;
	Number min = NAN;
	Number max = NAN;
	bool minFound = false;
	int32_t i = 0;
	Number total = NAN;
	Number offset = NAN;
	Number f = NAN;
	AS3_SELF(self);
	histogram = ((As3List *)any_to_obj(dyn_callv_site(&_dx4, &ColorMatrix_class, any_obj(bitmapData), "histogram", 1, (Any[]){any_rect(as3_copy((Rectangle[]){BitmapData_get_rect(bitmapData)}, sizeof(Rectangle)))})));
	sum_r = 0;
	sum_g = 0;
	sum_b = 0;
	minFound = false;
	for (i = 0; i < 256; i++) {
		sum_r += (any_to_num(dyn_index_in(&ColorMatrix_class, List_get(histogram, 0), any_num(i))) * i);
		sum_g += (any_to_num(dyn_index_in(&ColorMatrix_class, List_get(histogram, 1), any_num(i))) * i);
		sum_b += (any_to_num(dyn_index_in(&ColorMatrix_class, List_get(histogram, 2), any_num(i))) * i);
		if (stretchLevels) {
			if ((!any_eq(dyn_index_in(&ColorMatrix_class, List_get(histogram, 0), any_num(i)), any_num(0)) || !any_eq(dyn_index_in(&ColorMatrix_class, List_get(histogram, 1), any_num(i)), any_num(0))) || !any_eq(dyn_index_in(&ColorMatrix_class, List_get(histogram, 2), any_num(i)), any_num(0))) {
				max = i;
				if (!minFound) {
					min = i;
					minFound = true;
				}
			}
		}
	}
	total = ((sum_r + sum_g) + sum_b);
	if (total == 0) {
		total = 3;
		sum_r = (sum_g = (sum_b = 3));
	}
	sum_r /= total;
	sum_g /= total;
	sum_b /= total;
	offset = 0;
	if (stretchLevels && ((max - min) < 255)) {
		f = ((Number)256 / ((((max - min)) + 1)));
		sum_r *= f;
		sum_g *= f;
		sum_b *= f;
		offset = (-min);
	}
	f = ((Number)1 / (Math_sqrt((((sum_r * sum_r) + (sum_g * sum_g)) + (sum_b * sum_b)))));
	sum_r *= f;
	sum_g *= f;
	sum_b *= f;
	if (!outputToBlueOnly) {
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(sum_r), any_num(sum_g), any_num(sum_b), any_num(0), any_num(offset), any_num(sum_r), any_num(sum_g), any_num(sum_b), any_num(0), any_num(offset), any_num(sum_r), any_num(sum_g), any_num(sum_b), any_num(0), any_num(offset), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
	} else {
		ColorMatrix_concat((ColorMatrix *)self, LIST(any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(sum_r), any_num(sum_g), any_num(sum_b), any_num(0), any_num(offset), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
	}
}

bool ColorMatrix_invertMatrix(ColorMatrix *self)
{
	Matrix3D *coeffs = NULL;
	bool check = false;
	Number tmp1 = NAN;
	Number tmp2 = NAN;
	Number tmp3 = NAN;
	Number tmp4 = NAN;
	AS3_SELF(self);
	coeffs = Matrix3D_new(Vector_make(LIST(any_num(any_to_num(List_get(self->matrix, 0))), any_num(any_to_num(List_get(self->matrix, 1))), any_num(any_to_num(List_get(self->matrix, 2))), any_num(any_to_num(List_get(self->matrix, 3))), any_num(any_to_num(List_get(self->matrix, 5))), any_num(any_to_num(List_get(self->matrix, 6))), any_num(any_to_num(List_get(self->matrix, 7))), any_num(any_to_num(List_get(self->matrix, 8))), any_num(any_to_num(List_get(self->matrix, 10))), any_num(any_to_num(List_get(self->matrix, 11))), any_num(any_to_num(List_get(self->matrix, 12))), any_num(any_to_num(List_get(self->matrix, 13))), any_num(any_to_num(List_get(self->matrix, 15))), any_num(any_to_num(List_get(self->matrix, 16))), any_num(any_to_num(List_get(self->matrix, 17))), any_num(any_to_num(List_get(self->matrix, 18)))), false));
	check = Matrix3D_invert((Matrix3D *)coeffs);
	if (!check) {
		return false;
	}
	List_set(self->matrix, 0, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 0))));
	List_set(self->matrix, 1, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 1))));
	List_set(self->matrix, 2, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 2))));
	List_set(self->matrix, 3, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 3))));
	tmp1 = (-(((((any_to_num(List_get(Matrix3D_get_rawData(coeffs), 0)) * any_to_num(List_get(self->matrix, 4))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 1)) * any_to_num(List_get(self->matrix, 9)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 2)) * any_to_num(List_get(self->matrix, 14)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 3)) * any_to_num(List_get(self->matrix, 15))))));
	List_set(self->matrix, 5, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 4))));
	List_set(self->matrix, 6, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 5))));
	List_set(self->matrix, 7, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 6))));
	List_set(self->matrix, 8, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 7))));
	tmp2 = (-(((((any_to_num(List_get(Matrix3D_get_rawData(coeffs), 4)) * any_to_num(List_get(self->matrix, 4))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 5)) * any_to_num(List_get(self->matrix, 9)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 6)) * any_to_num(List_get(self->matrix, 14)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 7)) * any_to_num(List_get(self->matrix, 15))))));
	List_set(self->matrix, 10, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 8))));
	List_set(self->matrix, 11, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 9))));
	List_set(self->matrix, 12, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 10))));
	List_set(self->matrix, 13, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 11))));
	tmp3 = (-(((((any_to_num(List_get(Matrix3D_get_rawData(coeffs), 8)) * any_to_num(List_get(self->matrix, 4))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 9)) * any_to_num(List_get(self->matrix, 9)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 10)) * any_to_num(List_get(self->matrix, 14)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 11)) * any_to_num(List_get(self->matrix, 15))))));
	List_set(self->matrix, 15, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 12))));
	List_set(self->matrix, 16, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 13))));
	List_set(self->matrix, 17, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 14))));
	List_set(self->matrix, 18, any_num(any_to_num(List_get(Matrix3D_get_rawData(coeffs), 15))));
	tmp4 = (-(((((any_to_num(List_get(Matrix3D_get_rawData(coeffs), 12)) * any_to_num(List_get(self->matrix, 4))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 13)) * any_to_num(List_get(self->matrix, 9)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 14)) * any_to_num(List_get(self->matrix, 14)))) + (any_to_num(List_get(Matrix3D_get_rawData(coeffs), 15)) * any_to_num(List_get(self->matrix, 15))))));
	List_set(self->matrix, 4, any_num(tmp1));
	List_set(self->matrix, 9, any_num(tmp2));
	List_set(self->matrix, 14, any_num(tmp3));
	List_set(self->matrix, 19, any_num(tmp4));
	return true;
	return false;
}

uint32_t ColorMatrix_applyMatrix(ColorMatrix *self, uint32_t rgba)
{
	Number a = NAN;
	Number r = NAN;
	Number g = NAN;
	Number b = NAN;
	int32_t r2 = 0;
	int32_t g2 = 0;
	int32_t b2 = 0;
	int32_t a2 = 0;
	AS3_SELF(self);
	a = ((int32_t)((AS3_SHR((int32_t)(rgba), 24))) & 0xff);
	r = ((int32_t)((AS3_SHR((int32_t)(rgba), 16))) & 0xff);
	g = ((int32_t)((AS3_SHR((int32_t)(rgba), 8))) & 0xff);
	b = ((int32_t)(rgba) & 0xff);
	r2 = AS3_INT(any_to_num(any_add(any_num(((((0.5 + (r * any_to_num(List_get(self->matrix, 0)))) + (g * any_to_num(List_get(self->matrix, 1)))) + (b * any_to_num(List_get(self->matrix, 2)))) + (a * any_to_num(List_get(self->matrix, 3))))), List_get(self->matrix, 4))));
	g2 = AS3_INT(any_to_num(any_add(any_num(((((0.5 + (r * any_to_num(List_get(self->matrix, 5)))) + (g * any_to_num(List_get(self->matrix, 6)))) + (b * any_to_num(List_get(self->matrix, 7)))) + (a * any_to_num(List_get(self->matrix, 8))))), List_get(self->matrix, 9))));
	b2 = AS3_INT(any_to_num(any_add(any_num(((((0.5 + (r * any_to_num(List_get(self->matrix, 10)))) + (g * any_to_num(List_get(self->matrix, 11)))) + (b * any_to_num(List_get(self->matrix, 12)))) + (a * any_to_num(List_get(self->matrix, 13))))), List_get(self->matrix, 14))));
	a2 = AS3_INT(any_to_num(any_add(any_num(((((0.5 + (r * any_to_num(List_get(self->matrix, 15)))) + (g * any_to_num(List_get(self->matrix, 16)))) + (b * any_to_num(List_get(self->matrix, 17)))) + (a * any_to_num(List_get(self->matrix, 18))))), List_get(self->matrix, 19))));
	if (a2 < 0) {
		a2 = 0;
	}
	if (a2 > 255) {
		a2 = 255;
	}
	if (r2 < 0) {
		r2 = 0;
	}
	if (r2 > 255) {
		r2 = 255;
	}
	if (g2 < 0) {
		g2 = 0;
	}
	if (g2 > 255) {
		g2 = 255;
	}
	if (b2 < 0) {
		b2 = 0;
	}
	if (b2 > 255) {
		b2 = 255;
	}
	return AS3_UINT((((((int32_t)((uint32_t)a2 << (24 & 31))) | ((int32_t)((uint32_t)r2 << (16 & 31)))) | ((int32_t)((uint32_t)g2 << (8 & 31)))) | b2));
	return 0;
}

void ColorMatrix_transformVector(ColorMatrix *self, As3List *values)
{
	Number r = NAN;
	Number g = NAN;
	Number b = NAN;
	Number a = NAN;
	AS3_SELF(self);
	if ((int64_t)(AS3_NN(As3List *, values)->length) != (int64_t)4) {
		return;
	}
	r = any_to_num(any_add(any_num(((((any_to_num(List_get(values, 0)) * any_to_num(List_get(self->matrix, 0))) + (any_to_num(List_get(values, 1)) * any_to_num(List_get(self->matrix, 1)))) + (any_to_num(List_get(values, 2)) * any_to_num(List_get(self->matrix, 2)))) + (any_to_num(List_get(values, 3)) * any_to_num(List_get(self->matrix, 3))))), List_get(self->matrix, 4)));
	g = any_to_num(any_add(any_num(((((any_to_num(List_get(values, 0)) * any_to_num(List_get(self->matrix, 5))) + (any_to_num(List_get(values, 1)) * any_to_num(List_get(self->matrix, 6)))) + (any_to_num(List_get(values, 2)) * any_to_num(List_get(self->matrix, 7)))) + (any_to_num(List_get(values, 3)) * any_to_num(List_get(self->matrix, 8))))), List_get(self->matrix, 9)));
	b = any_to_num(any_add(any_num(((((any_to_num(List_get(values, 0)) * any_to_num(List_get(self->matrix, 10))) + (any_to_num(List_get(values, 1)) * any_to_num(List_get(self->matrix, 11)))) + (any_to_num(List_get(values, 2)) * any_to_num(List_get(self->matrix, 12)))) + (any_to_num(List_get(values, 3)) * any_to_num(List_get(self->matrix, 13))))), List_get(self->matrix, 14)));
	a = any_to_num(any_add(any_num(((((any_to_num(List_get(values, 0)) * any_to_num(List_get(self->matrix, 15))) + (any_to_num(List_get(values, 1)) * any_to_num(List_get(self->matrix, 16)))) + (any_to_num(List_get(values, 2)) * any_to_num(List_get(self->matrix, 17)))) + (any_to_num(List_get(values, 3)) * any_to_num(List_get(self->matrix, 18))))), List_get(self->matrix, 19)));
	List_set(values, 0, any_num(r));
	List_set(values, 1, any_num(g));
	List_set(values, 2, any_num(b));
	List_set(values, 3, any_num(a));
}

void ColorMatrix_initHue(ColorMatrix *self)
{
	Number greenRotation = NAN;
	As3List *lum = NULL;
	Number red = NAN;
	Number green = NAN;
	AS3_SELF(self);
	/* var greenRotation:Number = 35.0; */
	greenRotation = 39.182655;
	if (!self->hueInitialized) {
		self->hueInitialized = true;
		AS3_STORE_FIELD(ColorMatrix *, self, self->preHue, ColorMatrix_new(any_obj(NULL)));
		ColorMatrix_rotateRed((ColorMatrix *)self->preHue, 45);
		ColorMatrix_rotateGreen((ColorMatrix *)self->preHue, (-greenRotation));
		lum = LIST(any_num(ColorMatrix_LUMA_R2), any_num(ColorMatrix_LUMA_G2), any_num(ColorMatrix_LUMA_B2), any_num(1.0));
		ColorMatrix_transformVector((ColorMatrix *)self->preHue, lum);
		red = ((Number)(any_to_num(List_get(lum, 0))) / (any_to_num(List_get(lum, 2))));
		green = ((Number)(any_to_num(List_get(lum, 1))) / (any_to_num(List_get(lum, 2))));
		ColorMatrix_shearBlue((ColorMatrix *)self->preHue, red, green);
		AS3_STORE_FIELD(ColorMatrix *, self, self->postHue, ColorMatrix_new(any_obj(NULL)));
		ColorMatrix_shearBlue((ColorMatrix *)self->postHue, (-red), (-green));
		ColorMatrix_rotateGreen((ColorMatrix *)self->postHue, greenRotation);
		ColorMatrix_rotateRed((ColorMatrix *)self->postHue, (-45.0));
	}
}

void ColorMatrix_rotateColor(ColorMatrix *self, Number degrees, int32_t x, int32_t y)
{
	As3List *mat = NULL;
	As3List *_t1;
	Number _t2;
	As3List *_t3;
	Number _t4;
	Number _t5;
	Any _t6;
	As3List *_t7;
	Number _t8;
	Number _t9;
	As3List *_t10;
	Number _t11;
	Number _t12;
	AS3_SELF(self);
	degrees *= ColorMatrix_RAD;
	mat = List_slice(AS3_NN(As3List *, ColorMatrix_IDENTITY), 0, 0x7fffffff);
	_t1 = mat, _t2 = (x + ((Number)x * 5)), _t6 = (_t3 = mat, _t4 = (y + ((Number)y * 5)), _t5 = cos(degrees), List_set(_t3, AS3_INT(_t4), any_num(_t5))), List_set(_t1, AS3_INT(_t2), _t6);
	_t7 = mat, _t8 = (y + ((Number)x * 5)), _t9 = sin(degrees), List_set(_t7, AS3_INT(_t8), any_num(_t9));
	_t10 = mat, _t11 = (x + ((Number)y * 5)), _t12 = (-(sin(degrees))), List_set(_t10, AS3_INT(_t11), any_num(_t12));
	ColorMatrix_concat((ColorMatrix *)self, mat);
}

void ColorMatrix_shearColor(ColorMatrix *self, int32_t x, int32_t y1_, Number d1, int32_t y2, Number d2)
{
	As3List *mat = NULL;
	AS3_SELF(self);
	mat = List_slice(AS3_NN(As3List *, ColorMatrix_IDENTITY), 0, 0x7fffffff);
	List_set(mat, AS3_INT((y1_ + ((Number)x * 5))), any_num(d1));
	List_set(mat, AS3_INT((y2 + ((Number)x * 5))), any_num(d2));
	ColorMatrix_concat((ColorMatrix *)self, mat);
}

const char *ColorMatrix_toString(ColorMatrix *self)
{
	AS3_SELF(self);
	return List_toString(AS3_NN(As3List *, self->matrix));
	return NULL;
}

bool ColorMatrix_inited;
void ColorMatrix_static_init(void)
{
	if (ColorMatrix_inited)
		return;
	ColorMatrix_inited = true;
	ColorMatrix_COLOR_DEFICIENCY_TYPES = LIST(any_str("Protanopia"), any_str("Protanomaly"), any_str("Deuteranopia"), any_str("Deuteranomaly"), any_str("Tritanopia"), any_str("Tritanomaly"), any_str("Achromatopsia"), any_str("Achromatomaly"));
	ColorMatrix_ONETHIRD = ((Number)1 / 3);
	ColorMatrix_IDENTITY = LIST(any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0));
	ColorMatrix_RAD = ((Number)Math_PI / 180);
}
