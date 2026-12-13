/* Torch.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Torch_TorchImg[] = "/assets/gfx/torch.png";
const char Torch_LightMidImg[] = "/assets/gfx/light_mid.png";
const char Torch_LightReflectSmallImg[] = "/assets/gfx/light_reflect_small.png";
static const GameVT Torch_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Torch_update,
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
static const As3GcRef Torch_gcRefs[] = {
	{(uint16_t)offsetof(Torch, cameras), 0},
	{(uint16_t)offsetof(Torch, velocity), 0},
	{(uint16_t)offsetof(Torch, acceleration), 0},
	{(uint16_t)offsetof(Torch, drag), 0},
	{(uint16_t)offsetof(Torch, maxVelocity), 0},
	{(uint16_t)offsetof(Torch, scrollFactor), 0},
	{(uint16_t)offsetof(Torch, _point), 0},
	{(uint16_t)offsetof(Torch, _rect), 0},
	{(uint16_t)offsetof(Torch, last), 0},
	{(uint16_t)offsetof(Torch, path), 0},
	{(uint16_t)offsetof(Torch, origin), 0},
	{(uint16_t)offsetof(Torch, offset), 0},
	{(uint16_t)offsetof(Torch, scale), 0},
	{(uint16_t)offsetof(Torch, blend), 0},
	{(uint16_t)offsetof(Torch, framePixels), 0},
	{(uint16_t)offsetof(Torch, _animations), 0},
	{(uint16_t)offsetof(Torch, _curAnim), 0},
	{(uint16_t)offsetof(Torch, _callback), 1},
	{(uint16_t)offsetof(Torch, _pixels), 0},
	{(uint16_t)offsetof(Torch, _flashPoint), 0},
	{(uint16_t)offsetof(Torch, _flashRect), 0},
	{(uint16_t)offsetof(Torch, _flashRect2), 0},
	{(uint16_t)offsetof(Torch, _flashPointZero), 0},
	{(uint16_t)offsetof(Torch, _colorTransform), 0},
	{(uint16_t)offsetof(Torch, _matrix), 0},
	{(uint16_t)offsetof(Torch, beam), 0},
	{(uint16_t)offsetof(Torch, reflected), 0},
	{(uint16_t)offsetof(Torch, darkness), 0},
	{(uint16_t)offsetof(Torch, playstate), 0},
	{(uint16_t)offsetof(Torch, weather), 0},
};
const As3Class Torch_class = {
	"Torch", &Light_class, NULL,
	.gvt = &Torch_gvt,
	.gcRefs = Torch_gcRefs,
	.gcRefCount = 30,
};

Torch *Torch_new(Number X, Number Y)
{
	if (!Torch_inited)
		Torch_static_init();
	Torch *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Torch_class;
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
	Torch_ctor(self, X, Y);
	return self;
}

void Torch_ctor(Torch *self, Number X, Number Y)
{
	Y += 8;
	SUPER(Light_ctor((Light *)self, X, Y));
	AS3_NN(FlxPoint *, self->offset)->x = ((Number)self->width / 2);
	AS3_NN(FlxPoint *, self->offset)->y = 8;
	FlxSprite_loadGraphic((FlxSprite *)self, Torch_TorchImg, true, true, 16, 32, false);
	FlxSprite_loadGraphic((FlxSprite *)self->beam, Torch_LightMidImg, false, false, 0, 0, false);
	FlxSprite_loadGraphic((FlxSprite *)self->reflected, Torch_LightReflectSmallImg, false, false, 0, 0, false);
	V_FlxSprite_set_color(self->reflected, 0xFFfc8f53u);
	if (FlxG_random() < 0.5) {
		FlxSprite_addAnimation((FlxSprite *)self, "on", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7)), 6, true);
	} else {
		FlxSprite_addAnimation((FlxSprite *)self, "on", LIST(any_num(8), any_num(9), any_num(10), any_num(11), any_num(12), any_num(13), any_num(14), any_num(15)), 6, true);
	}
	FlxSprite_set_facing((FlxSprite *)self, (((FlxG_random() < 0.5)) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT))));
	FlxSprite_addAnimationCallback((FlxSprite *)self, any_fn(self, (void *)Light_dim));
	FlxSprite_play((FlxSprite *)self, "on", false);
	Light_setLight((Light *)self);
}

void Torch_update(Torch *self)
{
	AS3_SELF(self);
	if ((self->x < (AS3_NN(PlayState *, self->playstate)->kingdomRight + 64)) && (self->x > (AS3_NN(PlayState *, self->playstate)->kingdomLeft - 64))) {
		self->visible = true;
	} else {
		self->visible = false;
	}
	SUPER(Light_update((Light *)self));
}

bool Torch_inited;
void Torch_static_init(void)
{
	if (Torch_inited)
		return;
	Torch_inited = true;
	Light_static_init();
}
