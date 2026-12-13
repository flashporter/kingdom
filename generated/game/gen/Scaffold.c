/* Scaffold.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Scaffold_Img[] = "/assets/gfx/scaffold.png";
static const GameVT Scaffold_gvt = {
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
static const As3GcRef Scaffold_gcRefs[] = {
	{(uint16_t)offsetof(Scaffold, cameras), 0},
	{(uint16_t)offsetof(Scaffold, velocity), 0},
	{(uint16_t)offsetof(Scaffold, acceleration), 0},
	{(uint16_t)offsetof(Scaffold, drag), 0},
	{(uint16_t)offsetof(Scaffold, maxVelocity), 0},
	{(uint16_t)offsetof(Scaffold, scrollFactor), 0},
	{(uint16_t)offsetof(Scaffold, _point), 0},
	{(uint16_t)offsetof(Scaffold, _rect), 0},
	{(uint16_t)offsetof(Scaffold, last), 0},
	{(uint16_t)offsetof(Scaffold, path), 0},
	{(uint16_t)offsetof(Scaffold, origin), 0},
	{(uint16_t)offsetof(Scaffold, offset), 0},
	{(uint16_t)offsetof(Scaffold, scale), 0},
	{(uint16_t)offsetof(Scaffold, blend), 0},
	{(uint16_t)offsetof(Scaffold, framePixels), 0},
	{(uint16_t)offsetof(Scaffold, _animations), 0},
	{(uint16_t)offsetof(Scaffold, _curAnim), 0},
	{(uint16_t)offsetof(Scaffold, _callback), 1},
	{(uint16_t)offsetof(Scaffold, _pixels), 0},
	{(uint16_t)offsetof(Scaffold, _flashPoint), 0},
	{(uint16_t)offsetof(Scaffold, _flashRect), 0},
	{(uint16_t)offsetof(Scaffold, _flashRect2), 0},
	{(uint16_t)offsetof(Scaffold, _flashPointZero), 0},
	{(uint16_t)offsetof(Scaffold, _colorTransform), 0},
	{(uint16_t)offsetof(Scaffold, _matrix), 0},
};
const As3Class Scaffold_class = {
	"Scaffold", &FlxSprite_class, (void *(*)(void))Scaffold_new,
	.gvt = &Scaffold_gvt,
	.gcRefs = Scaffold_gcRefs,
	.gcRefCount = 25,
};

Scaffold *Scaffold_new(void)
{
	if (!Scaffold_inited)
		Scaffold_static_init();
	Scaffold *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Scaffold_class;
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
	Scaffold_ctor(self);
	return self;
}

void Scaffold_ctor(Scaffold *self)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Scaffold_Img, false, false, 0, 0, false);
	AS3_NN(FlxPoint *, self->offset)->x = 4;
	self->width = 24;
}

Scaffold *Scaffold_build(Scaffold *self, FlxSprite *over)
{
	AS3_SELF(self);
	FlxBasic_revive((FlxBasic *)self);
	self->x = AS3_NN(FlxSprite *, over)->x;
	self->y = AS3_NN(FlxSprite *, over)->y;
	return self;
	return NULL;
}

bool Scaffold_inited;
void Scaffold_static_init(void)
{
	if (Scaffold_inited)
		return;
	Scaffold_inited = true;
	FlxSprite_static_init();
}
