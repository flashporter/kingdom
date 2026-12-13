/* Splash.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Splash_Img[] = "/assets/gfx/splash.png";
static const GameVT Splash_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxParticle_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_reset = (void *)Splash_reset,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Splash_gcRefs[] = {
	{(uint16_t)offsetof(Splash, cameras), 0},
	{(uint16_t)offsetof(Splash, velocity), 0},
	{(uint16_t)offsetof(Splash, acceleration), 0},
	{(uint16_t)offsetof(Splash, drag), 0},
	{(uint16_t)offsetof(Splash, maxVelocity), 0},
	{(uint16_t)offsetof(Splash, scrollFactor), 0},
	{(uint16_t)offsetof(Splash, _point), 0},
	{(uint16_t)offsetof(Splash, _rect), 0},
	{(uint16_t)offsetof(Splash, last), 0},
	{(uint16_t)offsetof(Splash, path), 0},
	{(uint16_t)offsetof(Splash, origin), 0},
	{(uint16_t)offsetof(Splash, offset), 0},
	{(uint16_t)offsetof(Splash, scale), 0},
	{(uint16_t)offsetof(Splash, blend), 0},
	{(uint16_t)offsetof(Splash, framePixels), 0},
	{(uint16_t)offsetof(Splash, _animations), 0},
	{(uint16_t)offsetof(Splash, _curAnim), 0},
	{(uint16_t)offsetof(Splash, _callback), 1},
	{(uint16_t)offsetof(Splash, _pixels), 0},
	{(uint16_t)offsetof(Splash, _flashPoint), 0},
	{(uint16_t)offsetof(Splash, _flashRect), 0},
	{(uint16_t)offsetof(Splash, _flashRect2), 0},
	{(uint16_t)offsetof(Splash, _flashPointZero), 0},
	{(uint16_t)offsetof(Splash, _colorTransform), 0},
	{(uint16_t)offsetof(Splash, _matrix), 0},
};
const As3Class Splash_class = {
	"Splash", &FlxParticle_class, (void *(*)(void))Splash_new,
	.gvt = &Splash_gvt,
	.gcRefs = Splash_gcRefs,
	.gcRefCount = 25,
};

Splash *Splash_new(void)
{
	if (!Splash_inited)
		Splash_static_init();
	Splash *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Splash_class;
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
	self->lifespan = NAN;
	self->friction = NAN;
	Splash_ctor(self);
	return self;
}

void Splash_ctor(Splash *self)
{
	SUPER(FlxParticle_ctor((FlxParticle *)self));
	FlxSprite_loadGraphic((FlxSprite *)self, Splash_Img, true, false, 0, 0, false);
	FlxSprite_addAnimation((FlxSprite *)self, "splash", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4)), 10, true);
}

void Splash_reset(Splash *self, Number X, Number Y)
{
	AS3_SELF(self);
	SUPER(FlxObject_reset((FlxObject *)self, X, Y));
	self->lifespan = 0.5;
	FlxSprite_play((FlxSprite *)self, "splash", false);
}

bool Splash_inited;
void Splash_static_init(void)
{
	if (Splash_inited)
		return;
	Splash_inited = true;
	FlxParticle_static_init();
}
