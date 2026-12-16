/* Wall.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Wall_WallImg[] = "/assets/gfx/wall.png";
const char Wall_HitwallSound[] = "/assets/sound/hitwall.mp3";
static const GameVT Wall_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Wall_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxSprite_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_reset = (void *)FlxObject_reset,
	.FlxObject_hurt = (void *)Wall_hurt,
	.FlxSprite_get_color = (void *)FlxSprite_get_color,
	.FlxSprite_set_color = (void *)FlxSprite_set_color,
	.FlxSprite_calcFrame = (void *)FlxSprite_calcFrame,
	.Buildable_canBuild = (void *)Wall_canBuild,
	.Buildable_build = (void *)Wall_build,
	.Workable_needsWork = (void *)Wall_needsWork,
	.Workable_work = (void *)Wall_work,
};
static const As3GcRef Wall_gcRefs[] = {
	{(uint16_t)offsetof(Wall, cameras), 0},
	{(uint16_t)offsetof(Wall, velocity), 0},
	{(uint16_t)offsetof(Wall, acceleration), 0},
	{(uint16_t)offsetof(Wall, drag), 0},
	{(uint16_t)offsetof(Wall, maxVelocity), 0},
	{(uint16_t)offsetof(Wall, scrollFactor), 0},
	{(uint16_t)offsetof(Wall, _point), 0},
	{(uint16_t)offsetof(Wall, _rect), 0},
	{(uint16_t)offsetof(Wall, last), 0},
	{(uint16_t)offsetof(Wall, path), 0},
	{(uint16_t)offsetof(Wall, origin), 0},
	{(uint16_t)offsetof(Wall, offset), 0},
	{(uint16_t)offsetof(Wall, scale), 0},
	{(uint16_t)offsetof(Wall, blend), 0},
	{(uint16_t)offsetof(Wall, framePixels), 0},
	{(uint16_t)offsetof(Wall, _animations), 0},
	{(uint16_t)offsetof(Wall, _curAnim), 0},
	{(uint16_t)offsetof(Wall, _callback), 1},
	{(uint16_t)offsetof(Wall, _pixels), 0},
	{(uint16_t)offsetof(Wall, _flashPoint), 0},
	{(uint16_t)offsetof(Wall, _flashRect), 0},
	{(uint16_t)offsetof(Wall, _flashRect2), 0},
	{(uint16_t)offsetof(Wall, _flashPointZero), 0},
	{(uint16_t)offsetof(Wall, _colorTransform), 0},
	{(uint16_t)offsetof(Wall, _matrix), 0},
	{(uint16_t)offsetof(Wall, HEIGHT), 0},
	{(uint16_t)offsetof(Wall, HEALTH), 0},
	{(uint16_t)offsetof(Wall, playstate), 0},
	{(uint16_t)offsetof(Wall, scaffold), 0},
};
const As3Class Wall_class = {
	"Wall", &FlxSprite_class, NULL,
	.gvt = &Wall_gvt,
	.gcRefs = Wall_gcRefs,
	.gcRefCount = 29,
};

Wall *Wall_new(Number X, Number Y)
{
	if (!Wall_inited)
		Wall_static_init();
	Wall *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Wall_class;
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
	self->HURT_COOLDOWN = 1;
	self->WORK_BUILD_HEIGHT = 10;
	self->WORK_HEAL_AMOUNT = 4;
	AS3_STORE_FIELD(Scaffold *, self, self->scaffold, NULL);
	self->building = false;
	self->heightToBuild = 0;
	self->baseY = NAN;
	self->stage = 0;
	self->t = 0;
	Wall_ctor(self, X, Y);
	return self;
}

void Wall_ctor(Wall *self, Number X, Number Y)
{
	AS3_STORE_FIELD(As3List *, self, self->HEIGHT, LIST(any_num(11), any_num(38), any_num(46), any_num(54), any_num(59)));
	AS3_STORE_FIELD(As3List *, self, self->HEALTH, LIST(any_num(2), any_num(38), any_num(50), any_num(60), any_num(75)));
	self->baseY = Y;
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	self->immovable = true;
	self->moves = false;
	FlxObject_set_solid((FlxObject *)self, false);
	FlxSprite_loadGraphic((FlxSprite *)self, Wall_WallImg, true, true, 32, 64, false);
	FlxSprite_addAnimation((FlxSprite *)self, "grow", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7), any_num(8), any_num(9)), 1, true);
	if (X > 1920) {
		FlxSprite_set_facing((FlxSprite *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)));
	}
	AS3_NN(FlxPoint *, self->offset)->x = 4;
	self->width = 24;
	self->health = any_to_num(List_get(self->HEALTH, self->stage));
	Wall_updateAppearance((Wall *)self);
	AS3_STORE_FIELD(PlayState *, self, self->playstate, AS3_AS((void *)FlxG_get_state(), PlayState));
}

void Wall_build(Wall *self)
{
	AS3_SELF(self);
	Wall_buildTo((Wall *)self, (int32_t)(uint32_t)(((int64_t)self->stage + 1)), false);
}

void Wall_buildTo(Wall *self, int32_t s, bool instant)
{
	AS3_SELF(self);
	if (!instant && (s < self->stage)) {
		return;
	}
	self->building = true;
	self->stage = s;
	self->heightToBuild = AS3_INT(any_to_num(List_get(self->HEIGHT, self->stage)));
	self->health = any_to_num(List_get(self->HEALTH, self->stage));
	Wall_updateAppearance((Wall *)self);
	if (self->scaffold != NULL) {
		V_FlxBasic_kill(self->scaffold);
	}
	AS3_STORE_FIELD(Scaffold *, self, self->scaffold, Scaffold_build((Scaffold *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->indicators), &Scaffold_class), Scaffold)), (FlxSprite *)self));
	AS3_NN(Scaffold *, self->scaffold)->y = (self->y - any_to_num(List_get(self->HEIGHT, self->stage)));
	FlxObject_set_solid((FlxObject *)self, false);
	/* Kind of hacky this. */
	if (instant) {
		self->heightToBuild = 1;
		Wall_work((Wall *)self, NULL);
	}
	/* flicker(); */
}

void Wall_work(Wall *self, Citizen *citizen)
{
	AS3_SELF(self);
	if (self->heightToBuild > 0) {
		self->heightToBuild -= self->WORK_BUILD_HEIGHT;
		if (self->heightToBuild <= 0) {
			self->heightToBuild = 0;
			self->building = false;
			FlxObject_set_solid((FlxObject *)self, true);
			(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self->scaffold, AS3_NN(PlayState *, self->playstate)->gibs, 1, 4, true);
			V_FlxBasic_kill(self->scaffold);
			AS3_STORE_FIELD(Scaffold *, self, self->scaffold, NULL);
		}
	} else {
		if (self->health < any_to_num(List_get(self->HEALTH, self->stage))) {
			self->health += Math_min(self->WORK_HEAL_AMOUNT, (any_to_num(List_get(self->HEALTH, self->stage)) - self->health));
		}
	}
	Wall_updateAppearance((Wall *)self);
}

void Wall_hurt(Wall *self, Number Damage)
{
	AS3_SELF(self);
	if (self->t > self->HURT_COOLDOWN) {
		self->health -= Damage;
		FlxSound_proximity((FlxSound *)(FlxG_play(Wall_HitwallSound, 1.0, false, true)), self->x, self->y, (FlxObject *)AS3_NN(PlayState *, self->playstate)->player, (Number)(FlxG_width), true);
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self, AS3_NN(PlayState *, self->playstate)->gibs, 0.1, 4, true);
		self->t = 0;
	}
	if ((self->health <= 0) && (self->stage > 0)) {
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self, AS3_NN(PlayState *, self->playstate)->gibs, 1.0, 4, true);
		self->stage = 0;
		self->health = any_to_num(List_get(self->HEALTH, self->stage));
	}
	self->health = Math_max(self->health, any_to_num(List_get(self->HEALTH, 0)));
	Wall_updateAppearance((Wall *)self);
}

bool Wall_needsWork(Wall *self)
{
	AS3_SELF(self);
	return ((((self->building || (self->health < any_to_num(List_get(self->HEALTH, self->stage))))) && (self->t < self->HURT_COOLDOWN)));
	return false;
}

bool Wall_canBuild(Wall *self)
{
	AS3_SELF(self);
	return ((!self->building && (self->stage < 4)));
	return false;
}

void Wall_updateAppearance(Wall *self)
{
	AS3_SELF(self);
	self->height = (any_to_num(List_get(self->HEIGHT, self->stage)) - self->heightToBuild);
	self->y = ((self->baseY + 64) - self->height);
	AS3_NN(FlxPoint *, self->offset)->y = (64 - any_to_num(List_get(self->HEIGHT, self->stage)));
	if (self->health < ((Number)(any_to_num(List_get(self->HEALTH, self->stage))) / 2)) {
		FlxSprite_set_frame((FlxSprite *)self, (uint32_t)(((int64_t)self->stage + 5)));
	} else {
		FlxSprite_set_frame((FlxSprite *)self, AS3_UINT(self->stage));
	}
}

void Wall_update(Wall *self)
{
	PlayState *_t1;
	PlayState *_t2;
	AS3_SELF(self);
	self->t += FlxG_elapsed;
	if ((self->stage > 0) && !self->building) {
		if (self->x > ((Number)(*((PlayState_inited ? (void)0 : PlayState_static_init()), &PlayState_GAME_WIDTH)) / 2)) {
			_t1 = self->playstate, AS3_NN(PlayState *, _t1)->kingdomRight = Math_max(AS3_NN(PlayState *, self->playstate)->kingdomRight, self->x);
		} else {
			_t2 = self->playstate, AS3_NN(PlayState *, _t2)->kingdomLeft = Math_min(AS3_NN(PlayState *, self->playstate)->kingdomLeft, (self->x + self->width));
		}
	}
}

bool Wall_inited;
void Wall_static_init(void)
{
	if (Wall_inited)
		return;
	Wall_inited = true;
	FlxSprite_static_init();
}
