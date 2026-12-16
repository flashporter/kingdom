/* Water.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

int32_t Water_NOISE_BIAS = 100;
Number Water_WIND_RIPPLE_MULTIPLIER = 25;

static const GameVT Water_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Water_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)Water_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_reset = (void *)FlxObject_reset,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Water_gcRefs[] = {
	{(uint16_t)offsetof(Water, cameras), 0},
	{(uint16_t)offsetof(Water, velocity), 0},
	{(uint16_t)offsetof(Water, acceleration), 0},
	{(uint16_t)offsetof(Water, drag), 0},
	{(uint16_t)offsetof(Water, maxVelocity), 0},
	{(uint16_t)offsetof(Water, scrollFactor), 0},
	{(uint16_t)offsetof(Water, _point), 0},
	{(uint16_t)offsetof(Water, _rect), 0},
	{(uint16_t)offsetof(Water, last), 0},
	{(uint16_t)offsetof(Water, path), 0},
	{(uint16_t)offsetof(Water, origin), 0},
	{(uint16_t)offsetof(Water, offset), 0},
	{(uint16_t)offsetof(Water, scale), 0},
	{(uint16_t)offsetof(Water, blend), 0},
	{(uint16_t)offsetof(Water, framePixels), 0},
	{(uint16_t)offsetof(Water, _animations), 0},
	{(uint16_t)offsetof(Water, _curAnim), 0},
	{(uint16_t)offsetof(Water, _callback), 1},
	{(uint16_t)offsetof(Water, _pixels), 0},
	{(uint16_t)offsetof(Water, _flashPoint), 0},
	{(uint16_t)offsetof(Water, _flashRect), 0},
	{(uint16_t)offsetof(Water, _flashRect2), 0},
	{(uint16_t)offsetof(Water, _flashPointZero), 0},
	{(uint16_t)offsetof(Water, _colorTransform), 0},
	{(uint16_t)offsetof(Water, _matrix), 0},
	{(uint16_t)offsetof(Water, rect), 0},
	{(uint16_t)offsetof(Water, zeroPoint), 0},
	{(uint16_t)offsetof(Water, perlinOffset), 0},
	{(uint16_t)offsetof(Water, matrix), 0},
	{(uint16_t)offsetof(Water, transform), 0},
	{(uint16_t)offsetof(Water, noiseRange), 0},
	{(uint16_t)offsetof(Water, displacementFilter), 0},
	{(uint16_t)offsetof(Water, displacementBitmap), 0},
	{(uint16_t)offsetof(Water, lights), 0},
	{(uint16_t)offsetof(Water, weather), 0},
};
const As3Class Water_class = {
	"Water", &FlxSprite_class, NULL,
	.gvt = &Water_gvt,
	.gcRefs = Water_gcRefs,
	.gcRefCount = 35,
};

Water *Water_new(int32_t x, int32_t y, int32_t width, int32_t height, FlxGroup *lights, Weather *weather, uint32_t baseColor, Number reflectivity)
{
	if (!Water_inited)
		Water_static_init();
	Water *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Water_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->mass = NAN;
	self->elasticity = NAN;
	self->angle = NAN;
	self->angularVelocity = NAN;
	self->angularAcceleration = NAN;
	self->angularDrag = NAN;
	self->maxAngular = NAN;
	self->_flickerTimer = NAN;
	self->health = NAN;
	self->pathSpeed = NAN;
	self->pathAngle = NAN;
	self->_frameTimer = NAN;
	AS3_STORE_WB_ANY(self->_callback, ANY_NULL);
	self->_alpha = NAN;
	self->_bakedRotation = NAN;
	self->timer = 0;
	self->weatherChanged = (-1);
	Water_ctor(self, x, y, width, height, lights, weather, baseColor, reflectivity);
	return self;
}

void Water_ctor(Water *self, int32_t x, int32_t y, int32_t width, int32_t height, FlxGroup *lights, Weather *weather, uint32_t baseColor, Number reflectivity)
{
	AS3_STORE_FIELD(Rectangle *, self, self->rect, Rectangle_alloc(0, 0, 480, 160));
	AS3_STORE_FIELD(Point *, self, self->zeroPoint, Point_alloc(0, 0));
	AS3_STORE_FIELD(Point *, self, self->perlinOffset, Point_alloc(0, 0));
	AS3_STORE_FIELD(Matrix *, self, self->matrix, as3_copy((Matrix[]){{1, 0, 0, 1, 0, 0}}, sizeof(Matrix)));
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	/* Set height/width/x/y */
	self->x = x;
	self->y = y;
	self->moves = false;
	AS3_NN(FlxPoint *, self->scrollFactor)->x = 0;
	AS3_STORE_FIELD(ColorTransform *, self, self->transform, as3_copy((ColorTransform[]){{1, 1, 1, reflectivity, 0, 0, 0, 0}}, sizeof(ColorTransform)));
	AS3_STORE_FIELD(Rectangle *, self, self->rect, Rectangle_alloc(0, 0, width, height));
	AS3_STORE_FIELD(BitmapData *, self, self->displacementBitmap, BitmapData_new(width, height, false, 0));
	FlxSprite_makeGraphic((FlxSprite *)self, AS3_UINT(width), AS3_UINT(height), baseColor, false, NULL);
	AS3_STORE_FIELD(FlxGroup *, self, self->lights, lights);
	AS3_STORE_FIELD(Weather *, self, self->weather, weather);
	self->baseColor = baseColor;
	/* This is the filter that makes the reflection ripple */
	AS3_STORE_FIELD(DisplacementMapFilter *, self, self->displacementFilter, DisplacementMapFilter_new(self->displacementBitmap, self->zeroPoint, 1, 2, 256, 256, DisplacementMapFilterMode_COLOR, baseColor, 0.5));
	/* Reduce the range of perlin transform */
}

void Water_update(Water *self)
{
	int32_t rippleScale = 0;
	int32_t xscale = 0;
	int32_t yscale = 0;
	AS3_SELF(self);
	self->timer += FlxG_elapsed;
	if (AS3_NN(Weather *, self->weather)->changed > self->weatherChanged) {
		self->currentBase = AS3_UINT(((int32_t)(0xFF000000u) | (int32_t)(((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(self->baseColor, AS3_NN(Weather *, self->weather)->darknessColor, AS3_NN(Weather *, self->weather)->darkness)))));
		rippleScale = AS3_INT((AS3_NN(Weather *, self->weather)->wind * Water_WIND_RIPPLE_MULTIPLIER));
		xscale = AS3_INT(((Number)rippleScale / 2));
		yscale = rippleScale;
		AS3_STORE_FIELD(ColorTransform *, self, self->noiseRange, as3_copy((ColorTransform[]){{((Number)xscale / 128), ((Number)yscale / 128), 1, 1, ((((int64_t)128 - xscale) + (((Number)((Number)Water_NOISE_BIAS * xscale) / 128)))), ((((int64_t)128 - yscale) + (((Number)((Number)Water_NOISE_BIAS * yscale) / 128)))), 1, 1}}, sizeof(ColorTransform)));
		self->weatherChanged = AS3_NN(Weather *, self->weather)->t;
	}
}

void Water_draw(Water *self)
{
	BitmapData *px = NULL;
	Light *l = NULL;
	int32_t i = 0;
	FlxSprite *_t1;
	Number _t2;
	AS3_SELF(self);
	if (self->timer > 0.1) {
		/* Update the water ripple */
		self->perlinOffset->y += ((Number)1 / 5);
		self->perlinOffset->x = (AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, FlxG_camera)->scroll)->x * 1.5);
		BitmapData_perlinNoise((BitmapData *)self->displacementBitmap, 32, 4, 1, 12312, false, false, AS3_UINT((1 | 2)), true, ((const Point[]){*self->perlinOffset}), 1);
		BitmapData_colorTransform((BitmapData *)self->displacementBitmap, (*self->rect), (const ColorTransform *)self->noiseRange);
		/* Adjust the base color according to the weather. */
		AS3_NN(DisplacementMapFilter *, self->displacementFilter)->color = self->currentBase;
		self->timer = 0;
	}
	px = FlxSprite_get_pixels((FlxSprite *)self);
	Matrix_identity((Matrix *)self->matrix);
	Matrix_scale((Matrix *)self->matrix, 1, (-1));
	FlxObject_getScreenXY((FlxObject *)self, self->_point, NULL);
	Matrix_translate((Matrix *)self->matrix, (-(AS3_NN(FlxPoint *, self->_point)->x)), AS3_NN(FlxPoint *, self->_point)->y);
	/* Clear the reflection */
	BitmapData_fillRect((BitmapData *)px, (*self->rect), self->currentBase);
	(Utils_inited ? (void)0 : Utils_static_init()), Utils_gradientOverlay(px, LIST(any_num(0x00000000), any_num(0x66000000)), 90, 4);
	/* Flip the screen and copy it to the reflection */
	BitmapData_draw((BitmapData *)px, (const BitmapData *)AS3_NN(FlxCamera *, FlxG_camera)->buffer, (const Matrix *)self->matrix, (const ColorTransform *)self->transform, NULL, NULL, false);
	/* Draw the lights */
	for (i = 0; i < AS3_NN(FlxGroup *, self->lights)->length; i++) {
		l = AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, self->lights)->members, i)), Light);
		FlxObject_getScreenXY((FlxObject *)l, self->_point, NULL);
		if ((AS3_NN(Light *, l)->visible && ((-64) < AS3_NN(FlxPoint *, self->_point)->x)) && (AS3_NN(FlxPoint *, self->_point)->x < ((int64_t)FlxG_width + 64))) {
			FlxSprite_set_alpha(AS3_NN(Light *, l)->reflected, (AS3_NN(Weather *, self->weather)->darkness * 0.8));
			_t1 = AS3_NN(Light *, l)->reflected, FlxSprite_set_alpha(_t1, (_t2 = FlxSprite_get_alpha(AS3_NN(Light *, l)->reflected), (_t2 * Math_min(1.0, ((AS3_NN(Weather *, self->weather)->wind * 10))))));
			FlxSprite_drawFrame((FlxSprite *)(AS3_NN(Light *, l)->reflected), false);
			FlxSprite_stamp((FlxSprite *)self, AS3_NN(Light *, l)->reflected, AS3_INT(((AS3_NN(FlxPoint *, self->_point)->x - ((Number)(AS3_NN(FlxSprite *, AS3_NN(Light *, l)->reflected)->width) / 2)) + 4)), AS3_INT((((self->y - AS3_NN(Light *, l)->y)) * 0.3)));
		}
	}
	/* Apply the ripple filter */
	V_BitmapFilter_applyTo(self->displacementFilter, px, px, self->rect, self->zeroPoint);
	self->dirty = true;
	SUPER(FlxSprite_draw((FlxSprite *)self));
}

bool Water_inited;
void Water_static_init(void)
{
	if (Water_inited)
		return;
	Water_inited = true;
	FlxSprite_static_init();
}
