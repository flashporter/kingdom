/* Campfire.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Campfire_CampfireImg[] = "/assets/gfx/campfire.png";
const char Campfire_LightLargeImg[] = "/assets/gfx/light_large.png";
const char Campfire_LightReflectWideImg[] = "/assets/gfx/light_reflect_wide.png";
static const GameVT Campfire_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Light_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)Light_draw,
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
static const As3GcRef Campfire_gcRefs[] = {
	{(uint16_t)offsetof(Campfire, cameras), 0},
	{(uint16_t)offsetof(Campfire, velocity), 0},
	{(uint16_t)offsetof(Campfire, acceleration), 0},
	{(uint16_t)offsetof(Campfire, drag), 0},
	{(uint16_t)offsetof(Campfire, maxVelocity), 0},
	{(uint16_t)offsetof(Campfire, scrollFactor), 0},
	{(uint16_t)offsetof(Campfire, _point), 0},
	{(uint16_t)offsetof(Campfire, _rect), 0},
	{(uint16_t)offsetof(Campfire, last), 0},
	{(uint16_t)offsetof(Campfire, path), 0},
	{(uint16_t)offsetof(Campfire, origin), 0},
	{(uint16_t)offsetof(Campfire, offset), 0},
	{(uint16_t)offsetof(Campfire, scale), 0},
	{(uint16_t)offsetof(Campfire, blend), 0},
	{(uint16_t)offsetof(Campfire, framePixels), 0},
	{(uint16_t)offsetof(Campfire, _animations), 0},
	{(uint16_t)offsetof(Campfire, _curAnim), 0},
	{(uint16_t)offsetof(Campfire, _callback), 1},
	{(uint16_t)offsetof(Campfire, _pixels), 0},
	{(uint16_t)offsetof(Campfire, _flashPoint), 0},
	{(uint16_t)offsetof(Campfire, _flashRect), 0},
	{(uint16_t)offsetof(Campfire, _flashRect2), 0},
	{(uint16_t)offsetof(Campfire, _flashPointZero), 0},
	{(uint16_t)offsetof(Campfire, _colorTransform), 0},
	{(uint16_t)offsetof(Campfire, _matrix), 0},
	{(uint16_t)offsetof(Campfire, beam), 0},
	{(uint16_t)offsetof(Campfire, reflected), 0},
	{(uint16_t)offsetof(Campfire, darkness), 0},
	{(uint16_t)offsetof(Campfire, playstate), 0},
	{(uint16_t)offsetof(Campfire, weather), 0},
};
const As3Class Campfire_class = {
	"Campfire", &Light_class, NULL,
	.gvt = &Campfire_gvt,
	.gcRefs = Campfire_gcRefs,
	.gcRefCount = 30,
};

Campfire *Campfire_new(Number X, Number Y)
{
	if (!Campfire_inited)
		Campfire_static_init();
	Campfire *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Campfire_class;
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
	Campfire_ctor(self, X, Y);
	return self;
}

void Campfire_ctor(Campfire *self, Number X, Number Y)
{
	Y -= 12;
	SUPER(Light_ctor((Light *)self, X, Y));
	AS3_NN(FlxPoint *, self->offset)->x = 16;
	AS3_NN(FlxPoint *, self->offset)->y = 52;
	FlxSprite_loadGraphic((FlxSprite *)self, Campfire_CampfireImg, true, false, 32, 64, false);
	FlxSprite_loadGraphic((FlxSprite *)self->beam, Campfire_LightLargeImg, false, false, 0, 0, false);
	FlxSprite_loadGraphic((FlxSprite *)self->reflected, Campfire_LightReflectWideImg, false, false, 0, 0, false);
	V_FlxSprite_set_color(self->reflected, 0xFFfc8f53u);
	FlxSprite_addAnimation((FlxSprite *)self, "on", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7)), 10, true);
	FlxSprite_addAnimationCallback((FlxSprite *)self, any_fn(self, (void *)Light_dim));
	FlxSprite_play((FlxSprite *)self, "on", false);
	Light_setLight((Light *)self);
}

bool Campfire_inited;
void Campfire_static_init(void)
{
	if (Campfire_inited)
		return;
	Campfire_inited = true;
	Light_static_init();
}
