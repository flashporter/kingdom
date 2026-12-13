/* Shop.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Shop_Img[] = "/assets/gfx/shop.png";
int32_t Shop_SCYTHES = 1;
int32_t Shop_BOWS = 2;

static const GameVT Shop_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Shop_update,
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
	.Buildable_canBuild = (void *)Shop_canBuild,
	.Buildable_build = (void *)Shop_build,
};
static const As3GcRef Shop_gcRefs[] = {
	{(uint16_t)offsetof(Shop, cameras), 0},
	{(uint16_t)offsetof(Shop, velocity), 0},
	{(uint16_t)offsetof(Shop, acceleration), 0},
	{(uint16_t)offsetof(Shop, drag), 0},
	{(uint16_t)offsetof(Shop, maxVelocity), 0},
	{(uint16_t)offsetof(Shop, scrollFactor), 0},
	{(uint16_t)offsetof(Shop, _point), 0},
	{(uint16_t)offsetof(Shop, _rect), 0},
	{(uint16_t)offsetof(Shop, last), 0},
	{(uint16_t)offsetof(Shop, path), 0},
	{(uint16_t)offsetof(Shop, origin), 0},
	{(uint16_t)offsetof(Shop, offset), 0},
	{(uint16_t)offsetof(Shop, scale), 0},
	{(uint16_t)offsetof(Shop, blend), 0},
	{(uint16_t)offsetof(Shop, framePixels), 0},
	{(uint16_t)offsetof(Shop, _animations), 0},
	{(uint16_t)offsetof(Shop, _curAnim), 0},
	{(uint16_t)offsetof(Shop, _callback), 1},
	{(uint16_t)offsetof(Shop, _pixels), 0},
	{(uint16_t)offsetof(Shop, _flashPoint), 0},
	{(uint16_t)offsetof(Shop, _flashRect), 0},
	{(uint16_t)offsetof(Shop, _flashRect2), 0},
	{(uint16_t)offsetof(Shop, _flashPointZero), 0},
	{(uint16_t)offsetof(Shop, _colorTransform), 0},
	{(uint16_t)offsetof(Shop, _matrix), 0},
};
const As3Class Shop_class = {
	"Shop", &FlxSprite_class, NULL,
	.gvt = &Shop_gvt,
	.gcRefs = Shop_gcRefs,
	.gcRefCount = 25,
};

Shop *Shop_new(int32_t X, int32_t Y)
{
	if (!Shop_inited)
		Shop_static_init();
	Shop *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Shop_class;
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
	self->supply = 0;
	Shop_ctor(self, X, Y);
	return self;
}

void Shop_ctor(Shop *self, int32_t X, int32_t Y)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, (Number)(((int64_t)Y + 2)), NULL));
	if (X > ((Number)(*((PlayState_inited ? (void)0 : PlayState_static_init()), &PlayState_GAME_WIDTH)) / 2)) {
		self->type = Shop_BOWS;
	} else {
		self->type = Shop_SCYTHES;
	}
	FlxSprite_loadGraphic((FlxSprite *)self, Shop_Img, true, false, 0, 0, false);
	self->width = 56;
	AS3_NN(FlxPoint *, self->offset)->x = 4;
	self->x += 4;
	self->height = 46;
	AS3_NN(FlxPoint *, self->offset)->y = 18;
	self->y += 18;
	self->moves = false;
	Shop_updateAppearance((Shop *)self);
}

void Shop_update(Shop *self)
{
	AS3_SELF(self);
	if (self->supply > 0) {
		FlxG_overlap((FlxBasic *)self, (FlxBasic *)AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->characters, any_fn(self, (void *)Shop_equip), any_obj(NULL));
	}
}

void Shop_equip(Shop *self, FlxObject *shop, FlxObject *char_)
{
	Citizen *cit = NULL;
	AS3_SELF(self);
	if (self->supply <= 0) {
		return;
	}
	cit = AS3_AS((void *)char_, Citizen);
	if (AS3_NN(Citizen *, cit)->occupation == Citizen_POOR) {
		self->supply--;
		if (self->type == Shop_BOWS) {
			Citizen_morph((Citizen *)cit, Citizen_HUNTER);
		} else {
			Citizen_morph((Citizen *)cit, Citizen_FARMER);
		}
		Shop_updateAppearance((Shop *)self);
	}
}

void Shop_setSupply(Shop *self, int32_t s)
{
	AS3_SELF(self);
	self->supply = s;
	Shop_updateAppearance((Shop *)self);
}

void Shop_updateAppearance(Shop *self)
{
	AS3_SELF(self);
	FlxSprite_set_frame((FlxSprite *)self, AS3_UINT(self->supply));
	if (self->type == Shop_BOWS) {
		FlxSprite_set_frame((FlxSprite *)self, (uint32_t)(((int64_t)(FlxSprite_get_frame((FlxSprite *)self)) + 5)));
	}
}

bool Shop_canBuild(Shop *self)
{
	AS3_SELF(self);
	return ((self->supply < 4));
	return false;
}

void Shop_build(Shop *self)
{
	AS3_SELF(self);
	AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->boughtItem = true;
	self->supply += 1;
	FlxObject_flicker((FlxObject *)self, 0.3);
	Shop_updateAppearance((Shop *)self);
}

bool Shop_inited;
void Shop_static_init(void)
{
	if (Shop_inited)
		return;
	Shop_inited = true;
	FlxSprite_static_init();
}
