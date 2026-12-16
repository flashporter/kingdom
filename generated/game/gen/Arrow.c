/* Arrow.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Arrow_Img[] = "/assets/gfx/arrow.png";
static const GameVT Arrow_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Arrow_update,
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
static const As3GcRef Arrow_gcRefs[] = {
	{(uint16_t)offsetof(Arrow, cameras), 0},
	{(uint16_t)offsetof(Arrow, velocity), 0},
	{(uint16_t)offsetof(Arrow, acceleration), 0},
	{(uint16_t)offsetof(Arrow, drag), 0},
	{(uint16_t)offsetof(Arrow, maxVelocity), 0},
	{(uint16_t)offsetof(Arrow, scrollFactor), 0},
	{(uint16_t)offsetof(Arrow, _point), 0},
	{(uint16_t)offsetof(Arrow, _rect), 0},
	{(uint16_t)offsetof(Arrow, last), 0},
	{(uint16_t)offsetof(Arrow, path), 0},
	{(uint16_t)offsetof(Arrow, origin), 0},
	{(uint16_t)offsetof(Arrow, offset), 0},
	{(uint16_t)offsetof(Arrow, scale), 0},
	{(uint16_t)offsetof(Arrow, blend), 0},
	{(uint16_t)offsetof(Arrow, framePixels), 0},
	{(uint16_t)offsetof(Arrow, _animations), 0},
	{(uint16_t)offsetof(Arrow, _curAnim), 0},
	{(uint16_t)offsetof(Arrow, _callback), 1},
	{(uint16_t)offsetof(Arrow, _pixels), 0},
	{(uint16_t)offsetof(Arrow, _flashPoint), 0},
	{(uint16_t)offsetof(Arrow, _flashRect), 0},
	{(uint16_t)offsetof(Arrow, _flashRect2), 0},
	{(uint16_t)offsetof(Arrow, _flashPointZero), 0},
	{(uint16_t)offsetof(Arrow, _colorTransform), 0},
	{(uint16_t)offsetof(Arrow, _matrix), 0},
	{(uint16_t)offsetof(Arrow, shooter), 0},
};
const As3Class Arrow_class = {
	"Arrow", &FlxParticle_class, (void *(*)(void))Arrow_new,
	.gvt = &Arrow_gvt,
	.gcRefs = Arrow_gcRefs,
	.gcRefCount = 26,
};

Arrow *Arrow_new(void)
{
	if (!Arrow_inited)
		Arrow_static_init();
	Arrow *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Arrow_class;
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
	self->lifespan = NAN;
	self->friction = NAN;
	AS3_STORE_FIELD(Citizen *, self, self->shooter, NULL);
	Arrow_ctor(self);
	return self;
}

void Arrow_ctor(Arrow *self)
{
	SUPER(FlxParticle_ctor((FlxParticle *)self));
	FlxSprite_loadRotatedGraphic((FlxSprite *)self, Arrow_Img, 16, (-1), false, false);
	AS3_NN(FlxPoint *, self->maxVelocity)->x = 200;
	AS3_NN(FlxPoint *, self->maxVelocity)->y = 275;
	AS3_NN(FlxPoint *, self->acceleration)->y = 500;
	AS3_NN(FlxPoint *, self->offset)->x = 3;
	AS3_NN(FlxPoint *, self->offset)->y = 3;
	self->height = 2;
	self->width = 2;
	self->elasticity = 0.5;
}

void Arrow_shotFrom(Arrow *self, Citizen *from, FlxObject *at)
{
	FlxPoint *_t1;
	Number _t2;
	AS3_SELF(self);
	self->x = ((AS3_NN(Citizen *, from)->x + ((Number)(AS3_NN(Citizen *, from)->width) / 2)) + (((FlxSprite_get_facing((FlxSprite *)from) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT))) ? 6 : (-6))));
	self->y = (AS3_NN(Citizen *, from)->y + 10);
	FlxBasic_revive((FlxBasic *)self);
	AS3_NN(FlxPoint *, self->velocity)->x = (((FlxSprite_get_facing((FlxSprite *)from) == (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT))) ? AS3_NN(FlxPoint *, self->maxVelocity)->x : (-(AS3_NN(FlxPoint *, self->maxVelocity)->x))));
	_t1 = self->velocity, AS3_NN(FlxPoint *, _t1)->y = (_t2 = (-(Math_abs((AS3_NN(FlxObject *, at)->x - AS3_NN(Citizen *, from)->x)))), (_t2 + (FlxG_random() * 40)));
	self->lifespan = 10;
	AS3_STORE_FIELD(Citizen *, self, self->shooter, from);
}

void Arrow_update(Arrow *self)
{
	Splash *s = NULL;
	Number _t1;
	AS3_SELF(self);
	if (self->y > AS3_NN(Water *, AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->water)->y) {
		V_FlxBasic_kill(self);
		s = AS3_AS((void *)FlxGroup_recycle((FlxGroup *)(AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->fx), &Splash_class), Splash);
		V_FlxObject_reset(s, self->x, self->y);
	}
	self->angle = (_t1 = (((Number)180 / Math_PI)), (_t1 * Math_atan2(AS3_NN(FlxPoint *, self->velocity)->y, AS3_NN(FlxPoint *, self->velocity)->x)));
}

bool Arrow_inited;
void Arrow_static_init(void)
{
	if (Arrow_inited)
		return;
	Arrow_inited = true;
	FlxParticle_static_init();
}
