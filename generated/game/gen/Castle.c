/* Castle.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

const char Castle_CastleImg[] = "/assets/gfx/castle.png";
int32_t Castle_POST = 0;
int32_t Castle_PLATFORM = 1;
int32_t Castle_WATCHTOWER = 2;
int32_t Castle_STONETOWER = 3;
int32_t Castle_CASTLE = 4;
Number Castle_BUILD_COOLDOWN = NAN;
As3List *Castle_ARCHER_POSITIONS;
As3List *Castle_ARCHER_POSITION_INDEX;

static const GameVT Castle_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Castle_update,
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
	.Buildable_canBuild = (void *)Castle_canBuild,
	.Buildable_build = (void *)Castle_build,
};
static const As3GcRef Castle_gcRefs[] = {
	{(uint16_t)offsetof(Castle, cameras), 0},
	{(uint16_t)offsetof(Castle, velocity), 0},
	{(uint16_t)offsetof(Castle, acceleration), 0},
	{(uint16_t)offsetof(Castle, drag), 0},
	{(uint16_t)offsetof(Castle, maxVelocity), 0},
	{(uint16_t)offsetof(Castle, scrollFactor), 0},
	{(uint16_t)offsetof(Castle, _point), 0},
	{(uint16_t)offsetof(Castle, _rect), 0},
	{(uint16_t)offsetof(Castle, last), 0},
	{(uint16_t)offsetof(Castle, path), 0},
	{(uint16_t)offsetof(Castle, origin), 0},
	{(uint16_t)offsetof(Castle, offset), 0},
	{(uint16_t)offsetof(Castle, scale), 0},
	{(uint16_t)offsetof(Castle, blend), 0},
	{(uint16_t)offsetof(Castle, framePixels), 0},
	{(uint16_t)offsetof(Castle, _animations), 0},
	{(uint16_t)offsetof(Castle, _curAnim), 0},
	{(uint16_t)offsetof(Castle, _callback), 1},
	{(uint16_t)offsetof(Castle, _pixels), 0},
	{(uint16_t)offsetof(Castle, _flashPoint), 0},
	{(uint16_t)offsetof(Castle, _flashRect), 0},
	{(uint16_t)offsetof(Castle, _flashRect2), 0},
	{(uint16_t)offsetof(Castle, _flashPointZero), 0},
	{(uint16_t)offsetof(Castle, _colorTransform), 0},
	{(uint16_t)offsetof(Castle, _matrix), 0},
	{(uint16_t)offsetof(Castle, playstate), 0},
	{(uint16_t)offsetof(Castle, light), 0},
	{(uint16_t)offsetof(Castle, lights), 0},
	{(uint16_t)offsetof(Castle, archers), 0},
	{(uint16_t)offsetof(Castle, archer_positions), 0},
};
const As3Class Castle_class = {
	"Castle", &FlxSprite_class, NULL,
	.gvt = &Castle_gvt,
	.gcRefs = Castle_gcRefs,
	.gcRefCount = 30,
};

Castle *Castle_new(Number X, Number Y)
{
	if (!Castle_inited)
		Castle_static_init();
	Castle *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Castle_class;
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
	self->capacity = 0;
	self->baseY = NAN;
	Castle_ctor(self, X, Y);
	return self;
}

void Castle_ctor(Castle *self, Number X, Number Y)
{
	AS3_STORE_FIELD(As3List *, self, self->archer_positions, List_new());
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	self->baseY = (Y + 1);
	self->moves = false;
	AS3_STORE_FIELD(PlayState *, self, self->playstate, (AS3_AS((void *)FlxG_get_state(), PlayState)));
	AS3_STORE_FIELD(FlxGroup *, self, self->lights, AS3_NN(PlayState *, self->playstate)->lights);
	AS3_STORE_FIELD(FlxGroup *, self, self->archers, AS3_NN(PlayState *, self->playstate)->archers);
	AS3_STORE_WB(Castle *, AS3_NN(PlayState *, self->playstate)->castle, self);
	FlxSprite_loadGraphic((FlxSprite *)self, Castle_CastleImg, true, true, 128, 96, false);
	FlxSprite_addAnimation((FlxSprite *)self, "stages", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7), any_num(8), any_num(9), any_num(10), any_num(11), any_num(12), any_num(13), any_num(14)), 1, true);
	Castle_morph((Castle *)self, Castle_POST);
	AS3_STORE_FIELD(Light *, self, self->light, (Light *)Campfire_new((self->x + ((Number)self->width / 2)), (self->y + self->height)));
	FlxGroup_add((FlxGroup *)self->lights, (FlxBasic *)self->light);
}

void Castle_morph(Castle *self, int32_t stage)
{
	Citizen *archer = NULL;
	uint32_t _i1;
	As3List *_l1;
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->archer_positions, ((As3List *)any_to_obj(dyn_callv_site(&_dx1, &Castle_class, dyn_index_in(&Castle_class, any_obj(Castle_ARCHER_POSITIONS), List_get(Castle_ARCHER_POSITION_INDEX, stage)), "slice", 0, NULL))));
	for (_l1 = AS3_NN(FlxGroup *, self->archers)->members, _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		if (!list_has_item(_l1, _i1))
			continue;
		archer = AS3_ITEM_TO(Citizen *, List_get(_l1, _i1), List_getObj(_l1, _i1), &Citizen_class);
		if (archer != NULL) {
			Citizen_leaveGuard((Citizen *)archer);
		}
	}
	FlxSprite_set_frame((FlxSprite *)self, AS3_UINT(stage));
	/* switch(stage){ */
	/* case POST: */
	/* loadGraphic(Castle1Img); */
	/* break; */
	/* case PLATFORM: */
	/* loadGraphic(Castle2Img); */
	/* break; */
	/* case WATCHTOWER: */
	/* loadGraphic(Castle3Img); */
	/* break; */
	/* case STONETOWER: */
	/* loadGraphic(Castle4Img); */
	/* break; */
	/* case CASTLE: */
	/* loadGraphic(Castle5Img); */
	/* break; */
	/* } */
	self->stage = stage;
	self->height = 84;
	self->y = ((self->baseY + 96) - self->height);
	AS3_NN(FlxPoint *, self->offset)->y = (96 - self->height);
}

void Castle_build(Castle *self)
{
	AS3_SELF(self);
	if ((int64_t)self->stage < (int64_t)(AS3_NN(As3List *, Castle_ARCHER_POSITION_INDEX)->length)) {
		self->t = 0;
		(Utils_inited ? (void)0 : Utils_static_init()), Utils_explode((FlxSprite *)self, AS3_NN(PlayState *, self->playstate)->gibs, 0.4, 4, true);
		Castle_morph((Castle *)self, (int32_t)(uint32_t)(((int64_t)self->stage + 1)));
		/* flicker(); */
	}
}

bool Castle_canBuild(Castle *self)
{
	AS3_SELF(self);
	return (((self->t > Castle_BUILD_COOLDOWN) && (self->stage < 14)));
	return false;
}

void Castle_update(Castle *self)
{
	PlayState *_t1;
	PlayState *_t2;
	AS3_SELF(self);
	self->t += FlxG_elapsed;
	_t1 = self->playstate, AS3_NN(PlayState *, _t1)->kingdomRight = Math_max(AS3_NN(PlayState *, self->playstate)->kingdomRight, (self->x + self->width));
	_t2 = self->playstate, AS3_NN(PlayState *, _t2)->kingdomLeft = Math_min(AS3_NN(PlayState *, self->playstate)->kingdomLeft, self->x);
}

bool Castle_inited;
void Castle_static_init(void)
{
	if (Castle_inited)
		return;
	Castle_inited = true;
	FlxSprite_static_init();
	Any _t1;
	Any _t2;
	Any _t3;
	Any _t4;
	Any _t5;
	Any _t6;
	Any _t7;
	Any _t8;
	Any _t9;
	Any _t10;
	Any _t11;
	Any _t12;
	Any _t13;
	Any _t14;
	Any _t15;
	Castle_BUILD_COOLDOWN = ((*((PlayState_inited ? (void)0 : PlayState_static_init()), &PlayState_CHEATS)) ? 1 : 15);
	Castle_ARCHER_POSITIONS = (_t12 = any_obj(LIST(any_obj(FlxPoint_new((Number)(((int64_t)58 - 32)), (Number)(((int64_t)((int64_t)104 - 32) - 12)))))), _t13 = any_obj((_t1 = any_obj(FlxPoint_new((Number)(((int64_t)48 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12)))), LIST(_t1, any_obj(FlxPoint_new((Number)(((int64_t)136 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12))))))), _t14 = any_obj((_t2 = any_obj(FlxPoint_new((Number)(((int64_t)48 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12)))), _t3 = any_obj(FlxPoint_new((Number)(((int64_t)136 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12)))), LIST(_t2, _t3, any_obj(FlxPoint_new(60, (Number)(((int64_t)((int64_t)46 - 32) - 12))))))), _t15 = any_obj((_t4 = any_obj(FlxPoint_new((Number)(((int64_t)48 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12)))), _t5 = any_obj(FlxPoint_new((Number)(((int64_t)136 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12)))), _t6 = any_obj(FlxPoint_new(45, (Number)(((int64_t)((int64_t)46 - 32) - 12)))), LIST(_t4, _t5, _t6, any_obj(FlxPoint_new(75, (Number)(((int64_t)((int64_t)46 - 32) - 12))))))), LIST(_t12, _t13, _t14, _t15, any_obj((_t7 = any_obj(FlxPoint_new((Number)(((int64_t)48 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12)))), _t8 = any_obj(FlxPoint_new((Number)(((int64_t)136 - 32)), (Number)(((int64_t)((int64_t)91 - 32) - 12)))), _t9 = any_obj(FlxPoint_new(38, (Number)(((int64_t)((int64_t)46 - 32) - 12)))), _t10 = any_obj(FlxPoint_new(83, (Number)(((int64_t)((int64_t)46 - 32) - 12)))), _t11 = any_obj(FlxPoint_new(27, (Number)(((int64_t)((int64_t)64 - 32) - 12)))), LIST(_t7, _t8, _t9, _t10, _t11, any_obj(FlxPoint_new(93, (Number)(((int64_t)((int64_t)64 - 32) - 12)))))))));
	Castle_ARCHER_POSITION_INDEX = LIST(any_num(0), any_num(0), any_num(1), any_num(1), any_num(1), any_num(2), any_num(2), any_num(2), any_num(2), any_num(3), any_num(3), any_num(3), any_num(3), any_num(3), any_num(4));
}
