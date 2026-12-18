/* Citizen.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Citizen_BeggarImg[] = "/assets/gfx/beggar.png";
const char Citizen_PoorImg[] = "/assets/gfx/citizen.png";
const char Citizen_HunterImg[] = "/assets/gfx/hunter.png";
const char Citizen_FarmerImg[] = "/assets/gfx/farmer.png";
const char Citizen_ShootSound[] = "/assets/sound/shoot.mp3";
const char Citizen_PowerupSound[] = "/assets/sound/powerup.mp3";
const char Citizen_HitSound[] = "/assets/sound/hitcitizen.mp3";
FlxSound *Citizen_shootSound;
uint32_t Citizen_BASE_COLOR = 0xFF567271u;
uint32_t Citizen_BASE_SHADE = 0xFF394b4au;
uint32_t Citizen_BASE_SKIN = 0xFFedbebfu;
uint32_t Citizen_BASE_DARK = 0xFFbd9898u;
uint32_t Citizen_BASE_EYES = 0xFFa18383u;
int32_t Citizen_BEGGAR = 0;
int32_t Citizen_POOR = 1;
int32_t Citizen_FARMER = 2;
int32_t Citizen_HUNTER = 3;
int32_t Citizen_IDLE = 0;
int32_t Citizen_SHOOT = 1;
int32_t Citizen_JUST_SHOT = 2;
int32_t Citizen_SHOVEL = 3;
int32_t Citizen_GIVE = 4;
int32_t Citizen_JUST_HACKED = 5;
int32_t Citizen_COWER = 6;
Number Citizen_SHOOT_COOLDOWN_GUARD = 1.4;
Number Citizen_SHOOT_COOLDOWN = 2.0;
Number Citizen_HACK_COOLDOWN = 4.0;
Number Citizen_SHOVEL_PERIOD = 4.0;
Number Citizen_SHOVEL_TIME = 1.0;
Number Citizen_SHOVEL_GOAL_DIST = 600;
Number Citizen_GIVE_COOLDOWN = 10.0;
Number Citizen_COWER_COOLDOWN = 5.0;
Number Citizen_HUNTER_BORDER_RANGE = 256;
Number Citizen_MAX_HUNGRY = 5;

static const GameVT Citizen_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Citizen_update,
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
static const As3GcRef Citizen_gcRefs[] = {
	{(uint16_t)offsetof(Citizen, cameras), 0},
	{(uint16_t)offsetof(Citizen, velocity), 0},
	{(uint16_t)offsetof(Citizen, acceleration), 0},
	{(uint16_t)offsetof(Citizen, drag), 0},
	{(uint16_t)offsetof(Citizen, maxVelocity), 0},
	{(uint16_t)offsetof(Citizen, scrollFactor), 0},
	{(uint16_t)offsetof(Citizen, _point), 0},
	{(uint16_t)offsetof(Citizen, _rect), 0},
	{(uint16_t)offsetof(Citizen, last), 0},
	{(uint16_t)offsetof(Citizen, path), 0},
	{(uint16_t)offsetof(Citizen, origin), 0},
	{(uint16_t)offsetof(Citizen, offset), 0},
	{(uint16_t)offsetof(Citizen, scale), 0},
	{(uint16_t)offsetof(Citizen, blend), 0},
	{(uint16_t)offsetof(Citizen, framePixels), 0},
	{(uint16_t)offsetof(Citizen, _animations), 0},
	{(uint16_t)offsetof(Citizen, _curAnim), 0},
	{(uint16_t)offsetof(Citizen, _callback), 1},
	{(uint16_t)offsetof(Citizen, _pixels), 0},
	{(uint16_t)offsetof(Citizen, _flashPoint), 0},
	{(uint16_t)offsetof(Citizen, _flashRect), 0},
	{(uint16_t)offsetof(Citizen, _flashRect2), 0},
	{(uint16_t)offsetof(Citizen, _flashPointZero), 0},
	{(uint16_t)offsetof(Citizen, _colorTransform), 0},
	{(uint16_t)offsetof(Citizen, _matrix), 0},
	{(uint16_t)offsetof(Citizen, target), 0},
	{(uint16_t)offsetof(Citizen, playstate), 0},
	{(uint16_t)offsetof(Citizen, castle), 0},
};
const As3Class Citizen_class = {
	"Citizen", &FlxSprite_class, NULL,
	.gvt = &Citizen_gvt,
	.gcRefs = Citizen_gcRefs,
	.gcRefCount = 28,
};

Citizen *Citizen_new(int32_t X, int32_t Y)
{
	if (!Citizen_inited)
		Citizen_static_init();
	Citizen *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Citizen_class;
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
	self->guarding = false;
	self->t = 0;
	self->goal = NAN;
	self->coins = 0;
	self->giveCooldown = 0;
	self->shovelCooldown = 0;
	self->hungry = 0;
	Citizen_ctor(self, X, Y);
	return self;
}

void Citizen_ctor(Citizen *self, int32_t X, int32_t Y)
{
	Number d = NAN;
	Number _t1;
	Number _t2;
	self->occupation = Citizen_BEGGAR;
	self->action = Citizen_IDLE;
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	self->goal = ((Number)(AS3_NN(FlxRect *, FlxG_worldBounds)->width) / 2);
	AS3_NN(FlxPoint *, self->drag)->x = 500;
	self->guardLeftBorder = ((FlxG_random() > 0.5));
	self->myColor = (_t1 = (FlxG_random() * 360), _t2 = (0.1 + (FlxG_random() * 0.2)), ((Utils_inited ? (void)0 : Utils_static_init()), Utils_HSVtoRGB(_t1, _t2, 0.6)));
	d = (Math_random() * 20);
	self->skin = ((Utils_inited ? (void)0 : Utils_static_init()), Utils_HSVtoRGB(d, (0.19 + (((Number)d / 100))), (0.97 - (((Number)d / 33)))));
	AS3_STORE_FIELD(PlayState *, self, self->playstate, AS3_AS((void *)FlxG_get_state(), PlayState));
	AS3_STORE_FIELD(Castle *, self, self->castle, AS3_NN(PlayState *, self->playstate)->castle);
	FlxSprite_addAnimationCallback((FlxSprite *)self, any_fn(self, (void *)Citizen_animationFrame));
	Citizen_morph((Citizen *)self, Citizen_BEGGAR);
}

Citizen *Citizen_morph(Citizen *self, int32_t occ)
{
	int _s1;
	int32_t _t2;
	BitmapData *_t3;
	uint32_t _t4;
	Number _t5;
	Number _t6;
	Number _t7;
	Number _t8;
	BitmapData *_t9;
	uint32_t _t10;
	BitmapData *_t11;
	uint32_t _t12;
	FlxPoint *_t13;
	BitmapData *_t14;
	uint32_t _t15;
	BitmapData *_t16;
	uint32_t _t17;
	AS3_SELF(self);
	self->action = Citizen_IDLE;
	AS3_STORE_FIELD(As3List *, self, self->_animations, List_new());
	if ((occ != Citizen_BEGGAR) && (self->coins <= 0)) {
		self->coins++;
	}
	_t2 = occ;
	_s1 = (_t2 == Citizen_BEGGAR) ? 0 : (_t2 == Citizen_POOR) ? 1 : (_t2 == Citizen_HUNTER) ? 2 : (_t2 == Citizen_FARMER) ? 3 : -1;
	switch (_s1) {
	case 0:
		if (self->occupation != Citizen_BEGGAR) {
			FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->beggars), FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->characters), (FlxBasic *)self, true));
		}
		FlxSprite_loadGraphic((FlxSprite *)self, Citizen_BeggarImg, true, true, 32, 32, true);
		FlxSprite_addAnimation((FlxSprite *)self, "walk", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5)), 5, true);
		FlxSprite_addAnimation((FlxSprite *)self, "idle", LIST(any_num(7), any_num(8), any_num(7), any_num(8), any_num(7), any_num(6)), 2, true);
		FlxSprite_addAnimation((FlxSprite *)self, "cower", LIST(any_num(9), any_num(10)), 2, false);
		AS3_NN(FlxPoint *, self->maxVelocity)->x = 15;
		self->hungry = 0;
		break;
	case 1:
		if (self->occupation == Citizen_BEGGAR) {
			FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->characters), FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->beggars), (FlxBasic *)self, true));
		}
		FlxSprite_loadGraphic((FlxSprite *)self, Citizen_PoorImg, true, true, 32, 32, true);
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(FlxSprite_get_pixels((FlxSprite *)self), Citizen_BASE_COLOR, self->myColor);
		_t3 = FlxSprite_get_pixels((FlxSprite *)self), _t4 = Citizen_BASE_SHADE, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(_t3, _t4, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(self->myColor, 0xFF000000u, 0.2))));
		AS3_NN(FlxPoint *, self->maxVelocity)->x = 17;
		FlxSprite_addAnimation((FlxSprite *)self, "walk", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5)), 10, true);
		FlxSprite_addAnimation((FlxSprite *)self, "idle", LIST(any_num(0), any_num(6), any_num(0), any_num(6), any_num(0), any_num(7)), 2, true);
		break;
	case 2:
		if (self->guardLeftBorder) {
			self->myColor = (_t5 = (220 + (FlxG_random() * 20)), _t6 = (0.2 + (FlxG_random() * 0.3)), ((Utils_inited ? (void)0 : Utils_static_init()), Utils_HSVtoRGB(_t5, _t6, 0.7)));
		} else {
			self->myColor = (_t7 = (0 + (FlxG_random() * 20)), _t8 = (0.2 + (FlxG_random() * 0.3)), ((Utils_inited ? (void)0 : Utils_static_init()), Utils_HSVtoRGB(_t7, _t8, 0.7)));
		}
		FlxSprite_loadGraphic((FlxSprite *)self, Citizen_HunterImg, true, true, 32, 32, true);
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(FlxSprite_get_pixels((FlxSprite *)self), Citizen_BASE_COLOR, self->myColor);
		_t9 = FlxSprite_get_pixels((FlxSprite *)self), _t10 = Citizen_BASE_SHADE, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(_t9, _t10, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(self->myColor, 0xFF000000u, 0.2))));
		AS3_NN(FlxPoint *, self->maxVelocity)->x = 18;
		FlxSprite_addAnimation((FlxSprite *)self, "walk", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5)), 10, true);
		FlxSprite_addAnimation((FlxSprite *)self, "idle", LIST(any_num(6), any_num(7), any_num(6), any_num(7), any_num(6), any_num(8)), 2, true);
		FlxSprite_addAnimation((FlxSprite *)self, "shoot", LIST(any_num(9), any_num(10), any_num(0)), 6, false);
		FlxSprite_addAnimation((FlxSprite *)self, "give", LIST(any_num(11), any_num(12), any_num(13)), 15, false);
		break;
	case 3:
		FlxSprite_loadGraphic((FlxSprite *)self, Citizen_FarmerImg, true, true, 32, 32, true);
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(FlxSprite_get_pixels((FlxSprite *)self), Citizen_BASE_COLOR, self->myColor);
		_t11 = FlxSprite_get_pixels((FlxSprite *)self), _t12 = Citizen_BASE_SHADE, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(_t11, _t12, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(self->myColor, 0xFF000000u, 0.2))));
		_t13 = self->maxVelocity, AS3_NN(FlxPoint *, _t13)->x = (21 + (Math_random() * 3));
		FlxSprite_addAnimation((FlxSprite *)self, "walk", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5)), 12, true);
		FlxSprite_addAnimation((FlxSprite *)self, "idle", LIST(any_num(6), any_num(7), any_num(6), any_num(7), any_num(6), any_num(8)), 2, true);
		FlxSprite_addAnimation((FlxSprite *)self, "shovel", LIST(any_num(8), any_num(9), any_num(10), any_num(9)), 6, true);
		FlxSprite_addAnimation((FlxSprite *)self, "give", LIST(any_num(11), any_num(12), any_num(13)), 15, false);
		FlxSprite_addAnimation((FlxSprite *)self, "hack", LIST(any_num(14)), 15, false);
		break;
		;
	}
	(Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(FlxSprite_get_pixels((FlxSprite *)self), Citizen_BASE_SKIN, self->skin);
	_t14 = FlxSprite_get_pixels((FlxSprite *)self), _t15 = Citizen_BASE_DARK, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(_t14, _t15, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(self->skin, 0xFF000000u, 0.2))));
	_t16 = FlxSprite_get_pixels((FlxSprite *)self), _t17 = Citizen_BASE_EYES, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(_t16, _t17, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(self->skin, 0xFF000000u, 0.5))));
	FlxSprite_drawFrame((FlxSprite *)self, true);
	self->occupation = occ;
	AS3_NN(FlxPoint *, self->offset)->x = 12;
	AS3_NN(FlxPoint *, self->offset)->y = 8;
	self->width = 8;
	self->height = 24;
	Citizen_pickNewGoal((Citizen *)self, NAN);
	return self;
	return NULL;
}

void Citizen_pickup(Citizen *self, FlxObject *coin)
{
	Coin *c = NULL;
	Sparkle *s = NULL;
	AS3_SELF(self);
	if (!(AS3_NN(FlxObject *, coin)->alive)) {
		return;
	}
	c = AS3_AS((void *)coin, Coin);
	/* Return if the coin doesn't belong to me. */
	if ((AS3_NN(Coin *, c)->owner != NULL) && ((void *)AS3_NN(Coin *, c)->owner != (void *)self)) {
		return;
	}
	V_FlxBasic_kill(c);
	/* flicker(); */
	s = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->fx), &Sparkle_class), Sparkle);
	V_FlxObject_reset(s, (self->x - 4), (self->y + 8));
	if (self->occupation == Citizen_BEGGAR) {
		AS3_NN(PlayState *, self->playstate)->recruitedCitizen = true;
		Citizen_morph((Citizen *)self, Citizen_POOR);
		FlxSound_proximity((FlxSound *)(FlxG_play(Citizen_PowerupSound, 1.0, false, true)), self->x, self->y, (FlxObject *)AS3_NN(PlayState *, self->playstate)->player, (FlxG_width * 0.75), true);
	}
	self->coins++;
}

void Citizen_giveTaxes(Citizen *self, Player *p)
{
	AS3_SELF(self);
	if ((self->occupation == Citizen_HUNTER) || (self->occupation == Citizen_FARMER)) {
		if (((self->action == Citizen_IDLE) && (self->coins > 3)) && (self->giveCooldown <= 0)) {
			self->action = Citizen_GIVE;
			self->coins -= 2;
			FlxSprite_play((FlxSprite *)self, "give", false);
			Player_changeCoins((Player *)p, 1);
			self->giveCooldown = Citizen_GIVE_COOLDOWN;
		}
	}
}

void Citizen_hitByTroll(Citizen *self, Troll *troll)
{
	AS3_SELF(self);
	/* Farmers can defend. */
	if ((self->occupation == Citizen_FARMER) && (self->action != Citizen_JUST_HACKED)) {
		self->action = Citizen_JUST_HACKED;
		FlxSprite_play((FlxSprite *)self, "hack", false);
		self->t = 0;
		Troll_getShot((Troll *)troll);
	} else if ((self->coins > 0) && !(AS3_NN(Troll *, troll)->hasCoin)) {
		Coin_drop((Coin *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->coins), &Coin_class), Coin)), (FlxSprite *)self, (FlxObject *)AS3_NN(PlayState *, self->playstate)->player, false);
		FlxSound_proximity((FlxSound *)(FlxG_play(Citizen_HitSound, 1.0, false, true)), self->x, self->y, (FlxObject *)AS3_NN(PlayState *, self->playstate)->player, (Number)(FlxG_width), true);
		self->coins = (((self->coins > 1)) ? 1 : 0);
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self, AS3_NN(PlayState *, self->playstate)->gibs, 1, 4, true);
		if (self->coins == 0) {
			Citizen_morph((Citizen *)self, Citizen_BEGGAR);
		} else if (self->coins == 1) {
			Citizen_morph((Citizen *)self, Citizen_POOR);
		}
	}
	if ((self->occupation == Citizen_BEGGAR) && (self->action == Citizen_IDLE)) {
		self->action = Citizen_COWER;
		FlxSprite_play((FlxSprite *)self, "cower", true);
	}
}

void Citizen_checkShootable(Citizen *self, FlxGroup *group)
{
	FlxObject *c = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; i < AS3_NN(FlxGroup *, group)->length; i++) {
		c = AS3_ITEM_TO(FlxObject *, List_get(AS3_NN(FlxGroup *, group)->members, i), List_getObj(AS3_NN(FlxGroup *, group)->members, i), &FlxObject_class);
		if ((((c != NULL) && AS3_NN(FlxObject *, c)->alive) && AS3_NN(FlxObject *, c)->exists) && (Math_abs((AS3_NN(FlxObject *, c)->x - self->x)) < 96)) {
			/* FlxG.log("Shooting "+c+" at "+c.x+','+c.y); */
			FlxSprite_play((FlxSprite *)self, "shoot", true);
			FlxSound_play((FlxSound *)Citizen_shootSound, false);
			FlxSound_proximity((FlxSound *)Citizen_shootSound, self->x, self->y, (FlxObject *)AS3_NN(PlayState *, self->playstate)->player, (Number)(FlxG_width), true);
			/* walk 1 pixel towards goal, just to get */
			/* the facing right */
			self->goal = (((AS3_NN(FlxObject *, c)->x > self->x)) ? (self->x + 1) : (self->x - 1));
			FlxSprite_set_facing((FlxSprite *)self, (((self->goal > self->x)) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))));
			AS3_STORE_FIELD(FlxObject *, self, self->target, c);
			self->action = Citizen_SHOOT;
			self->t = 0;
			break;
		}
	}
}

void Citizen_checkWork(Citizen *self, FlxGroup *group)
{
	FlxObject *c = NULL;
	int32_t i = 0;
	AS3_SELF(self);
	for (i = 0; i < AS3_NN(FlxGroup *, group)->length; i++) {
		c = AS3_ITEM_TO(FlxObject *, List_get(AS3_NN(FlxGroup *, group)->members, i), List_getObj(AS3_NN(FlxGroup *, group)->members, i), &FlxObject_class);
		if (c != NULL) {
			if ((self->x > AS3_NN(FlxObject *, c)->x) && ((self->x + self->width) < (AS3_NN(FlxObject *, c)->x + AS3_NN(FlxObject *, c)->width))) {
				if (V_Workable_needsWork((as3_as_Workable((void *)c)))) {
					V_Workable_work((as3_as_Workable((void *)c)), self);
					FlxSprite_play((FlxSprite *)self, "shovel", true);
					self->action = Citizen_SHOVEL;
					self->shovelCooldown = Citizen_SHOVEL_PERIOD;
					self->t = 0;
				}
			}
		}
	}
}

void Citizen_checkGuard(Citizen *self)
{
	int32_t i = 0;
	FlxPoint *pos = NULL;
	AS3_SELF(self);
	if ((self->action == Citizen_IDLE) && ((int64_t)(List_length(AS3_NN(As3List *, AS3_NN(Castle *, self->castle)->archer_positions))) > (int64_t)0)) {
		if (Math_abs((AS3_NN(Castle *, self->castle)->x - self->x)) < 192) {
			for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, AS3_NN(Castle *, self->castle)->archer_positions))); i++) {
				pos = AS3_ITEM_TO(FlxPoint *, List_get(AS3_NN(Castle *, self->castle)->archer_positions, i), List_getObj(AS3_NN(Castle *, self->castle)->archer_positions, i), &FlxPoint_class);
				if (Math_abs(((AS3_NN(Castle *, self->castle)->x + AS3_NN(FlxPoint *, pos)->x) - self->x)) < 4) {
					self->x = (AS3_NN(Castle *, self->castle)->x + AS3_NN(FlxPoint *, pos)->x);
					self->y = (AS3_NN(Castle *, self->castle)->y + AS3_NN(FlxPoint *, pos)->y);
					self->guarding = true;
					FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->archers), FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->characters), (FlxBasic *)self, true));
					List_spliceDrop(AS3_NN(As3List *, AS3_NN(Castle *, self->castle)->archer_positions), i, 1, NULL);
					break;
				}
			}
		}
	}
}

void Citizen_leaveGuard(Citizen *self)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, AS3_NN(Castle *, self->castle)->archer_positions), any_obj(FlxPoint_new(self->x, self->y)));
	FlxGroup_add((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->characters), FlxGroup_remove((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->archers), (FlxBasic *)self, false));
	self->action == Citizen_IDLE;
	self->guarding = false;
}

void Citizen_pickNewGoal(Citizen *self, Number preset)
{
	Attention *a = NULL;
	Shop *shop = NULL;
	As3List *needWork = NULL;
	Number dist = NAN;
	Wall *wall = NULL;
	Wall *closestWall = NULL;
	int32_t i = 0;
	int32_t l = 0;
	int32_t r = 0;
	AS3_SELF(self);
	/* TODO !!! Hunters don't target well at night */
	a = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->fx), &Attention_class), Attention);
	Attention_appearAt((Attention *)a, self);
	if (!(isnan((Number)preset))) {
		self->goal = preset;
		return;
	}
	if (self->occupation == Citizen_POOR) {
		shop = (AS3_AS((void *)FlxGroup_getRandom((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->shops), 0, 0), Shop));
		self->goal = (AS3_NN(Shop *, shop)->x + ((Number)(AS3_NN(Shop *, shop)->width) / 2));
		return;
	}
	if (self->coins > 4) {
		self->goal = AS3_NN(FlxSprite *, AS3_NN(PlayState *, self->playstate)->player)->x;
		return;
	}
	if (self->occupation == Citizen_FARMER) {
		/* Otherwise check for a wall to work on */
		needWork = List_new();
		dist = 1.7976931348623157e+308;
		closestWall = NULL;
		for (i = 0; i < AS3_NN(FlxGroup *, AS3_NN(PlayState *, self->playstate)->walls)->length; i++) {
			wall = AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, AS3_NN(PlayState *, self->playstate)->walls)->members, i)), Wall);
			if (((wall != NULL) && Wall_needsWork((Wall *)wall)) && ((Math_abs((AS3_NN(Wall *, wall)->x - self->x)) < dist))) {
				closestWall = wall;
				dist = Math_abs((AS3_NN(Wall *, wall)->x - self->x));
			}
		}
		if (closestWall != NULL) {
			self->goal = (AS3_NN(Wall *, closestWall)->x + ((Number)(AS3_NN(Wall *, closestWall)->width) / 2));
			return;
		}
	}
	if (self->occupation == Citizen_HUNTER) {
		/* Hunters gather around borders at night */
		if ((AS3_NN(Weather *, AS3_NN(PlayState *, self->playstate)->weather)->timeOfDay >= 0.65) || (AS3_NN(Weather *, AS3_NN(PlayState *, self->playstate)->weather)->timeOfDay < 0.20)) {
			if (self->guardLeftBorder) {
				l = AS3_INT(AS3_NN(PlayState *, self->playstate)->kingdomLeft);
				r = AS3_INT((AS3_NN(PlayState *, self->playstate)->kingdomLeft + 32));
			} else {
				l = AS3_INT((AS3_NN(PlayState *, self->playstate)->kingdomRight - 32));
				r = AS3_INT(AS3_NN(PlayState *, self->playstate)->kingdomRight);
			}
		} else {
			l = AS3_INT((AS3_NN(PlayState *, self->playstate)->kingdomLeft - Citizen_HUNTER_BORDER_RANGE));
			r = AS3_INT((AS3_NN(PlayState *, self->playstate)->kingdomRight + Citizen_HUNTER_BORDER_RANGE));
		}
	} else if (self->occupation == Citizen_BEGGAR) {
		/* Beggars gather outside borders */
		if (FlxGroup_countLiving((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->beggars)) > AS3_NN(PlayState *, self->playstate)->minBeggars) {
			self->hungry++;
			if (self->hungry > Citizen_MAX_HUNGRY) {
				(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self, AS3_NN(PlayState *, self->playstate)->gibs, 1.0, 4, true);
				V_FlxBasic_kill(self);
			}
		}
		if (self->x < ((Number)(*((PlayState_inited ? (void)0 : PlayState_static_init()), &PlayState_GAME_WIDTH)) / 2)) {
			l = AS3_INT((AS3_NN(PlayState *, self->playstate)->kingdomLeft - 256));
			r = AS3_INT(AS3_NN(PlayState *, self->playstate)->kingdomLeft);
		} else {
			l = AS3_INT(AS3_NN(PlayState *, self->playstate)->kingdomRight);
			r = AS3_INT((AS3_NN(PlayState *, self->playstate)->kingdomRight + 256));
		}
	} else {
		/* Move anywhere within the kingdom */
		l = AS3_INT(AS3_NN(PlayState *, self->playstate)->kingdomLeft);
		r = AS3_INT(AS3_NN(PlayState *, self->playstate)->kingdomRight);
	}
	self->goal = AS3_INT(((FlxG_random() * (((int64_t)r - l))) + l));
	/*FlxG.log("Citizen (" + occupation + ") picked goal " + goal)*/
}

void Citizen_animationFrame(Citizen *self, const char *animName, uint32_t frameNum, uint32_t frameIndex)
{
	Dust *d = NULL;
	AS3_SELF(self);
	if (as3_streq(animName, "give") && ((int64_t)frameNum == (int64_t)2)) {
		self->action = Citizen_IDLE;
		FlxSprite_play((FlxSprite *)self, "idle", false);
	}
	if (as3_streq(animName, "shovel")) {
		d = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->fx), &Dust_class), Dust);
		V_FlxObject_reset(d, (self->x + ((((FlxSprite_get_facing((FlxSprite *)self) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)))) ? 14 : (-6)))), (self->y + 19));
	}
}

void Citizen_update(Citizen *self)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, self->acceleration)->x = 0;
	self->t += FlxG_elapsed;
	self->shovelCooldown -= FlxG_elapsed;
	self->giveCooldown -= FlxG_elapsed;
	/* IDLE MOVING AROUND */
	if (self->guarding && (self->occupation == Citizen_HUNTER)) {
		FlxSprite_play((FlxSprite *)self, "idle", false);
		FlxSprite_set_facing((FlxSprite *)self, (((self->goal > self->x)) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))));
	} else if (self->action == Citizen_IDLE) {
		FlxSprite_set_facing((FlxSprite *)self, (((self->goal > self->x)) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))));
		/* Near Goal */
		if (Math_abs((self->goal - self->x)) < 2) {
			if ((self->t > 2.0) && (FlxG_random() < 0.3)) {
				self->t = 0;
				Citizen_pickNewGoal((Citizen *)self, NAN);
			} else {
				FlxSprite_play((FlxSprite *)self, "idle", false);
			}
			/* Far away from goal */
		} else {
			FlxSprite_play((FlxSprite *)self, "walk", false);
			AS3_NN(FlxPoint *, self->acceleration)->x = (((FlxSprite_get_facing((FlxSprite *)self) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)))) ? (AS3_NN(FlxPoint *, self->maxVelocity)->x * 10) : ((-(AS3_NN(FlxPoint *, self->maxVelocity)->x)) * 10));
			self->y = (AS3_NN(PlayState *, self->playstate)->groundHeight - self->height);
		}
	}
	/* Specific Behavior */
	if (self->occupation == Citizen_HUNTER) {
		/* Shooting cycle */
		if ((self->action == Citizen_SHOOT) && (self->t > 0.16)) {
			Arrow_shotFrom((Arrow *)(AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->arrows), &Arrow_class), Arrow)), self, self->target);
			self->t = 0;
			self->action = Citizen_JUST_SHOT;
		} else if ((self->action == Citizen_JUST_SHOT) && (self->t > ((self->guarding ? Citizen_SHOOT_COOLDOWN_GUARD : Citizen_SHOOT_COOLDOWN)))) {
			self->t = 0;
			self->action = Citizen_IDLE;
		} else if (self->action == Citizen_IDLE) {
			Citizen_checkShootable((Citizen *)self, AS3_NN(PlayState *, self->playstate)->trolls);
			Citizen_checkShootable((Citizen *)self, AS3_NN(PlayState *, self->playstate)->trollsNoCollide);
			/* Check for idle again since we could be shooting a Troll. */
			if (self->action == Citizen_IDLE) {
				Citizen_checkShootable((Citizen *)self, AS3_NN(PlayState *, self->playstate)->bunnies);
			}
		}
		/* Check if we need to take up a guard post. */
		Citizen_checkGuard((Citizen *)self);
	} else if (self->occupation == Citizen_FARMER) {
		if ((self->action == Citizen_JUST_HACKED) && (self->t > Citizen_HACK_COOLDOWN)) {
			self->t = 0;
			self->action = Citizen_IDLE;
		}
		if ((self->shovelCooldown <= 0) && (self->action == Citizen_IDLE)) {
			Citizen_checkWork((Citizen *)self, AS3_NN(PlayState *, self->playstate)->walls);
			Citizen_checkWork((Citizen *)self, AS3_NN(PlayState *, self->playstate)->farmlands);
		} else if ((self->action == Citizen_SHOVEL) && (self->t > Citizen_SHOVEL_TIME)) {
			self->t = 0;
			self->action = Citizen_IDLE;
		}
	} else if (self->occupation == Citizen_BEGGAR) {
		if ((self->action == Citizen_COWER) && (self->t > Citizen_COWER_COOLDOWN)) {
			self->t = 0;
			self->action = Citizen_IDLE;
		}
	}
	SUPER(FlxBasic_update((FlxBasic *)self));
}

bool Citizen_inited;
void Citizen_static_init(void)
{
	if (Citizen_inited)
		return;
	Citizen_inited = true;
	FlxSprite_static_init();
	Citizen_shootSound = FlxG_loadSound(Citizen_ShootSound, 1.0, false, false, false, NULL);
}
