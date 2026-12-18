/* Utils.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */
static As3DynSite _dx6; /* a dynamic access's site */
static As3DynSite _dx7; /* a dynamic access's site */
static As3DynSite _dx8; /* a dynamic access's site */
static As3DynSite _dx9; /* a dynamic access's site */
static As3DynSite _dx10; /* a dynamic access's site */
static As3DynSite _dx11; /* a dynamic access's site */
static As3DynSite _dx12; /* a dynamic access's site */
static As3DynSite _dx13; /* a dynamic access's site */
static As3DynSite _dx14; /* a dynamic access's site */
static As3DynSite _dx15; /* a dynamic access's site */

Number Utils_DEG_TO_RAD = NAN;
As3List *Utils_ROMAN_VALUES;
As3List *Utils_ROMAN_LETTERS;

const As3Class Utils_class = {
	"Utils", NULL, (void *(*)(void))Utils_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Utils *Utils_new(void)
{
	if (!Utils_inited)
		Utils_static_init();
	Utils *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Utils_class;
	Utils_ctor(self);
	return self;
}

void Utils_ctor(Utils *self)
{
}

/**
 * Shrinks the hitbox (x,y and offset) of given FlxSprite to the pixels that are actually
 * covered by a greater portion than min{X,Y}Cover of the pixels.
 */
void Utils_shrinkHitbox(FlxSprite *sprite, Number minXCover, Number minYCover)
{
	BitmapData *pix = NULL;
	int32_t x = 0;
	int32_t y = 0;
	int32_t sum = 0;
	int32_t minx = 0;
	int32_t maxx = 0;
	int32_t miny = 0;
	int32_t maxy = 0;
	pix = FlxSprite_get_pixels(sprite);
	sum = 0;
	minx = pix->width;
	maxx = 0;
	miny = pix->height;
	maxy = 0;
	for (x = 0; x < pix->width; x++) {
		sum = 0;
		for (y = 0; y < pix->height; y++) {
			if ((int64_t)(BitmapData_getPixel32((BitmapData *)pix, x, y)) > (int64_t)0x00FFFFFF) {
				sum++;
			}
		}
		if (sum >= (minXCover * pix->height)) {
			minx = AS3_INT(Math_min(minx, x));
			maxx = AS3_INT(Math_max(maxx, x));
		}
	}
	for (y = 0; y < pix->height; y++) {
		sum = 0;
		for (x = 0; x < pix->width; x++) {
			if ((int64_t)(BitmapData_getPixel32((BitmapData *)pix, x, y)) > (int64_t)0x00FFFFFF) {
				sum++;
			}
		}
		if (sum >= (minYCover * pix->width)) {
			miny = AS3_INT(Math_min(miny, y));
			maxy = AS3_INT(Math_max(maxy, y));
		}
	}
	AS3_NN(FlxSprite *, sprite)->width = (Number)(((int64_t)maxx - minx));
	AS3_NN(FlxSprite *, sprite)->height = (Number)(((int64_t)maxy - miny));
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, sprite)->offset)->x = minx;
	AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, sprite)->offset)->y = miny;
	AS3_NN(FlxSprite *, sprite)->x += ((Number)minx / 2);
	AS3_NN(FlxSprite *, sprite)->y += ((Number)miny / 2);
}

As3List *Utils_findRectanglesWithColor(BitmapData *bitmap, uint32_t color)
{
	Rectangle *cur = NULL;
	As3List *rects = NULL;
	int32_t i = 0;
	int32_t j = 0;
	int32_t k = 0;
	rects = Vector_make(List_new(), false);
	for (i = 0; i < bitmap->height; i++) {
		for (j = 0; j < bitmap->width; j++) {
			for (k = 0; (int64_t)k < (int64_t)(AS3_NN(As3List *, rects)->length); k++) {
				cur = ((Rectangle *)List_getObj(rects, k));
				/* If we are in a rect, skip to the right side. */
				if (Rectangle_contains((Rectangle *)cur, j, i)) {
					j = AS3_INT(Rectangle_get_right(cur));
					/* If we are outside of the image, next line. */
					if (j >= bitmap->width) {
						j = 0;
						i++;
					}
				}
			}
			if (BitmapData_getPixel32((BitmapData *)bitmap, j, i) == color) {
				List_push(AS3_NN(As3List *, rects), any_rect((cur = Rectangle_alloc(j, i, 1, 1))));
				/* Traverse to right */
				while (BitmapData_getPixel32((BitmapData *)bitmap, j, i) == color) {
					j++;
				}
				cur->width = (j - cur->x);
				/* Traverse down */
				while (BitmapData_getPixel32((BitmapData *)bitmap, (int32_t)(uint32_t)(((int64_t)j - 1)), i) == color) {
					i++;
				}
				cur->height = (i - cur->y);
				/* Reset I and J */
				j = AS3_INT(Rectangle_get_right(cur));
				i = AS3_INT(cur->y);
			}
		}
	}
	return rects;
	return NULL;
}

/**
 * Replace one color with another in bitmap.
 */
void Utils_replaceColor(BitmapData *bitmap, uint32_t fromColor, uint32_t toColor)
{
	int32_t i = 0;
	int32_t j = 0;
	for (i = 0; i < bitmap->height; i++) {
		for (j = 0; j < bitmap->width; j++) {
			if (BitmapData_getPixel32((BitmapData *)bitmap, j, i) == fromColor) {
				BitmapData_setPixel32((BitmapData *)bitmap, j, i, toColor);
			}
		}
	}
}

/**
 * Fills a bitmap with a gradient with given colors
 */
void Utils_gradientOverlay(BitmapData *bitmap, As3List *colors, Number rotation, int32_t chunks)
{
	Matrix *matrix = NULL;
	Shape *s = NULL;
	As3List *ratios = NULL;
	As3List *alphas = NULL;
	int32_t i = 0;
	Matrix *transform = NULL;
	BitmapData *tempBitmap = NULL;
	BitmapData *_t1;
	Matrix *_t2;
	BitmapData *_t3;
	Matrix *_t4;
	matrix = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
	Matrix_createGradientBox((Matrix *)matrix, ((Number)bitmap->width / chunks), ((Number)bitmap->height / chunks), (rotation * Utils_DEG_TO_RAD), 0, 0);
	s = Shape_new();
	ratios = List_newLength((Number)(List_length(AS3_NN(As3List *, colors))));
	alphas = List_newLength((Number)(List_length(AS3_NN(As3List *, colors))));
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, colors))); i++) {
		List_set(alphas, i, any_num(((Number)(AS3_SHR(AS3_INT(any_to_num(List_get(colors, i))), 24)) / 255)));
		List_set(ratios, i, any_num((((i * (((Number)1 / (((int64_t)(List_length(AS3_NN(As3List *, colors))) - 1)))))) * 255)));
	}
	Graphics_beginGradientFill((Graphics *)(Shape_get_graphics(s)), "linear", colors, alphas, ratios, matrix, "pad", "rgb", 0);
	Graphics_drawRect((Graphics *)(Shape_get_graphics(s)), 0, 0, ((Number)bitmap->width / chunks), ((Number)bitmap->height / chunks));
	if (chunks == 1) {
		_t1 = bitmap, _t2 = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)), DisplayObject_drawOnto((DisplayObject *)s, _t1, false, _t2, false, as3_copy((ColorTransform[]){{1, 1, 1, 1, 0, 0, 0, 0}}, sizeof(ColorTransform)), NULL, NULL, false);
	} else {
		transform = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix));
		tempBitmap = BitmapData_new(AS3_INT(((Number)bitmap->width / chunks)), AS3_INT(((Number)bitmap->height / chunks)), true, AS3_UINT(0x000000));
		_t3 = tempBitmap, _t4 = as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)), DisplayObject_drawOnto((DisplayObject *)s, _t3, false, _t4, false, as3_copy((ColorTransform[]){{1, 1, 1, 1, 0, 0, 0, 0}}, sizeof(ColorTransform)), NULL, NULL, false);
		Matrix_scale((Matrix *)transform, ((Number)bitmap->width / tempBitmap->width), ((Number)bitmap->height / tempBitmap->height));
		BitmapData_draw((BitmapData *)bitmap, (const BitmapData *)tempBitmap, (const Matrix *)transform, NULL, NULL, NULL, false);
	}
}

/**
 * Convert a HSV (hue, saturation, lightness) color space value to an RGB color
 *
 * @param    h Hue degree, between 0 and 359
 * @param    s Saturation, between 0.0 (grey) and 1.0
 * @param    v Value, between 0.0 (black) and 1.0
 *
 * @return 32-bit RGB colour value (0xAARRGGBB)
 */
uint32_t Utils_HSVtoRGB(Number h, Number s, Number v)
{
	uint32_t result = 0;
	Number f = NAN;
	Number p = NAN;
	Number q = NAN;
	Number t = NAN;
	Number _t1;
	if (s == 0.0) {
		result = Utils_getColor32(255, AS3_UINT((v * 255)), AS3_UINT((v * 255)), AS3_UINT((v * 255)));
	} else {
		h = ((Number)h / 60.0);
		f = (_t1 = h, (_t1 - AS3_INT(h)));
		p = (v * ((1.0 - s)));
		q = (v * ((1.0 - (s * f))));
		t = (v * ((1.0 - (s * ((1.0 - f))))));
		switch (AS3_INT(h)) {
		case 0:
			result = Utils_getColor32(255, AS3_UINT((v * 255)), AS3_UINT((t * 255)), AS3_UINT((p * 255)));
			break;
		case 1:
			result = Utils_getColor32(255, AS3_UINT((q * 255)), AS3_UINT((v * 255)), AS3_UINT((p * 255)));
			break;
		case 2:
			result = Utils_getColor32(255, AS3_UINT((p * 255)), AS3_UINT((v * 255)), AS3_UINT((t * 255)));
			break;
		case 3:
			result = Utils_getColor32(255, AS3_UINT((p * 255)), AS3_UINT((q * 255)), AS3_UINT((v * 255)));
			break;
		case 4:
			result = Utils_getColor32(255, AS3_UINT((t * 255)), AS3_UINT((p * 255)), AS3_UINT((v * 255)));
			break;
		case 5:
			result = Utils_getColor32(255, AS3_UINT((v * 255)), AS3_UINT((p * 255)), AS3_UINT((q * 255)));
			break;
		default:
			FlxG_log(any_str("FlxColor Error: HSVtoRGB : Unknown color"));
			;
		}
	}
	return result;
	return 0;
}

Any Utils_RGBtoHSV(uint32_t color)
{
	Any rgb = ANY_NULL;
	Number red = NAN;
	Number green = NAN;
	Number blue = NAN;
	Number min = NAN;
	Number max = NAN;
	Number delta = NAN;
	Number lightness = NAN;
	Number hue = NAN;
	Number saturation = NAN;
	Number delta_r = NAN;
	Number delta_g = NAN;
	Number delta_b = NAN;
	rgb = Utils_getRGB(color);
	red = ((Number)(any_to_num(dyn_get_site(&_dx1, NULL, rgb, "red"))) / 255);
	green = ((Number)(any_to_num(dyn_get_site(&_dx2, NULL, rgb, "green"))) / 255);
	blue = ((Number)(any_to_num(dyn_get_site(&_dx3, NULL, rgb, "blue"))) / 255);
	min = Math_min(Math_min(red, green), blue);
	max = Math_max(Math_max(red, green), blue);
	delta = (max - min);
	lightness = ((Number)((max + min)) / 2);
	/* Grey color, no chroma */
	if (delta == 0) {
		hue = 0;
		saturation = 0;
	} else {
		if (lightness < 0.5) {
			saturation = ((Number)delta / ((max + min)));
		} else {
			saturation = ((Number)delta / (((2 - max) - min)));
		}
		delta_r = ((Number)(((((Number)((max - red)) / 6)) + (((Number)delta / 2)))) / delta);
		delta_g = ((Number)(((((Number)((max - green)) / 6)) + (((Number)delta / 2)))) / delta);
		delta_b = ((Number)(((((Number)((max - blue)) / 6)) + (((Number)delta / 2)))) / delta);
		if (red == max) {
			hue = (delta_b - delta_g);
		} else if (green == max) {
			hue = (((((Number)1 / 3)) + delta_r) - delta_b);
		} else if (blue == max) {
			hue = (((((Number)2 / 3)) + delta_g) - delta_r);
		}
		if (hue < 0) {
			hue += 1;
		}
		if (hue > 1) {
			hue -= 1;
		}
	}
	/* Keep the value with 0 to 359 */
	hue *= 360;
	hue = Math_round(hue);
	/* Testing */
	/* saturation *= 100; */
	/* lightness *= 100; */
	return any_obj(Dict_of(4, "hue", any_num(hue), "saturation", any_num(saturation), "lightness", any_num(lightness), "value", any_num(lightness)));
	return ANY_NULL;
}

uint32_t Utils_interpolateColor(uint32_t color1, uint32_t color2, Number f)
{
	uint32_t a1 = 0;
	uint32_t r1 = 0;
	uint32_t g1 = 0;
	uint32_t b1 = 0;
	uint32_t a2 = 0;
	uint32_t r2 = 0;
	uint32_t g2 = 0;
	uint32_t b2 = 0;
	Number fi = NAN;
	a1 = AS3_SHR((int32_t)(color1), 24);
	r1 = AS3_UINT((AS3_SAR((int32_t)(color1), 16) & 0xFF));
	g1 = AS3_UINT((AS3_SAR((int32_t)(color1), 8) & 0xFF));
	b1 = AS3_UINT(((int32_t)(color1) & 0xFF));
	a2 = AS3_SHR((int32_t)(color2), 24);
	r2 = AS3_UINT((AS3_SAR((int32_t)(color2), 16) & 0xFF));
	g2 = AS3_UINT((AS3_SAR((int32_t)(color2), 8) & 0xFF));
	b2 = AS3_UINT(((int32_t)(color2) & 0xFF));
	fi = ((1 - f));
	a1 = AS3_UINT((((fi * a1)) + ((f * a2))));
	r1 = AS3_UINT((((fi * r1)) + ((f * r2))));
	g1 = AS3_UINT((((fi * g1)) + ((f * g2))));
	b1 = AS3_UINT((((fi * b1)) + ((f * b2))));
	return AS3_UINT((((((int32_t)((uint32_t)(int32_t)(a1) << (24 & 31))) | ((int32_t)((uint32_t)(int32_t)(r1) << (16 & 31)))) | ((int32_t)((uint32_t)(int32_t)(g1) << (8 & 31)))) | (int32_t)(b1)));
	return 0;
}

uint32_t Utils_interpolateColorAndAlpha(uint32_t color1, uint32_t color2, uint32_t steps, uint32_t currentStep)
{
	Any src1 = ANY_NULL;
	Any src2 = ANY_NULL;
	uint32_t a = 0;
	uint32_t r = 0;
	uint32_t g = 0;
	uint32_t b = 0;
	src1 = Utils_getRGB(color1);
	src2 = Utils_getRGB(color2);
	a = AS3_UINT(any_to_num(any_add(any_num((((Number)((((any_to_num(dyn_get_site(&_dx4, NULL, src2, "alpha")) - any_to_num(dyn_get_site(&_dx5, NULL, src1, "alpha")))) * currentStep)) / steps))), dyn_get_site(&_dx6, NULL, src1, "alpha"))));
	r = AS3_UINT(any_to_num(any_add(any_num((((Number)((((any_to_num(dyn_get_site(&_dx7, NULL, src2, "red")) - any_to_num(dyn_get_site(&_dx8, NULL, src1, "red")))) * currentStep)) / steps))), dyn_get_site(&_dx9, NULL, src1, "red"))));
	g = AS3_UINT(any_to_num(any_add(any_num((((Number)((((any_to_num(dyn_get_site(&_dx10, NULL, src2, "green")) - any_to_num(dyn_get_site(&_dx11, NULL, src1, "green")))) * currentStep)) / steps))), dyn_get_site(&_dx12, NULL, src1, "green"))));
	b = AS3_UINT(any_to_num(any_add(any_num((((Number)((((any_to_num(dyn_get_site(&_dx13, NULL, src2, "blue")) - any_to_num(dyn_get_site(&_dx14, NULL, src1, "blue")))) * currentStep)) / steps))), dyn_get_site(&_dx15, NULL, src1, "blue"))));
	return Utils_getColor32(a, r, g, b);
	return 0;
}

/**
 * Return the component parts of a color as an Object with the properties alpha, red, green, blue
 *
 * <p>Alpha will only be set if it exist in the given color (0xAARRGGBB)</p>
 *
 * @param    color in RGB (0xRRGGBB) or ARGB format (0xAARRGGBB)
 *
 * @return Object with properties: alpha, red, green, blue
 */
Any Utils_getRGB(uint32_t color)
{
	uint32_t alpha = 0;
	uint32_t red = 0;
	uint32_t green = 0;
	uint32_t blue = 0;
	alpha = AS3_SHR((int32_t)(color), 24);
	red = AS3_UINT((AS3_SAR((int32_t)(color), 16) & 0xFF));
	green = AS3_UINT((AS3_SAR((int32_t)(color), 8) & 0xFF));
	blue = AS3_UINT(((int32_t)(color) & 0xFF));
	return any_obj(Dict_of(4, "alpha", any_num(alpha), "red", any_num(red), "green", any_num(green), "blue", any_num(blue)));
	return ANY_NULL;
}

/**
 * Given an alpha and 3 color values this will return an integer representation of it
 *
 * @param    alpha    The Alpha value (between 0 and 255)
 * @param    red        The Red channel value (between 0 and 255)
 * @param    green    The Green channel value (between 0 and 255)
 * @param    blue    The Blue channel value (between 0 and 255)
 *
 * @return    A native color value integer (format: 0xAARRGGBB)
 */
uint32_t Utils_getColor32(uint32_t alpha, uint32_t red, uint32_t green, uint32_t blue)
{
	return AS3_UINT((((((int32_t)((uint32_t)(int32_t)(alpha) << (24 & 31))) | ((int32_t)((uint32_t)(int32_t)(red) << (16 & 31)))) | ((int32_t)((uint32_t)(int32_t)(green) << (8 & 31)))) | (int32_t)(blue)));
	return 0;
}

As3List *Utils_explode(FlxSprite *object, FlxGroup *group, Number portion, int32_t gibsize, bool rounded)
{
	As3List *gibs = NULL;
	FlxParticle *gib = NULL;
	int32_t x = 0;
	int32_t y = 0;
	FlxPoint *_t1;
	FlxPoint *_t2;
	int32_t _t3;
	gibs = Vector_make(List_new(), false);
	for (x = 0; x < (AS3_NN(FlxSprite *, object)->framePixels)->width; x += gibsize) {
		for (y = 0; y < (AS3_NN(FlxSprite *, object)->framePixels)->height; y += gibsize) {
			if ((int64_t)(AS3_SHR((int32_t)(BitmapData_getPixel32((BitmapData *)(AS3_NN(FlxSprite *, object)->framePixels), AS3_INT((x + ((Number)gibsize / 2))), AS3_INT((y + ((Number)gibsize / 2))))), 24)) > (int64_t)0) {
				if (FlxG_random() < portion) {
					gib = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)group, &FlxParticle_class), FlxParticle);
					if (((int64_t)(AS3_NN(FlxParticle *, gib)->frameWidth) != (int64_t)gibsize) || ((int64_t)(AS3_NN(FlxParticle *, gib)->frameHeight) != (int64_t)gibsize)) {
						FlxSprite_makeGraphic((FlxSprite *)gib, AS3_UINT(gibsize), AS3_UINT(gibsize), 0, true, NULL);
					}
					FlxBasic_revive((FlxBasic *)gib);
					/* _flashPoint.x = X; */
					/* _flashPoint.y = Y; */
					/* _flashRect2.width = bitmapData.width; */
					/* _flashRect2.height = bitmapData.height; */
					/* gib.framePixels.copyPixels(object._framePixels,rect,point,null,null,true); */
					FlxSprite_stamp((FlxSprite *)gib, object, AS3_INT((-(Number)x)), AS3_INT((-(Number)y)));
					if (rounded) {
						BitmapData_setPixel32((BitmapData *)(AS3_NN(FlxParticle *, gib)->framePixels), 0, 0, 0);
						BitmapData_setPixel32((BitmapData *)(AS3_NN(FlxParticle *, gib)->framePixels), 0, (int32_t)(uint32_t)(((int64_t)gibsize - 1)), 0);
						BitmapData_setPixel32((BitmapData *)(AS3_NN(FlxParticle *, gib)->framePixels), (int32_t)(uint32_t)(((int64_t)gibsize - 1)), 0, 0);
						BitmapData_setPixel32((BitmapData *)(AS3_NN(FlxParticle *, gib)->framePixels), (int32_t)(uint32_t)(((int64_t)gibsize - 1)), (int32_t)(uint32_t)(((int64_t)gibsize - 1)), 0);
					}
					List_push(AS3_NN(As3List *, gibs), any_obj(gib));
					AS3_NN(FlxParticle *, gib)->elasticity = 0.5;
					AS3_NN(FlxParticle *, gib)->lifespan = 7;
					AS3_NN(FlxParticle *, gib)->x = ((AS3_NN(FlxSprite *, object)->x - AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, object)->offset)->x) + x);
					AS3_NN(FlxParticle *, gib)->y = ((AS3_NN(FlxSprite *, object)->y - AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, object)->offset)->y) + y);
					AS3_NN(FlxPoint *, AS3_NN(FlxParticle *, gib)->acceleration)->y = 900;
					_t1 = AS3_NN(FlxParticle *, gib)->velocity, AS3_NN(FlxPoint *, _t1)->x = ((FlxG_random() * 80) - 40);
					_t2 = AS3_NN(FlxParticle *, gib)->velocity, AS3_NN(FlxPoint *, _t2)->y = (_t3 = (-130), (_t3 - (FlxG_random() * 30)));
				}
			}
		}
	}
	return gibs;
	return NULL;
}

/**
 * Returns a roman numeral string
 */
const char *Utils_toRoman(int32_t n)
{
	const char *s = NULL;
	int32_t i = 0;
	int32_t c = 0;
	s = "";
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, Utils_ROMAN_LETTERS))); i++) {
		c = AS3_INT(as3_floor(((Number)n / (any_to_num(List_get(Utils_ROMAN_VALUES, i))))));
		n = AS3_INT((n - (c * any_to_num(List_get(Utils_ROMAN_VALUES, i)))));
		while (c > 0) {
			s = AS3_CAT(as3_str_add_any(s, List_get(Utils_ROMAN_LETTERS, i)));
			c--;
		}
	}
	return s;
	return NULL;
}

bool Utils_inited;
void Utils_static_init(void)
{
	if (Utils_inited)
		return;
	Utils_inited = true;
	Utils_DEG_TO_RAD = ((Number)Math_PI / 180);
	Utils_ROMAN_VALUES = LIST(any_num(1000), any_num(900), any_num(500), any_num(400), any_num(100), any_num(90), any_num(50), any_num(40), any_num(10), any_num(9), any_num(5), any_num(4), any_num(1));
	Utils_ROMAN_LETTERS = LIST(any_str("M"), any_str("CM"), any_str("D"), any_str("CD"), any_str("C"), any_str("XC"), any_str("L"), any_str("XL"), any_str("X"), any_str("IX"), any_str("V"), any_str("IV"), any_str("I"));
}
