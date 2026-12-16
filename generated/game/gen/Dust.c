/* Dust.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Dust_Img[] = "/assets/gfx/dust.png";
static const GameVT Dust_gvt = {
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
	.FlxObject_reset = (void *)Dust_reset,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Dust_gcRefs[] = {
	{(uint16_t)offsetof(Dust, cameras), 0},
	{(uint16_t)offsetof(Dust, velocity), 0},
	{(uint16_t)offsetof(Dust, acceleration), 0},
	{(uint16_t)offsetof(Dust, drag), 0},
	{(uint16_t)offsetof(Dust, maxVelocity), 0},
	{(uint16_t)offsetof(Dust, scrollFactor), 0},
	{(uint16_t)offsetof(Dust, _point), 0},
	{(uint16_t)offsetof(Dust, _rect), 0},
	{(uint16_t)offsetof(Dust, last), 0},
	{(uint16_t)offsetof(Dust, path), 0},
	{(uint16_t)offsetof(Dust, origin), 0},
	{(uint16_t)offsetof(Dust, offset), 0},
	{(uint16_t)offsetof(Dust, scale), 0},
	{(uint16_t)offsetof(Dust, blend), 0},
	{(uint16_t)offsetof(Dust, framePixels), 0},
	{(uint16_t)offsetof(Dust, _animations), 0},
	{(uint16_t)offsetof(Dust, _curAnim), 0},
	{(uint16_t)offsetof(Dust, _callback), 1},
	{(uint16_t)offsetof(Dust, _pixels), 0},
	{(uint16_t)offsetof(Dust, _flashPoint), 0},
	{(uint16_t)offsetof(Dust, _flashRect), 0},
	{(uint16_t)offsetof(Dust, _flashRect2), 0},
	{(uint16_t)offsetof(Dust, _flashPointZero), 0},
	{(uint16_t)offsetof(Dust, _colorTransform), 0},
	{(uint16_t)offsetof(Dust, _matrix), 0},
};
const As3Class Dust_class = {
	"Dust", &FlxParticle_class, (void *(*)(void))Dust_new,
	.gvt = &Dust_gvt,
	.gcRefs = Dust_gcRefs,
	.gcRefCount = 25,
};

Dust *Dust_new(void)
{
	if (!Dust_inited)
		Dust_static_init();
	Dust *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Dust_class;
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
	Dust_ctor(self);
	return self;
}

void Dust_ctor(Dust *self)
{
	FlxPoint *_t1;
	SUPER(FlxParticle_ctor((FlxParticle *)self));
	FlxSprite_loadGraphic((FlxSprite *)self, Dust_Img, true, false, 0, 0, false);
	FlxSprite_addAnimation((FlxSprite *)self, "fade", LIST(any_num(0), any_num(1), any_num(2), any_num(3)), 5, false);
	_t1 = self->drag, AS3_NN(FlxPoint *, _t1)->x = (AS3_NN(FlxPoint *, self->drag)->y = 20);
}

void Dust_reset(Dust *self, Number X, Number Y)
{
	FlxPoint *_t1;
	FlxPoint *_t2;
	AS3_SELF(self);
	SUPER(FlxObject_reset((FlxObject *)self, X, Y));
	self->x += (((Math_random() < 0.5)) ? 4 : (-4));
	_t1 = self->velocity, AS3_NN(FlxPoint *, _t1)->x = ((Math_random() * 40) - 20);
	_t2 = self->velocity, AS3_NN(FlxPoint *, _t2)->y = (((-(Math_random())) * 20) - 4);
	self->lifespan = 1.0;
	FlxSprite_play((FlxSprite *)self, "fade", true);
}

bool Dust_inited;
void Dust_static_init(void)
{
	if (Dust_inited)
		return;
	Dust_inited = true;
	FlxParticle_static_init();
}
