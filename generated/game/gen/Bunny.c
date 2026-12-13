/* Bunny.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Bunny_Img[] = "/assets/gfx/bunny.png";
static const GameVT Bunny_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Bunny_update,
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
static const As3GcRef Bunny_gcRefs[] = {
	{(uint16_t)offsetof(Bunny, cameras), 0},
	{(uint16_t)offsetof(Bunny, velocity), 0},
	{(uint16_t)offsetof(Bunny, acceleration), 0},
	{(uint16_t)offsetof(Bunny, drag), 0},
	{(uint16_t)offsetof(Bunny, maxVelocity), 0},
	{(uint16_t)offsetof(Bunny, scrollFactor), 0},
	{(uint16_t)offsetof(Bunny, _point), 0},
	{(uint16_t)offsetof(Bunny, _rect), 0},
	{(uint16_t)offsetof(Bunny, last), 0},
	{(uint16_t)offsetof(Bunny, path), 0},
	{(uint16_t)offsetof(Bunny, origin), 0},
	{(uint16_t)offsetof(Bunny, offset), 0},
	{(uint16_t)offsetof(Bunny, scale), 0},
	{(uint16_t)offsetof(Bunny, blend), 0},
	{(uint16_t)offsetof(Bunny, framePixels), 0},
	{(uint16_t)offsetof(Bunny, _animations), 0},
	{(uint16_t)offsetof(Bunny, _curAnim), 0},
	{(uint16_t)offsetof(Bunny, _callback), 1},
	{(uint16_t)offsetof(Bunny, _pixels), 0},
	{(uint16_t)offsetof(Bunny, _flashPoint), 0},
	{(uint16_t)offsetof(Bunny, _flashRect), 0},
	{(uint16_t)offsetof(Bunny, _flashRect2), 0},
	{(uint16_t)offsetof(Bunny, _flashPointZero), 0},
	{(uint16_t)offsetof(Bunny, _colorTransform), 0},
	{(uint16_t)offsetof(Bunny, _matrix), 0},
};
const As3Class Bunny_class = {
	"Bunny", &FlxSprite_class, NULL,
	.gvt = &Bunny_gvt,
	.gcRefs = Bunny_gcRefs,
	.gcRefCount = 25,
};

Bunny *Bunny_new(int32_t X, int32_t Y)
{
	if (!Bunny_inited)
		Bunny_static_init();
	Bunny *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Bunny_class;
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
	self->DECAY_TIME = 5;
	self->TURN_TIME = 1;
	self->t = 0;
	Bunny_ctor(self, X, Y);
	return self;
}

void Bunny_ctor(Bunny *self, int32_t X, int32_t Y)
{
	As3List *_t1;
	Number _t2;
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Bunny_Img, true, true, 16, 16, false);
	AS3_NN(FlxPoint *, self->offset)->y = 4;
	self->height = 12;
	AS3_NN(FlxPoint *, self->maxVelocity)->y = 100;
	AS3_NN(FlxPoint *, self->maxVelocity)->x = 30;
	AS3_NN(FlxPoint *, self->drag)->x = 1000;
	_t1 = LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7), any_num(8), any_num(9), any_num(10)), _t2 = ((10 + (FlxG_random() * 5))), FlxSprite_addAnimation((FlxSprite *)self, "walk", _t1, _t2, true);
	FlxSprite_addAnimation((FlxSprite *)self, "stand", LIST(any_num(0)), 10, true);
	FlxSprite_addAnimation((FlxSprite *)self, "dead", LIST(any_num(11)), 10, true);
	self->y = (Number)(((int64_t)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->groundHeight) - 12));
}

void Bunny_getShot(Bunny *self, Arrow *arrow)
{
	AS3_SELF(self);
	FlxSprite_play((FlxSprite *)self, "dead", false);
	self->alive = false;
	AS3_NN(FlxPoint *, self->velocity)->x = 0;
	self->t = 0;
	Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->coins), &Coin_class), Coin)), (FlxSprite *)self, (FlxObject *)AS3_NN(Arrow *, arrow)->shooter, false);
}

void Bunny_update(Bunny *self)
{
	AS3_SELF(self);
	/* Check for movement input */
	AS3_NN(FlxPoint *, self->acceleration)->x = 0;
	self->t += FlxG_elapsed;
	if (((self->x + self->width) > (*((PlayState_inited ? (void)0 : PlayState_static_init()), &PlayState_GAME_WIDTH))) || (self->x < 0)) {
		V_FlxBasic_kill(self);
	}
	if (self->alive) {
		if (self->t > self->TURN_TIME) {
			self->t = 0;
			if (FlxG_random() < 0.4) {
				FlxSprite_set_facing((FlxSprite *)self, (((FlxSprite_get_facing((FlxSprite *)self) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)))) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))));
			}
		}
		if (FlxSprite_get_facing((FlxSprite *)self) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))) {
			AS3_NN(FlxPoint *, self->acceleration)->x = ((-(AS3_NN(FlxPoint *, self->maxVelocity)->x)) * 4);
			FlxSprite_play((FlxSprite *)self, "walk", false);
		} else {
			AS3_NN(FlxPoint *, self->acceleration)->x = (AS3_NN(FlxPoint *, self->maxVelocity)->x * 4);
			FlxSprite_play((FlxSprite *)self, "walk", false);
		}
		SUPER(FlxBasic_update((FlxBasic *)self));
	} else {
		FlxSprite_set_alpha((FlxSprite *)self, (1 - (((Number)self->t / self->DECAY_TIME))));
		if (self->t > self->DECAY_TIME) {
			V_FlxBasic_kill(self);
		}
	}
}

bool Bunny_inited;
void Bunny_static_init(void)
{
	if (Bunny_inited)
		return;
	Bunny_inited = true;
	FlxSprite_static_init();
}
