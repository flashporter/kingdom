/* Player.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Player_PlayerImg[] = "/assets/gfx/king.png";
const char Player_PickupSound[] = "/assets/sound/pickup.mp3";
const char Player_BuildSound[] = "/assets/sound/build.mp3";
const char Player_ThrowSound[] = "/assets/sound/throw.mp3";
const char Player_StolenSound[] = "/assets/sound/stolen.mp3";
FlxSound *Player_pickupSound;
uint32_t Player_BASE_SKIN = 0xFFedbebfu;
uint32_t Player_BASE_DARK = 0xFFbd9898u;
uint32_t Player_BASE_EYES = 0xFFa18383u;
Number Player_MAX_SPEED = 80;
Number Player_MIN_SPEED = 25;
Number Player_MAX_FOOD_BONUS = 50;
Number Player_MAX_FOOD = 100;
Number Player_HIT_RATE = 0.2;
Number Player_SELECT_DISTANCE = 10;

static const GameVT Player_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Player_update,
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
static const As3GcRef Player_gcRefs[] = {
	{(uint16_t)offsetof(Player, cameras), 0},
	{(uint16_t)offsetof(Player, velocity), 0},
	{(uint16_t)offsetof(Player, acceleration), 0},
	{(uint16_t)offsetof(Player, drag), 0},
	{(uint16_t)offsetof(Player, maxVelocity), 0},
	{(uint16_t)offsetof(Player, scrollFactor), 0},
	{(uint16_t)offsetof(Player, _point), 0},
	{(uint16_t)offsetof(Player, _rect), 0},
	{(uint16_t)offsetof(Player, last), 0},
	{(uint16_t)offsetof(Player, path), 0},
	{(uint16_t)offsetof(Player, origin), 0},
	{(uint16_t)offsetof(Player, offset), 0},
	{(uint16_t)offsetof(Player, scale), 0},
	{(uint16_t)offsetof(Player, blend), 0},
	{(uint16_t)offsetof(Player, framePixels), 0},
	{(uint16_t)offsetof(Player, _animations), 0},
	{(uint16_t)offsetof(Player, _curAnim), 0},
	{(uint16_t)offsetof(Player, _callback), 1},
	{(uint16_t)offsetof(Player, _pixels), 0},
	{(uint16_t)offsetof(Player, _flashPoint), 0},
	{(uint16_t)offsetof(Player, _flashRect), 0},
	{(uint16_t)offsetof(Player, _flashRect2), 0},
	{(uint16_t)offsetof(Player, _flashPointZero), 0},
	{(uint16_t)offsetof(Player, _colorTransform), 0},
	{(uint16_t)offsetof(Player, _matrix), 0},
	{(uint16_t)offsetof(Player, playstate), 0},
	{(uint16_t)offsetof(Player, selectedBuilding), 0},
	{(uint16_t)offsetof(Player, floatCoin), 0},
};
const As3Class Player_class = {
	"Player", &FlxSprite_class, NULL,
	.gvt = &Player_gvt,
	.gcRefs = Player_gcRefs,
	.gcRefCount = 28,
};

Player *Player_new(int32_t X, int32_t Y)
{
	if (!Player_inited)
		Player_static_init();
	Player *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Player_class;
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
	AS3_STORE_FIELD(FlxSprite *, self, self->selectedBuilding, NULL);
	AS3_STORE_FIELD(CoinFloat *, self, self->floatCoin, NULL);
	self->lastMoved = 0;
	self->food = 100;
	self->hasCrown = true;
	self->lastTrollHit = 0;
	self->coins = 7;
	Player_ctor(self, X, Y);
	return self;
}

void Player_ctor(Player *self, int32_t X, int32_t Y)
{
	Number d = NAN;
	uint32_t skin = 0;
	BitmapData *_t1;
	uint32_t _t2;
	BitmapData *_t3;
	uint32_t _t4;
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	self->y = 100;
	/* 132 (land height) - 32 (player height) */
	FlxSprite_loadGraphic((FlxSprite *)self, Player_PlayerImg, true, true, 64, 64, false);
	self->width = 20;
	self->height = 32;
	AS3_NN(FlxPoint *, self->offset)->x = 22;
	AS3_NN(FlxPoint *, self->offset)->y = 32;
	AS3_NN(FlxPoint *, self->maxVelocity)->x = Player_MAX_SPEED;
	AS3_NN(FlxPoint *, self->drag)->x = (AS3_NN(FlxPoint *, self->maxVelocity)->x * 5);
	AS3_STORE_FIELD(PlayState *, self, self->playstate, (AS3_AS((void *)FlxG_get_state(), PlayState)));
	FlxSprite_addAnimation((FlxSprite *)self, "walk_slow", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7)), 10, true);
	FlxSprite_addAnimation((FlxSprite *)self, "walk_fast", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7)), 15, true);
	FlxSprite_addAnimation((FlxSprite *)self, "stand", LIST(any_num(8)), 10, true);
	FlxSprite_addAnimation((FlxSprite *)self, "eat", LIST(any_num(9), any_num(10)), 5, true);
	FlxSprite_addAnimation((FlxSprite *)self, "nocrown", LIST(any_num(11)), 10, true);
	FlxSprite_play((FlxSprite *)self, "stand", false);
	AS3_STORE_WB(FlxSprite *, AS3_NN(PlayState *, self->playstate)->player, (FlxSprite *)self);
	d = (Math_random() * 20);
	skin = ((Utils_inited ? (void)0 : Utils_static_init()), Utils_HSVtoRGB(d, (0.19 + (((Number)d / 100))), (0.97 - (((Number)d / 33)))));
	(Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(FlxSprite_get_pixels((FlxSprite *)self), Player_BASE_SKIN, skin);
	_t1 = FlxSprite_get_pixels((FlxSprite *)self), _t2 = Player_BASE_DARK, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(_t1, _t2, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(skin, 0xFF000000u, 0.2))));
	_t3 = FlxSprite_get_pixels((FlxSprite *)self), _t4 = Player_BASE_EYES, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_replaceColor(_t3, _t4, ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(skin, 0xFF000000u, 0.5))));
}

void Player_changeCoins(Player *self, int32_t amt)
{
	AS3_SELF(self);
	if (amt > 0) {
		FlxSound_play((FlxSound *)Player_pickupSound, false);
		FlxSound_proximity((FlxSound *)Player_pickupSound, self->x, self->y, (FlxObject *)self, (Number)(FlxG_width), true);
	}
	self->coins += amt;
	PlayState_showCoins((PlayState *)self->playstate);
}

void Player_hitByTroll(Player *self, Troll *troll)
{
	Coin *c = NULL;
	AS3_SELF(self);
	if (AS3_NN(Troll *, troll)->hasCoin) {
		return;
	}
	if (self->lastTrollHit < Player_HIT_RATE) {
		return;
	}
	self->lastTrollHit = 0;
	/* If the player has coins, lose one and return. */
	if (self->coins > 0) {
		c = (AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->coins), &Coin_class), Coin));
		Coin_drop((Coin *)c, (FlxSprite *)self, (FlxObject *)troll, true);
		AS3_NN(Coin *, c)->justThrown = true;
		FlxSound_proximity((FlxSound *)(FlxG_play(Player_StolenSound, 1.0, false, true)), self->x, self->y, (FlxObject *)self, (Number)(FlxG_width), true);
		Player_changeCoins((Player *)self, (-1));
		FlxG_shake(0.05, 0.5, any_obj(NULL), true, 0);
		return;
	}
	if (self->hasCrown) {
		FlxG_flash(0xFFFFFFFFu, 0.1, any_obj(NULL), false);
		Troll_stealCrown((Troll *)troll);
		Player_lostCrown((Player *)self, (FlxObject *)troll);
		PlayState_crownStolen((PlayState *)self->playstate);
	}
}

void Player_lostCrown(Player *self, FlxObject *troll)
{
	AS3_SELF(self);
	self->hasCrown = false;
	FlxSprite_set_facing((FlxSprite *)self, ((AS3_NN(FlxObject *, troll)->x > self->x) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT))));
	FlxSprite_play((FlxSprite *)self, "nocrown", false);
	FlxSound_proximity((FlxSound *)(FlxG_play(Player_StolenSound, 1.0, false, true)), self->x, self->y, (FlxObject *)self, (Number)(FlxG_width), true);
	(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self, AS3_NN(PlayState *, self->playstate)->gibs, 1, 4, true);
}

void Player_pickup(Player *self, FlxObject *coin)
{
	Coin *c = NULL;
	AS3_SELF(self);
	if (!(AS3_NN(FlxObject *, coin)->alive)) {
		return;
	}
	c = AS3_AS((void *)coin, Coin);
	/* Return if the coin doesn't belong to me. */
	if (AS3_NN(Coin *, c)->justThrown) {
		return;
	}
	V_FlxBasic_kill(c);
	Player_changeCoins((Player *)self, 1);
}

void Player_update(Player *self)
{
	Number headPos = NAN;
	int32_t onTile = 0;
	Citizen *cit = NULL;
	Citizen *closestCitizen = NULL;
	Number closest = NAN;
	int32_t i = 0;
	Coin *c = NULL;
	FlxPoint *_t1;
	Number _t2;
	FlxPoint *_t3;
	FlxPoint *_t4;
	AS3_SELF(self);
	self->lastTrollHit += FlxG_elapsed;
	/* Check for movement input */
	AS3_NN(FlxPoint *, self->acceleration)->x = 0;
	if (!self->hasCrown) {
		return;
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT || AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		self->lastMoved = 0;
		if (self->food > 0) {
			self->food -= FlxG_elapsed;
		}
		_t1 = self->maxVelocity, AS3_NN(FlxPoint *, _t1)->x = (_t2 = Player_MIN_SPEED, (_t2 + (Math_min(1, ((Number)self->food / Player_MAX_FOOD_BONUS)) * ((Player_MAX_SPEED - Player_MIN_SPEED)))));
		if (!(AS3_NN(PlayState *, self->playstate)->horseAdvice) && (self->food < 10)) {
			AS3_NN(PlayState *, self->playstate)->horseAdvice = true;
			PlayState_showText((PlayState *)self->playstate, "Horse is tired. Let him rest on the grass.");
		}
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->LEFT) {
		AS3_NN(FlxPoint *, self->acceleration)->x = ((-(AS3_NN(FlxPoint *, self->maxVelocity)->x)) * 4);
		FlxSprite_set_facing((FlxSprite *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)));
		if (AS3_NN(FlxPoint *, self->maxVelocity)->x > (Player_MIN_SPEED + 15)) {
			FlxSprite_play((FlxSprite *)self, "walk_fast", false);
		} else {
			FlxSprite_play((FlxSprite *)self, "walk_slow", false);
		}
	} else if (AS3_NN(Keyboard *, FlxG_keys)->RIGHT) {
		AS3_NN(FlxPoint *, self->acceleration)->x = (AS3_NN(FlxPoint *, self->maxVelocity)->x * 4);
		FlxSprite_set_facing((FlxSprite *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)));
		if (AS3_NN(FlxPoint *, self->maxVelocity)->x > (Player_MIN_SPEED + 15)) {
			FlxSprite_play((FlxSprite *)self, "walk_fast", false);
		} else {
			FlxSprite_play((FlxSprite *)self, "walk_slow", false);
		}
	} else {
		self->lastMoved += FlxG_elapsed;
		if ((self->lastMoved > 1) && (self->food < Player_MAX_FOOD)) {
			/* Check if on grass */
			headPos = (((self->x + ((Number)self->width / 2))) + (((FlxSprite_get_facing((FlxSprite *)self) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT))) ? 25 : (-25))));
			onTile = (int32_t)(FlxTilemap_getTile((FlxTilemap *)(AS3_NN(PlayState *, self->playstate)->floor_), AS3_UINT(((Number)headPos / 32)), 4));
			if ((((onTile >= 7) && (onTile <= 11))) || (((onTile >= 17) && (onTile <= 18)))) {
				FlxSprite_play((FlxSprite *)self, "eat", false);
				self->food += (FlxG_elapsed * 10);
			} else {
				FlxSprite_play((FlxSprite *)self, "stand", false);
			}
		} else {
			FlxSprite_play((FlxSprite *)self, "stand", false);
		}
	}
	if (AS3_NN(Keyboard *, FlxG_keys)->SHIFT && (*((PlayState_inited ? (void)0 : PlayState_static_init()), &PlayState_CHEATS))) {
		AS3_NN(FlxPoint *, self->velocity)->x *= 10;
	}
	if (Input_justPressed((Input *)FlxG_keys, "DOWN")) {
		if (self->coins <= 0) {
			PlayState_showCoins((PlayState *)self->playstate);
		} else {
			if (self->selectedBuilding != NULL) {
				Player_changeCoins((Player *)self, (-1));
				Player_giveCoin((Player *)self, self->selectedBuilding);
			} else {
				closestCitizen = NULL;
				closest = 1000000;
				for (i = 0; i < AS3_NN(FlxGroup *, AS3_NN(PlayState *, self->playstate)->beggars)->length; i++) {
					cit = (AS3_AS(any_to_inst(List_get(AS3_NN(FlxGroup *, AS3_NN(PlayState *, self->playstate)->beggars)->members, i)), Citizen));
					if (Math_abs((((AS3_NN(Citizen *, cit)->x + ((Number)(AS3_NN(Citizen *, cit)->width) / 2))) - ((self->x + ((Number)self->width / 2))))) < closest) {
						closestCitizen = cit;
						closest = Math_abs((((AS3_NN(Citizen *, cit)->x + ((Number)(AS3_NN(Citizen *, cit)->width) / 2))) - ((self->x + ((Number)self->width / 2)))));
					}
				}
				if (AS3_NN(PlayState *, self->playstate)->recruitedCitizen || (closest < 64)) {
					c = (AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, self->playstate)->coins), &Coin_class), Coin));
					Coin_drop((Coin *)c, (FlxSprite *)self, (FlxObject *)closestCitizen, false);
					AS3_NN(Coin *, c)->justThrown = true;
					FlxSound_proximity((FlxSound *)(FlxG_play(Player_ThrowSound, 1.0, false, true)), self->x, self->y, (FlxObject *)self, (Number)(FlxG_width), true);
					Player_changeCoins((Player *)self, (-1));
				}
			}
		}
	}
	SUPER(FlxBasic_update((FlxBasic *)self));
	/* Find selected shop/wall */
	if (self->selectedBuilding != NULL) {
		if (Math_abs((((AS3_NN(FlxSprite *, self->selectedBuilding)->x + ((Number)(AS3_NN(FlxSprite *, self->selectedBuilding)->width) / 2))) - ((self->x + ((Number)self->width / 2))))) > (Player_SELECT_DISTANCE * 2)) {
			Player_deselect((Player *)self, self->selectedBuilding);
		}
	} else if (AS3_NN(PlayState *, self->playstate)->recruitedCitizen) {
		Player_checkSelectable((Player *)self, AS3_NN(PlayState *, self->playstate)->objects);
		Player_checkSelectable((Player *)self, AS3_NN(PlayState *, self->playstate)->shops);
		Player_checkSelectable((Player *)self, AS3_NN(PlayState *, self->playstate)->walls);
	}
	/* CAP WALKING AT LEVEL ENDS */
	if (self->x < 0) {
		_t3 = self->velocity, AS3_NN(FlxPoint *, _t3)->x = Math_max(AS3_NN(FlxPoint *, self->velocity)->x, 0);
	} else if ((self->x + self->width) > (*((PlayState_inited ? (void)0 : PlayState_static_init()), &PlayState_GAME_WIDTH))) {
		_t4 = self->velocity, AS3_NN(FlxPoint *, _t4)->x = Math_min(AS3_NN(FlxPoint *, self->velocity)->x, 0);
	}
}

void Player_checkSelectable(Player *self, FlxGroup *group)
{
	int32_t i = 0;
	FlxSprite *b = NULL;
	AS3_SELF(self);
	for (i = 0; i < AS3_NN(FlxGroup *, group)->length; i++) {
		b = AS3_ITEM_TO(FlxSprite *, List_get(AS3_NN(FlxGroup *, group)->members, i), List_getObj(AS3_NN(FlxGroup *, group)->members, i), &FlxSprite_class);
		if ((b != NULL) && (Math_abs((((AS3_NN(FlxSprite *, b)->x + ((Number)(AS3_NN(FlxSprite *, b)->width) / 2))) - ((self->x + ((Number)self->width / 2))))) <= Player_SELECT_DISTANCE)) {
			if (V_Buildable_canBuild((as3_as_Buildable((void *)b)))) {
				Player_select((Player *)self, b);
			}
		}
	}
}

void Player_select(Player *self, FlxSprite *building)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(FlxSprite *, self, self->selectedBuilding, building);
	if (self->floatCoin == NULL) {
		FlxGroup_add((FlxGroup *)self->playstate, (FlxBasic *)(AS3_STORE_FIELD(CoinFloat *, self, self->floatCoin, CoinFloat_new())));
	}
	AS3_NN(CoinFloat *, self->floatCoin)->visible = true;
	CoinFloat_float((CoinFloat *)self->floatCoin, self->selectedBuilding);
}

void Player_deselect(Player *self, FlxSprite *building)
{
	AS3_SELF(self);
	V_FlxSprite_set_color(self->selectedBuilding, 0xFFFFFFFFu);
	AS3_STORE_FIELD(FlxSprite *, self, self->selectedBuilding, NULL);
	AS3_NN(CoinFloat *, self->floatCoin)->visible = false;
}

void Player_giveCoin(Player *self, FlxSprite *building)
{
	void *_t1;
	AS3_SELF(self);
	V_Buildable_build((_t1 = (void *)building, _t1 == NULL || as3_is_Buildable(_t1) ? (Buildable *)_t1 : (Buildable *)as3_cast_fail(any_obj(_t1), "Buildable")));
	FlxSound_proximity((FlxSound *)(FlxG_play(Player_BuildSound, 1.0, false, true)), self->x, self->y, (FlxObject *)self, (Number)(FlxG_width), true);
	Player_deselect((Player *)self, building);
}

bool Player_inited;
void Player_static_init(void)
{
	if (Player_inited)
		return;
	Player_inited = true;
	FlxSprite_static_init();
	Player_pickupSound = FlxG_loadSound(Player_PickupSound, 1.0, false, false, false, NULL);
}
