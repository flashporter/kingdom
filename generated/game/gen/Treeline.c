/* Treeline.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Treeline_TreelineImg[] = "/assets/gfx/treeline.png";
static const GameVT Treeline_gvt = {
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
static const As3GcRef Treeline_gcRefs[] = {
	{(uint16_t)offsetof(Treeline, cameras), 0},
	{(uint16_t)offsetof(Treeline, velocity), 0},
	{(uint16_t)offsetof(Treeline, acceleration), 0},
	{(uint16_t)offsetof(Treeline, drag), 0},
	{(uint16_t)offsetof(Treeline, maxVelocity), 0},
	{(uint16_t)offsetof(Treeline, scrollFactor), 0},
	{(uint16_t)offsetof(Treeline, _point), 0},
	{(uint16_t)offsetof(Treeline, _rect), 0},
	{(uint16_t)offsetof(Treeline, last), 0},
	{(uint16_t)offsetof(Treeline, path), 0},
	{(uint16_t)offsetof(Treeline, origin), 0},
	{(uint16_t)offsetof(Treeline, offset), 0},
	{(uint16_t)offsetof(Treeline, scale), 0},
	{(uint16_t)offsetof(Treeline, blend), 0},
	{(uint16_t)offsetof(Treeline, framePixels), 0},
	{(uint16_t)offsetof(Treeline, _animations), 0},
	{(uint16_t)offsetof(Treeline, _curAnim), 0},
	{(uint16_t)offsetof(Treeline, _callback), 1},
	{(uint16_t)offsetof(Treeline, _pixels), 0},
	{(uint16_t)offsetof(Treeline, _flashPoint), 0},
	{(uint16_t)offsetof(Treeline, _flashRect), 0},
	{(uint16_t)offsetof(Treeline, _flashRect2), 0},
	{(uint16_t)offsetof(Treeline, _flashPointZero), 0},
	{(uint16_t)offsetof(Treeline, _colorTransform), 0},
	{(uint16_t)offsetof(Treeline, _matrix), 0},
};
const As3Class Treeline_class = {
	"Treeline", &FlxSprite_class, NULL,
	.gvt = &Treeline_gvt,
	.gcRefs = Treeline_gcRefs,
	.gcRefCount = 25,
};

Treeline *Treeline_new(int32_t X, int32_t Y)
{
	if (!Treeline_inited)
		Treeline_static_init();
	Treeline *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Treeline_class;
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
	Treeline_ctor(self, X, Y);
	return self;
}

void Treeline_ctor(Treeline *self, int32_t X, int32_t Y)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Treeline_TreelineImg, false, true, 96, 160, false);
	if (X == 0) {
		FlxSprite_set_facing((FlxSprite *)self, (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)));
	}
}

bool Treeline_inited;
void Treeline_static_init(void)
{
	if (Treeline_inited)
		return;
	Treeline_inited = true;
	FlxSprite_static_init();
}
