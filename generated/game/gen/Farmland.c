/* Farmland.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Farmland_FarmlandImg[] = "/assets/gfx/farmland.png";
Number Farmland_WORK_COOLDOWN = 8;

static const GameVT Farmland_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Farmland_update,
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
	.Workable_needsWork = (void *)Farmland_needsWork,
	.Workable_work = (void *)Farmland_work,
};
static const As3GcRef Farmland_gcRefs[] = {
	{(uint16_t)offsetof(Farmland, cameras), 0},
	{(uint16_t)offsetof(Farmland, velocity), 0},
	{(uint16_t)offsetof(Farmland, acceleration), 0},
	{(uint16_t)offsetof(Farmland, drag), 0},
	{(uint16_t)offsetof(Farmland, maxVelocity), 0},
	{(uint16_t)offsetof(Farmland, scrollFactor), 0},
	{(uint16_t)offsetof(Farmland, _point), 0},
	{(uint16_t)offsetof(Farmland, _rect), 0},
	{(uint16_t)offsetof(Farmland, last), 0},
	{(uint16_t)offsetof(Farmland, path), 0},
	{(uint16_t)offsetof(Farmland, origin), 0},
	{(uint16_t)offsetof(Farmland, offset), 0},
	{(uint16_t)offsetof(Farmland, scale), 0},
	{(uint16_t)offsetof(Farmland, blend), 0},
	{(uint16_t)offsetof(Farmland, framePixels), 0},
	{(uint16_t)offsetof(Farmland, _animations), 0},
	{(uint16_t)offsetof(Farmland, _curAnim), 0},
	{(uint16_t)offsetof(Farmland, _callback), 1},
	{(uint16_t)offsetof(Farmland, _pixels), 0},
	{(uint16_t)offsetof(Farmland, _flashPoint), 0},
	{(uint16_t)offsetof(Farmland, _flashRect), 0},
	{(uint16_t)offsetof(Farmland, _flashRect2), 0},
	{(uint16_t)offsetof(Farmland, _flashPointZero), 0},
	{(uint16_t)offsetof(Farmland, _colorTransform), 0},
	{(uint16_t)offsetof(Farmland, _matrix), 0},
};
const As3Class Farmland_class = {
	"Farmland", &FlxSprite_class, NULL,
	.gvt = &Farmland_gvt,
	.gcRefs = Farmland_gcRefs,
	.gcRefCount = 25,
};

Farmland *Farmland_new(int32_t X, int32_t Y)
{
	if (!Farmland_inited)
		Farmland_static_init();
	Farmland *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Farmland_class;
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
	Farmland_ctor(self, X, Y);
	return self;
}

void Farmland_ctor(Farmland *self, int32_t X, int32_t Y)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Farmland_FarmlandImg, true, false, 64, 32, false);
	FlxSprite_addAnimation((FlxSprite *)self, "grow", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7)), 10, true);
}

bool Farmland_needsWork(Farmland *self)
{
	AS3_SELF(self);
	return (self->t > Farmland_WORK_COOLDOWN);
	return false;
}

void Farmland_work(Farmland *self, Citizen *by)
{
	AS3_SELF(self);
	self->t = 0;
	if ((int64_t)(FlxSprite_get_frame((FlxSprite *)self)) == (int64_t)7) {
		Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->coins), &Coin_class), Coin)), (FlxSprite *)self, (FlxObject *)by, false);
		Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->coins), &Coin_class), Coin)), (FlxSprite *)self, (FlxObject *)by, false);
		Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->coins), &Coin_class), Coin)), (FlxSprite *)self, (FlxObject *)by, false);
		Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->coins), &Coin_class), Coin)), (FlxSprite *)self, (FlxObject *)by, false);
		Citizen_pickNewGoal((Citizen *)by, (self->x + ((Number)self->width / 2)));
	}
	FlxSprite_set_frame((FlxSprite *)self, AS3_UINT(as3_mod((((int64_t)(FlxSprite_get_frame((FlxSprite *)self)) + 1)), 8)));
}

void Farmland_update(Farmland *self)
{
	AS3_SELF(self);
	self->t += FlxG_elapsed;
}

bool Farmland_inited;
void Farmland_static_init(void)
{
	if (Farmland_inited)
		return;
	Farmland_inited = true;
	FlxSprite_static_init();
}
