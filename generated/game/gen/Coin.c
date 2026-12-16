/* Coin.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Coin_Img[] = "/assets/gfx/coin.png";
Number Coin_TOTAL_LIFESPAN = 25;
Number Coin_OWNER_LIFESPAN = 4;

static const GameVT Coin_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Coin_update,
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
static const As3GcRef Coin_gcRefs[] = {
	{(uint16_t)offsetof(Coin, cameras), 0},
	{(uint16_t)offsetof(Coin, velocity), 0},
	{(uint16_t)offsetof(Coin, acceleration), 0},
	{(uint16_t)offsetof(Coin, drag), 0},
	{(uint16_t)offsetof(Coin, maxVelocity), 0},
	{(uint16_t)offsetof(Coin, scrollFactor), 0},
	{(uint16_t)offsetof(Coin, _point), 0},
	{(uint16_t)offsetof(Coin, _rect), 0},
	{(uint16_t)offsetof(Coin, last), 0},
	{(uint16_t)offsetof(Coin, path), 0},
	{(uint16_t)offsetof(Coin, origin), 0},
	{(uint16_t)offsetof(Coin, offset), 0},
	{(uint16_t)offsetof(Coin, scale), 0},
	{(uint16_t)offsetof(Coin, blend), 0},
	{(uint16_t)offsetof(Coin, framePixels), 0},
	{(uint16_t)offsetof(Coin, _animations), 0},
	{(uint16_t)offsetof(Coin, _curAnim), 0},
	{(uint16_t)offsetof(Coin, _callback), 1},
	{(uint16_t)offsetof(Coin, _pixels), 0},
	{(uint16_t)offsetof(Coin, _flashPoint), 0},
	{(uint16_t)offsetof(Coin, _flashRect), 0},
	{(uint16_t)offsetof(Coin, _flashRect2), 0},
	{(uint16_t)offsetof(Coin, _flashPointZero), 0},
	{(uint16_t)offsetof(Coin, _colorTransform), 0},
	{(uint16_t)offsetof(Coin, _matrix), 0},
	{(uint16_t)offsetof(Coin, owner), 0},
};
const As3Class Coin_class = {
	"Coin", &FlxParticle_class, (void *(*)(void))Coin_new,
	.gvt = &Coin_gvt,
	.gcRefs = Coin_gcRefs,
	.gcRefCount = 26,
};

Coin *Coin_new(void)
{
	if (!Coin_inited)
		Coin_static_init();
	Coin *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Coin_class;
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
	AS3_STORE_FIELD(FlxObject *, self, self->owner, NULL);
	self->justThrown = false;
	self->called = false;
	Coin_ctor(self);
	return self;
}

void Coin_ctor(Coin *self)
{
	SUPER(FlxParticle_ctor((FlxParticle *)self));
	FlxSprite_loadGraphic((FlxSprite *)self, Coin_Img, true, false, 10, 10, false);
	AS3_NN(FlxPoint *, self->maxVelocity)->x = 20;
	AS3_NN(FlxPoint *, self->maxVelocity)->y = 275;
	AS3_NN(FlxPoint *, self->acceleration)->y = 900;
	FlxSprite_addAnimation((FlxSprite *)self, "spin", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7)), 10, true);
	FlxSprite_play((FlxSprite *)self, "spin", false);
	self->elasticity = 0.5;
}

Coin *Coin_drop(Coin *self, FlxSprite *from, FlxObject *owner, bool far_)
{
	Number _t1;
	FlxPoint *_t2;
	FlxPoint *_t3;
	AS3_SELF(self);
	_t1 = ((AS3_NN(FlxSprite *, from)->x + ((Number)(AS3_NN(FlxSprite *, from)->width) / 2)) - 5), V_FlxObject_reset(self, _t1, Math_max(40, (AS3_NN(FlxSprite *, from)->y - 10)));
	self->lifespan = Coin_TOTAL_LIFESPAN;
	if (far_) {
		_t2 = self->velocity, AS3_NN(FlxPoint *, _t2)->x = ((FlxG_random() * 140) - 70);
		AS3_NN(FlxPoint *, self->velocity)->y = (-180);
	} else {
		_t3 = self->velocity, AS3_NN(FlxPoint *, _t3)->x = ((FlxG_random() * 60) - 30);
		AS3_NN(FlxPoint *, self->velocity)->y = (-180);
	}
	self->called = false;
	AS3_STORE_FIELD(FlxObject *, self, self->owner, owner);
	if ((owner != NULL) && as3_is((void *)owner, &Citizen_class)) {
		Citizen_pickNewGoal((Citizen *)(AS3_AS((void *)owner, Citizen)), ((self->x + ((Number)self->width / 2)) + AS3_NN(FlxPoint *, self->velocity)->x));
	}
	return self;
	return NULL;
}

void Coin_update(Coin *self)
{
	Citizen *cit = NULL;
	AS3_SELF(self);
	if (!self->called && (self->lifespan <= (Coin_TOTAL_LIFESPAN - ((Number)Coin_OWNER_LIFESPAN / 2)))) {
		self->justThrown = false;
		cit = AS3_AS((void *)self->owner, Citizen);
		if (cit != NULL) {
			self->called = true;
			self->justThrown = false;
			FlxObject_flicker((FlxObject *)self, 1);
			Citizen_pickNewGoal((Citizen *)cit, (self->x + ((Number)self->width / 2)));
		}
	}
	if ((self->owner != NULL) && (self->lifespan <= (Coin_TOTAL_LIFESPAN - Coin_OWNER_LIFESPAN))) {
		FlxObject_flicker((FlxObject *)self, 1);
		AS3_STORE_FIELD(FlxObject *, self, self->owner, NULL);
	}
	SUPER(FlxParticle_update((FlxParticle *)self));
}

bool Coin_inited;
void Coin_static_init(void)
{
	if (Coin_inited)
		return;
	Coin_inited = true;
	FlxParticle_static_init();
}
