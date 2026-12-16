/* Troll.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Troll_Img[] = "/assets/gfx/troll.png";
const char Troll_ImgBig[] = "/assets/gfx/trollbig.png";
static const GameVT Troll_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Troll_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)Troll_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_reset = (void *)Troll_reset,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
};
static const As3GcRef Troll_gcRefs[] = {
	{(uint16_t)offsetof(Troll, cameras), 0},
	{(uint16_t)offsetof(Troll, velocity), 0},
	{(uint16_t)offsetof(Troll, acceleration), 0},
	{(uint16_t)offsetof(Troll, drag), 0},
	{(uint16_t)offsetof(Troll, maxVelocity), 0},
	{(uint16_t)offsetof(Troll, scrollFactor), 0},
	{(uint16_t)offsetof(Troll, _point), 0},
	{(uint16_t)offsetof(Troll, _rect), 0},
	{(uint16_t)offsetof(Troll, last), 0},
	{(uint16_t)offsetof(Troll, path), 0},
	{(uint16_t)offsetof(Troll, origin), 0},
	{(uint16_t)offsetof(Troll, offset), 0},
	{(uint16_t)offsetof(Troll, scale), 0},
	{(uint16_t)offsetof(Troll, blend), 0},
	{(uint16_t)offsetof(Troll, framePixels), 0},
	{(uint16_t)offsetof(Troll, _animations), 0},
	{(uint16_t)offsetof(Troll, _curAnim), 0},
	{(uint16_t)offsetof(Troll, _callback), 1},
	{(uint16_t)offsetof(Troll, _pixels), 0},
	{(uint16_t)offsetof(Troll, _flashPoint), 0},
	{(uint16_t)offsetof(Troll, _flashRect), 0},
	{(uint16_t)offsetof(Troll, _flashRect2), 0},
	{(uint16_t)offsetof(Troll, _flashPointZero), 0},
	{(uint16_t)offsetof(Troll, _colorTransform), 0},
	{(uint16_t)offsetof(Troll, _matrix), 0},
	{(uint16_t)offsetof(Troll, playstate), 0},
};
const As3Class Troll_class = {
	"Troll", &FlxSprite_class, (void *(*)(void))Troll_new,
	.gvt = &Troll_gvt,
	.gcRefs = Troll_gcRefs,
	.gcRefCount = 26,
};

Troll *Troll_new(void)
{
	if (!Troll_inited)
		Troll_static_init();
	Troll *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Troll_class;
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
	self->t = 0;
	self->goal = 1600;
	self->hasCoin = false;
	self->hasCrown = false;
	self->wait = false;
	self->retreating = false;
	self->maxSpeed = 20;
	self->jumpHeight = 100;
	self->jumpiness = 0.01;
	self->confusion = 0.01;
	self->big = false;
	self->safeDistance = 200;
	self->maxHeightReached = 0;
	self->jumpCooldown = 0;
	self->confuseCooldown = 0;
	Troll_ctor(self);
	return self;
}

void Troll_ctor(Troll *self)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	AS3_NN(FlxPoint *, self->maxVelocity)->y = 275;
	AS3_NN(FlxPoint *, self->maxVelocity)->x = 60;
	AS3_NN(FlxPoint *, self->acceleration)->y = 900;
	Troll_loadAnims((Troll *)self);
	AS3_STORE_FIELD(PlayState *, self, self->playstate, (AS3_AS((void *)FlxG_get_state(), PlayState)));
	/* allowCollisions = UP|DOWN; */
}

void Troll_reset(Troll *self, Number X, Number Y)
{
	FlxPoint *_t1;
	Number _t2;
	Number _t3;
	AS3_SELF(self);
	self->retreating = false;
	self->hasCoin = false;
	self->wait = true;
	self->visible = false;
	_t1 = self->velocity, AS3_NN(FlxPoint *, _t1)->x = (AS3_NN(FlxPoint *, self->velocity)->y = 0);
	if (!self->big == AS3_NN(PlayState *, self->playstate)->trollBig) {
		self->big = AS3_NN(PlayState *, self->playstate)->trollBig;
		Troll_loadAnims((Troll *)self);
	}
	X -= ((Number)self->width / 2);
	SUPER(FlxObject_reset((FlxObject *)self, (X - ((Number)self->width / 2)), Y));
	self->health = AS3_NN(PlayState *, self->playstate)->trollHealth;
	self->maxSpeed = AS3_NN(PlayState *, self->playstate)->trollMaxSpeed;
	self->jumpHeight = AS3_NN(PlayState *, self->playstate)->trollJumpHeight;
	self->jumpiness = AS3_NN(PlayState *, self->playstate)->trollJumpiness;
	self->jumpCooldown = (_t2 = self->jumpiness, (_t2 + ((Math_random() * 2) * self->jumpiness)));
	self->confusion = AS3_NN(PlayState *, self->playstate)->trollConfusion;
	self->confuseCooldown = (_t3 = self->confusion, (_t3 + ((Math_random() * 2) * self->confusion)));
	self->t = 1;
	if (FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trollsNoCollide), (FlxBasic *)self, false) != NULL) {
		FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trolls), (FlxBasic *)self);
	}
}

void Troll_loadAnims(Troll *self)
{
	As3List *_t1;
	Number _t2;
	As3List *_t3;
	Number _t4;
	As3List *_t5;
	Number _t6;
	AS3_SELF(self);
	if (self->big) {
		/* scale.x = scale.y = 2; */
		FlxSprite_loadGraphic((FlxSprite *)self, Troll_ImgBig, true, true, 64, 64, false);
		AS3_NN(FlxPoint *, self->offset)->x = 24;
		AS3_NN(FlxPoint *, self->offset)->y = 24;
		self->width = 16;
		self->height = 40;
		FlxSprite_addAnimation((FlxSprite *)self, "walk", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7), any_num(8)), 7, true);
		FlxSprite_addAnimation((FlxSprite *)self, "walk_crown", LIST(any_num(9), any_num(10), any_num(11), any_num(12), any_num(13), any_num(14), any_num(15), any_num(16), any_num(17)), 7, true);
		FlxSprite_addAnimation((FlxSprite *)self, "stand", LIST(any_num(0)), 10, true);
	} else {
		/* scale.x = scale.y = 1; */
		FlxSprite_loadGraphic((FlxSprite *)self, Troll_Img, true, true, 32, 32, false);
		AS3_NN(FlxPoint *, self->offset)->x = 12;
		AS3_NN(FlxPoint *, self->offset)->y = 12;
		self->width = 8;
		self->height = 20;
		_t1 = LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7), any_num(8)), _t2 = ((10 + (FlxG_random() * 5))), FlxSprite_addAnimation((FlxSprite *)self, "walk", _t1, _t2, true);
		_t3 = LIST(any_num(9), any_num(10), any_num(11), any_num(12), any_num(13), any_num(14), any_num(15), any_num(16), any_num(17)), _t4 = ((10 + (FlxG_random() * 5))), FlxSprite_addAnimation((FlxSprite *)self, "walk_crown", _t3, _t4, true);
		_t5 = LIST(any_num(18), any_num(19), any_num(20), any_num(21), any_num(22), any_num(23), any_num(24), any_num(25), any_num(26)), _t6 = ((10 + (FlxG_random() * 5))), FlxSprite_addAnimation((FlxSprite *)self, "walk_coin", _t5, _t6, true);
		FlxSprite_addAnimation((FlxSprite *)self, "stand", LIST(any_num(0)), 10, true);
	}
}

void Troll_getsCoin(Troll *self)
{
	AS3_SELF(self);
	self->hasCoin = true;
	Troll_retreat((Troll *)self);
}

void Troll_pickup(Troll *self, FlxObject *coin)
{
	AS3_SELF(self);
	if (((!self->hasCoin && AS3_NN(FlxObject *, coin)->alive) && !self->retreating) && !self->big) {
		V_FlxBasic_kill(coin);
		self->hasCoin = true;
		Troll_retreat((Troll *)self);
	}
}

void Troll_stealCrown(Troll *self)
{
	AS3_SELF(self);
	self->hasCrown = true;
	PlayState_panTo((PlayState *)self->playstate, (FlxSprite *)self, 20, 0);
	Troll_retreat((Troll *)self);
}

void Troll_getShot(Troll *self)
{
	AS3_SELF(self);
	if (self->hasCrown) {
		return;
	}
	self->health--;
	if (self->health > 0) {
		/* flicker(); */
	} else {
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self, AS3_NN(PlayState *, self->playstate)->gibs, 1.0, 4, true);
		if (self->hasCoin) {
			Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->coins), &Coin_class), Coin)), (FlxSprite *)self, NULL, false);
		}
		V_FlxBasic_kill(self);
	}
}

void Troll_kill(Troll *self)
{
	AS3_SELF(self);
	FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trollsNoCollide), (FlxBasic *)self, false);
	FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trolls), (FlxBasic *)self);
	SUPER(FlxBasic_kill((FlxBasic *)self));
}

void Troll_retreat(Troll *self)
{
	AS3_SELF(self);
	self->retreating = true;
	self->goal = (((self->x < AS3_NN(FlxSprite *, AS3_NN(PlayState *, self->playstate)->player)->x)) ? 0 : AS3_NN(FlxRect *, FlxG_worldBounds)->width);
	self->wait = false;
	FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trolls), (FlxBasic *)self, false);
	FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trollsNoCollide), (FlxBasic *)self);
}

void Troll_go(Troll *self)
{
	AS3_SELF(self);
	self->wait = false;
	self->visible = true;
	self->goal = AS3_NN(FlxSprite *, AS3_NN(PlayState *, self->playstate)->player)->x;
	if (self->big) {
		FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trolls), (FlxBasic *)self, false);
		FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->trollsNoCollide), (FlxBasic *)self);
	}
}

void Troll_update(Troll *self)
{
	Number v = NAN;
	Number _t1;
	Number _t2;
	AS3_SELF(self);
	if (self->wait) {
		AS3_NN(FlxPoint *, self->acceleration)->x = 0;
		AS3_NN(FlxPoint *, self->velocity)->x = 0;
		return;
	}
	self->confuseCooldown -= FlxG_elapsed;
	self->jumpCooldown -= FlxG_elapsed;
	/* Check for movement input */
	AS3_NN(FlxPoint *, self->acceleration)->x = 0;
	self->t += FlxG_elapsed;
	if (!self->hasCoin && (self->t > 1.8)) {
		if (self->retreating || (self->confuseCooldown < 0)) {
			self->goal = (((self->x < AS3_NN(FlxSprite *, AS3_NN(PlayState *, self->playstate)->player)->x)) ? 0 : AS3_NN(FlxRect *, FlxG_worldBounds)->width);
			self->confuseCooldown = (_t1 = self->confusion, (_t1 + ((Math_random() * 2) * self->confusion)));
		} else {
			self->goal = AS3_NN(FlxSprite *, AS3_NN(PlayState *, self->playstate)->player)->x;
		}
		self->t = 0;
	}
	/* I don't know why I need this, but apparently trolls can fall of the world. */
	if ((self->x <= 24) || ((self->x + self->width) >= (AS3_NN(FlxRect *, FlxG_worldBounds)->width - 24))) {
		if (self->retreating) {
			V_FlxBasic_kill(self);
		}
	}
	if (self->y > 200) {
		/* throw new Error("TROLL FELL OFF :("); */
		FlxG_log(any_str(AS3_CAT("TROLL FELL ", as3_num_str(self->x), " , ", as3_num_str(self->y))));
		FlxG_log(any_str(AS3_CAT("Retreating: ", as3_bool_str(self->retreating))));
		FlxG_log(any_str(AS3_CAT("Big: ", as3_bool_str(self->big))));
		FlxG_log(any_str(AS3_CAT("Wait: ", as3_bool_str(self->wait))));
		V_FlxBasic_kill(self);
	}
	FlxSprite_set_facing((FlxSprite *)self, (((self->goal > self->x)) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))));
	if (((int32_t)(self->touching) & (int32_t)((*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_FLOOR)))) != 0) {
		AS3_NN(FlxPoint *, self->maxVelocity)->x = self->maxSpeed;
		/* Sprint outside of kingdom. */
		if ((self->x > (AS3_NN(PlayState *, self->playstate)->kingdomRight + self->safeDistance)) || (self->x < (AS3_NN(PlayState *, self->playstate)->kingdomLeft - self->safeDistance))) {
			AS3_NN(FlxPoint *, self->maxVelocity)->x += 40;
		}
		AS3_NN(FlxPoint *, self->drag)->x = (AS3_NN(FlxPoint *, self->maxVelocity)->x * 10);
		if (FlxSprite_get_facing((FlxSprite *)self) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))) {
			AS3_NN(FlxPoint *, self->acceleration)->x = ((-(AS3_NN(FlxPoint *, self->maxVelocity)->x)) * 4);
		} else {
			AS3_NN(FlxPoint *, self->acceleration)->x = (AS3_NN(FlxPoint *, self->maxVelocity)->x * 4);
		}
		if (self->hasCrown) {
			FlxSprite_play((FlxSprite *)self, "walk_crown", false);
		} else if (self->hasCoin) {
			FlxSprite_play((FlxSprite *)self, "walk_coin", false);
		} else {
			FlxSprite_play((FlxSprite *)self, "walk", false);
		}
		/* Jump */
		if (self->jumpCooldown < 0) {
			self->maxHeightReached = 0;
			v = Math_sqrt(((self->jumpHeight * 2) * AS3_NN(FlxPoint *, self->acceleration)->y));
			AS3_NN(FlxPoint *, self->velocity)->y = (-v);
			AS3_NN(FlxPoint *, self->maxVelocity)->x = (self->maxSpeed * 2);
			AS3_NN(FlxPoint *, self->velocity)->x *= 2;
			self->jumpCooldown = (_t2 = self->jumpiness, (_t2 + ((Math_random() * 2) * self->jumpiness)));
		}
	} else {
		self->maxHeightReached = Math_max((112 - self->y), self->maxHeightReached);
		AS3_NN(FlxPoint *, self->drag)->x = (AS3_NN(FlxPoint *, self->maxVelocity)->x * 0.1);
		AS3_NN(FlxPoint *, self->maxVelocity)->x = (self->maxSpeed * 2);
		if (FlxSprite_get_facing((FlxSprite *)self) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))) {
			AS3_NN(FlxPoint *, self->acceleration)->x = (-(AS3_NN(FlxPoint *, self->maxVelocity)->x));
		} else {
			AS3_NN(FlxPoint *, self->acceleration)->x = AS3_NN(FlxPoint *, self->maxVelocity)->x;
		}
	}
	SUPER(FlxBasic_update((FlxBasic *)self));
}

bool Troll_inited;
void Troll_static_init(void)
{
	if (Troll_inited)
		return;
	Troll_inited = true;
	FlxSprite_static_init();
}
