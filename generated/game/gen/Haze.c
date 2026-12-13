/* Haze.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Haze_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)Haze_draw,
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
static const As3GcRef Haze_gcRefs[] = {
	{(uint16_t)offsetof(Haze, cameras), 0},
	{(uint16_t)offsetof(Haze, velocity), 0},
	{(uint16_t)offsetof(Haze, acceleration), 0},
	{(uint16_t)offsetof(Haze, drag), 0},
	{(uint16_t)offsetof(Haze, maxVelocity), 0},
	{(uint16_t)offsetof(Haze, scrollFactor), 0},
	{(uint16_t)offsetof(Haze, _point), 0},
	{(uint16_t)offsetof(Haze, _rect), 0},
	{(uint16_t)offsetof(Haze, last), 0},
	{(uint16_t)offsetof(Haze, path), 0},
	{(uint16_t)offsetof(Haze, origin), 0},
	{(uint16_t)offsetof(Haze, offset), 0},
	{(uint16_t)offsetof(Haze, scale), 0},
	{(uint16_t)offsetof(Haze, blend), 0},
	{(uint16_t)offsetof(Haze, framePixels), 0},
	{(uint16_t)offsetof(Haze, _animations), 0},
	{(uint16_t)offsetof(Haze, _curAnim), 0},
	{(uint16_t)offsetof(Haze, _callback), 1},
	{(uint16_t)offsetof(Haze, _pixels), 0},
	{(uint16_t)offsetof(Haze, _flashPoint), 0},
	{(uint16_t)offsetof(Haze, _flashRect), 0},
	{(uint16_t)offsetof(Haze, _flashRect2), 0},
	{(uint16_t)offsetof(Haze, _flashPointZero), 0},
	{(uint16_t)offsetof(Haze, _colorTransform), 0},
	{(uint16_t)offsetof(Haze, _matrix), 0},
	{(uint16_t)offsetof(Haze, weather), 0},
};
const As3Class Haze_class = {
	"Haze", &FlxSprite_class, NULL,
	.gvt = &Haze_gvt,
	.gcRefs = Haze_gcRefs,
	.gcRefCount = 26,
};

Haze *Haze_new(int32_t X, int32_t Y, Weather *weather)
{
	if (!Haze_inited)
		Haze_static_init();
	Haze *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Haze_class;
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
	self->weatherChanged = (-1);
	Haze_ctor(self, X, Y, weather);
	return self;
}

void Haze_ctor(Haze *self, int32_t X, int32_t Y, Weather *weather)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	AS3_STORE_FIELD(Weather *, self, self->weather, weather);
	FlxSprite_makeGraphic((FlxSprite *)self, FlxG_width, FlxG_height, AS3_UINT(0x00000000), false, NULL);
	AS3_NN(FlxPoint *, self->scrollFactor)->x = 0;
}

void Haze_draw(Haze *self)
{
	AS3_SELF(self);
	if (AS3_NN(Weather *, self->weather)->changed > self->weatherChanged) {
		FlxSprite_fill((FlxSprite *)self, 0);
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_gradientOverlay(FlxSprite_get_pixels((FlxSprite *)self), LIST(any_num(((int32_t)(AS3_NN(Weather *, self->weather)->haze) & 0xFFFFFF)), any_num(AS3_NN(Weather *, self->weather)->haze)), 90, 1);
		self->weatherChanged = AS3_NN(Weather *, self->weather)->t;
		self->dirty = true;
	}
	SUPER(FlxSprite_draw((FlxSprite *)self));
}

bool Haze_inited;
void Haze_static_init(void)
{
	if (Haze_inited)
		return;
	Haze_inited = true;
	FlxSprite_static_init();
}
