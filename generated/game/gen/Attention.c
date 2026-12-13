/* Attention.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Attention_Img[] = "/assets/gfx/attention.png";
static const GameVT Attention_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Attention_update,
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
static const As3GcRef Attention_gcRefs[] = {
	{(uint16_t)offsetof(Attention, cameras), 0},
	{(uint16_t)offsetof(Attention, velocity), 0},
	{(uint16_t)offsetof(Attention, acceleration), 0},
	{(uint16_t)offsetof(Attention, drag), 0},
	{(uint16_t)offsetof(Attention, maxVelocity), 0},
	{(uint16_t)offsetof(Attention, scrollFactor), 0},
	{(uint16_t)offsetof(Attention, _point), 0},
	{(uint16_t)offsetof(Attention, _rect), 0},
	{(uint16_t)offsetof(Attention, last), 0},
	{(uint16_t)offsetof(Attention, path), 0},
	{(uint16_t)offsetof(Attention, origin), 0},
	{(uint16_t)offsetof(Attention, offset), 0},
	{(uint16_t)offsetof(Attention, scale), 0},
	{(uint16_t)offsetof(Attention, blend), 0},
	{(uint16_t)offsetof(Attention, framePixels), 0},
	{(uint16_t)offsetof(Attention, _animations), 0},
	{(uint16_t)offsetof(Attention, _curAnim), 0},
	{(uint16_t)offsetof(Attention, _callback), 1},
	{(uint16_t)offsetof(Attention, _pixels), 0},
	{(uint16_t)offsetof(Attention, _flashPoint), 0},
	{(uint16_t)offsetof(Attention, _flashRect), 0},
	{(uint16_t)offsetof(Attention, _flashRect2), 0},
	{(uint16_t)offsetof(Attention, _flashPointZero), 0},
	{(uint16_t)offsetof(Attention, _colorTransform), 0},
	{(uint16_t)offsetof(Attention, _matrix), 0},
	{(uint16_t)offsetof(Attention, citizen), 0},
};
const As3Class Attention_class = {
	"Attention", &FlxParticle_class, (void *(*)(void))Attention_new,
	.gvt = &Attention_gvt,
	.gcRefs = Attention_gcRefs,
	.gcRefCount = 26,
};

Attention *Attention_new(void)
{
	if (!Attention_inited)
		Attention_static_init();
	Attention *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Attention_class;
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
	Attention_ctor(self);
	return self;
}

void Attention_ctor(Attention *self)
{
	SUPER(FlxParticle_ctor((FlxParticle *)self));
	FlxSprite_loadGraphic((FlxSprite *)self, Attention_Img, false, false, 0, 0, false);
	AS3_NN(FlxPoint *, self->maxVelocity)->x = 0;
	AS3_NN(FlxPoint *, self->maxVelocity)->y = 0;
	self->height = 8;
	self->width = 8;
	FlxSprite_set_alpha((FlxSprite *)self, 0.5);
}

void Attention_appearAt(Attention *self, Citizen *at)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(Citizen *, self, self->citizen, at);
	self->y = (AS3_NN(Citizen *, at)->y - 4);
	FlxBasic_revive((FlxBasic *)self);
	self->lifespan = 1;
}

void Attention_update(Attention *self)
{
	AS3_SELF(self);
	self->x = ((AS3_NN(Citizen *, self->citizen)->x + ((Number)(AS3_NN(Citizen *, self->citizen)->width) / 2)) - 4);
	SUPER(FlxParticle_update((FlxParticle *)self));
}

bool Attention_inited;
void Attention_static_init(void)
{
	if (Attention_inited)
		return;
	Attention_inited = true;
	FlxParticle_static_init();
}
