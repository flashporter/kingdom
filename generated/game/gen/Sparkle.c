/* Sparkle.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Sparkle_Img[] = "/assets/gfx/sparkle.png";
static const GameVT Sparkle_gvt = {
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
	.FlxObject_reset = (void *)Sparkle_reset,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Sparkle_gcRefs[] = {
	{(uint16_t)offsetof(Sparkle, cameras), 0},
	{(uint16_t)offsetof(Sparkle, velocity), 0},
	{(uint16_t)offsetof(Sparkle, acceleration), 0},
	{(uint16_t)offsetof(Sparkle, drag), 0},
	{(uint16_t)offsetof(Sparkle, maxVelocity), 0},
	{(uint16_t)offsetof(Sparkle, scrollFactor), 0},
	{(uint16_t)offsetof(Sparkle, _point), 0},
	{(uint16_t)offsetof(Sparkle, _rect), 0},
	{(uint16_t)offsetof(Sparkle, last), 0},
	{(uint16_t)offsetof(Sparkle, path), 0},
	{(uint16_t)offsetof(Sparkle, origin), 0},
	{(uint16_t)offsetof(Sparkle, offset), 0},
	{(uint16_t)offsetof(Sparkle, scale), 0},
	{(uint16_t)offsetof(Sparkle, blend), 0},
	{(uint16_t)offsetof(Sparkle, framePixels), 0},
	{(uint16_t)offsetof(Sparkle, _animations), 0},
	{(uint16_t)offsetof(Sparkle, _curAnim), 0},
	{(uint16_t)offsetof(Sparkle, _callback), 1},
	{(uint16_t)offsetof(Sparkle, _pixels), 0},
	{(uint16_t)offsetof(Sparkle, _flashPoint), 0},
	{(uint16_t)offsetof(Sparkle, _flashRect), 0},
	{(uint16_t)offsetof(Sparkle, _flashRect2), 0},
	{(uint16_t)offsetof(Sparkle, _flashPointZero), 0},
	{(uint16_t)offsetof(Sparkle, _colorTransform), 0},
	{(uint16_t)offsetof(Sparkle, _matrix), 0},
};
const As3Class Sparkle_class = {
	"Sparkle", &FlxParticle_class, (void *(*)(void))Sparkle_new,
	.gvt = &Sparkle_gvt,
	.gcRefs = Sparkle_gcRefs,
	.gcRefCount = 25,
};

Sparkle *Sparkle_new(void)
{
	if (!Sparkle_inited)
		Sparkle_static_init();
	Sparkle *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Sparkle_class;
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
	Sparkle_ctor(self);
	return self;
}

void Sparkle_ctor(Sparkle *self)
{
	SUPER(FlxParticle_ctor((FlxParticle *)self));
	FlxSprite_loadGraphic((FlxSprite *)self, Sparkle_Img, true, false, 0, 0, false);
	FlxSprite_addAnimation((FlxSprite *)self, "splash", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7), any_num(8), any_num(9), any_num(10), any_num(11), any_num(12), any_num(13), any_num(14)), 30, false);
}

void Sparkle_reset(Sparkle *self, Number X, Number Y)
{
	AS3_SELF(self);
	SUPER(FlxObject_reset((FlxObject *)self, X, Y));
	self->lifespan = 1.0;
	FlxSprite_play((FlxSprite *)self, "splash", true);
}

bool Sparkle_inited;
void Sparkle_static_init(void)
{
	if (Sparkle_inited)
		return;
	Sparkle_inited = true;
	FlxParticle_static_init();
}
