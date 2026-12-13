/* CoinFloat.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char CoinFloat_Img[] = "/assets/gfx/coin_drop.png";
static const GameVT CoinFloat_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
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
static const As3GcRef CoinFloat_gcRefs[] = {
	{(uint16_t)offsetof(CoinFloat, cameras), 0},
	{(uint16_t)offsetof(CoinFloat, velocity), 0},
	{(uint16_t)offsetof(CoinFloat, acceleration), 0},
	{(uint16_t)offsetof(CoinFloat, drag), 0},
	{(uint16_t)offsetof(CoinFloat, maxVelocity), 0},
	{(uint16_t)offsetof(CoinFloat, scrollFactor), 0},
	{(uint16_t)offsetof(CoinFloat, _point), 0},
	{(uint16_t)offsetof(CoinFloat, _rect), 0},
	{(uint16_t)offsetof(CoinFloat, last), 0},
	{(uint16_t)offsetof(CoinFloat, path), 0},
	{(uint16_t)offsetof(CoinFloat, origin), 0},
	{(uint16_t)offsetof(CoinFloat, offset), 0},
	{(uint16_t)offsetof(CoinFloat, scale), 0},
	{(uint16_t)offsetof(CoinFloat, blend), 0},
	{(uint16_t)offsetof(CoinFloat, framePixels), 0},
	{(uint16_t)offsetof(CoinFloat, _animations), 0},
	{(uint16_t)offsetof(CoinFloat, _curAnim), 0},
	{(uint16_t)offsetof(CoinFloat, _callback), 1},
	{(uint16_t)offsetof(CoinFloat, _pixels), 0},
	{(uint16_t)offsetof(CoinFloat, _flashPoint), 0},
	{(uint16_t)offsetof(CoinFloat, _flashRect), 0},
	{(uint16_t)offsetof(CoinFloat, _flashRect2), 0},
	{(uint16_t)offsetof(CoinFloat, _flashPointZero), 0},
	{(uint16_t)offsetof(CoinFloat, _colorTransform), 0},
	{(uint16_t)offsetof(CoinFloat, _matrix), 0},
};
const As3Class CoinFloat_class = {
	"CoinFloat", &FlxSprite_class, (void *(*)(void))CoinFloat_new,
	.gvt = &CoinFloat_gvt,
	.gcRefs = CoinFloat_gcRefs,
	.gcRefCount = 25,
};

CoinFloat *CoinFloat_new(void)
{
	if (!CoinFloat_inited)
		CoinFloat_static_init();
	CoinFloat *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &CoinFloat_class;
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
	CoinFloat_ctor(self);
	return self;
}

void CoinFloat_ctor(CoinFloat *self)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, CoinFloat_Img, true, false, 10, 24, false);
	FlxSprite_addAnimation((FlxSprite *)self, "spin", LIST(any_num(0), any_num(1), any_num(2), any_num(3), any_num(4), any_num(5), any_num(6), any_num(7)), 10, true);
	FlxSprite_play((FlxSprite *)self, "spin", false);
}

void CoinFloat_float(CoinFloat *self, FlxSprite *above)
{
	AS3_SELF(self);
	AS3_NN(FlxPoint *, self->acceleration)->y = 0;
	self->x = ((AS3_NN(FlxSprite *, above)->x + ((Number)(AS3_NN(FlxSprite *, above)->width) / 2)) - ((Number)self->width / 2));
	self->y = Math_max(((AS3_NN(FlxSprite *, above)->y - self->height) - 4), 40);
	V_FlxSprite_set_color(above, AS3_UINT(0xCCCC00));
	/* above.flicker(); */
}

bool CoinFloat_inited;
void CoinFloat_static_init(void)
{
	if (CoinFloat_inited)
		return;
	CoinFloat_inited = true;
	FlxSprite_static_init();
}
