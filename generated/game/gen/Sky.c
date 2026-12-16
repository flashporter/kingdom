/* Sky.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Sky_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Sky_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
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
static const As3GcRef Sky_gcRefs[] = {
	{(uint16_t)offsetof(Sky, cameras), 0},
	{(uint16_t)offsetof(Sky, velocity), 0},
	{(uint16_t)offsetof(Sky, acceleration), 0},
	{(uint16_t)offsetof(Sky, drag), 0},
	{(uint16_t)offsetof(Sky, maxVelocity), 0},
	{(uint16_t)offsetof(Sky, scrollFactor), 0},
	{(uint16_t)offsetof(Sky, _point), 0},
	{(uint16_t)offsetof(Sky, _rect), 0},
	{(uint16_t)offsetof(Sky, last), 0},
	{(uint16_t)offsetof(Sky, path), 0},
	{(uint16_t)offsetof(Sky, origin), 0},
	{(uint16_t)offsetof(Sky, offset), 0},
	{(uint16_t)offsetof(Sky, scale), 0},
	{(uint16_t)offsetof(Sky, blend), 0},
	{(uint16_t)offsetof(Sky, framePixels), 0},
	{(uint16_t)offsetof(Sky, _animations), 0},
	{(uint16_t)offsetof(Sky, _curAnim), 0},
	{(uint16_t)offsetof(Sky, _callback), 1},
	{(uint16_t)offsetof(Sky, _pixels), 0},
	{(uint16_t)offsetof(Sky, _flashPoint), 0},
	{(uint16_t)offsetof(Sky, _flashRect), 0},
	{(uint16_t)offsetof(Sky, _flashRect2), 0},
	{(uint16_t)offsetof(Sky, _flashPointZero), 0},
	{(uint16_t)offsetof(Sky, _colorTransform), 0},
	{(uint16_t)offsetof(Sky, _matrix), 0},
	{(uint16_t)offsetof(Sky, weather), 0},
};
const As3Class Sky_class = {
	"Sky", &FlxSprite_class, NULL,
	.gvt = &Sky_gvt,
	.gcRefs = Sky_gcRefs,
	.gcRefCount = 26,
};

Sky *Sky_new(Weather *weather)
{
	if (!Sky_inited)
		Sky_static_init();
	Sky *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Sky_class;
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
	self->weatherChanged = 0;
	Sky_ctor(self, weather);
	return self;
}

void Sky_ctor(Sky *self, Weather *weather)
{
	FlxPoint *_t1;
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	AS3_STORE_FIELD(Weather *, self, self->weather, weather);
	_t1 = self->scrollFactor, AS3_NN(FlxPoint *, _t1)->x = (AS3_NN(FlxPoint *, self->scrollFactor)->y = 0);
	FlxSprite_makeGraphic((FlxSprite *)self, FlxG_width, FlxG_height, AS3_UINT(0x00000000), true, NULL);
}

void Sky_update(Sky *self)
{
	AS3_SELF(self);
	if (AS3_NN(Weather *, self->weather)->changed > self->weatherChanged) {
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_gradientOverlay(FlxSprite_get_pixels((FlxSprite *)self), LIST(any_num(AS3_NN(Weather *, self->weather)->sky), any_num(AS3_NN(Weather *, self->weather)->horizon), any_num(AS3_NN(Weather *, self->weather)->haze)), 90, 1);
		self->dirty = true;
		self->weatherChanged = AS3_NN(Weather *, self->weather)->t;
	}
}

bool Sky_inited;
void Sky_static_init(void)
{
	if (Sky_inited)
		return;
	Sky_inited = true;
	FlxSprite_static_init();
}
