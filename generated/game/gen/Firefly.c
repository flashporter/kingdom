/* Firefly.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Firefly_LightSmallImg[] = "/assets/gfx/light_small.png";
const char Firefly_LightReflectSmallImg[] = "/assets/gfx/light_reflect_small.png";
uint32_t Firefly_COLOR = 0xFF7affa0u;
Number Firefly_MAX_DIST = 100;

static const GameVT Firefly_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Firefly_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)Light_draw,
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
static const As3GcRef Firefly_gcRefs[] = {
	{(uint16_t)offsetof(Firefly, cameras), 0},
	{(uint16_t)offsetof(Firefly, velocity), 0},
	{(uint16_t)offsetof(Firefly, acceleration), 0},
	{(uint16_t)offsetof(Firefly, drag), 0},
	{(uint16_t)offsetof(Firefly, maxVelocity), 0},
	{(uint16_t)offsetof(Firefly, scrollFactor), 0},
	{(uint16_t)offsetof(Firefly, _point), 0},
	{(uint16_t)offsetof(Firefly, _rect), 0},
	{(uint16_t)offsetof(Firefly, last), 0},
	{(uint16_t)offsetof(Firefly, path), 0},
	{(uint16_t)offsetof(Firefly, origin), 0},
	{(uint16_t)offsetof(Firefly, offset), 0},
	{(uint16_t)offsetof(Firefly, scale), 0},
	{(uint16_t)offsetof(Firefly, blend), 0},
	{(uint16_t)offsetof(Firefly, framePixels), 0},
	{(uint16_t)offsetof(Firefly, _animations), 0},
	{(uint16_t)offsetof(Firefly, _curAnim), 0},
	{(uint16_t)offsetof(Firefly, _callback), 1},
	{(uint16_t)offsetof(Firefly, _pixels), 0},
	{(uint16_t)offsetof(Firefly, _flashPoint), 0},
	{(uint16_t)offsetof(Firefly, _flashRect), 0},
	{(uint16_t)offsetof(Firefly, _flashRect2), 0},
	{(uint16_t)offsetof(Firefly, _flashPointZero), 0},
	{(uint16_t)offsetof(Firefly, _colorTransform), 0},
	{(uint16_t)offsetof(Firefly, _matrix), 0},
	{(uint16_t)offsetof(Firefly, beam), 0},
	{(uint16_t)offsetof(Firefly, reflected), 0},
	{(uint16_t)offsetof(Firefly, darkness), 0},
	{(uint16_t)offsetof(Firefly, playstate), 0},
	{(uint16_t)offsetof(Firefly, weather), 0},
	{(uint16_t)offsetof(Firefly, startPos), 0},
};
const As3Class Firefly_class = {
	"Firefly", &Light_class, NULL,
	.gvt = &Firefly_gvt,
	.gcRefs = Firefly_gcRefs,
	.gcRefCount = 31,
};

Firefly *Firefly_new(Number X, Number Y)
{
	if (!Firefly_inited)
		Firefly_static_init();
	Firefly *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Firefly_class;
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
	self->weatherChanged = 0;
	Firefly_ctor(self, X, Y);
	return self;
}

void Firefly_ctor(Firefly *self, Number X, Number Y)
{
	AS3_STORE_FIELD(FlxPoint *, self, self->startPos, FlxPoint_new(0, 0));
	SUPER(Light_ctor((Light *)self, X, Y));
	AS3_NN(FlxPoint *, self->startPos)->x = X;
	AS3_NN(FlxPoint *, self->startPos)->y = Y;
	AS3_NN(FlxPoint *, self->offset)->x = 0;
	AS3_NN(FlxPoint *, self->offset)->y = 0;
	FlxSprite_makeGraphic((FlxSprite *)self, 1, 1, Firefly_COLOR, false, NULL);
	FlxSprite_loadGraphic((FlxSprite *)self->beam, Firefly_LightSmallImg, false, false, 0, 0, false);
	FlxSprite_loadGraphic((FlxSprite *)self->reflected, Firefly_LightReflectSmallImg, false, false, 0, 0, false);
	V_FlxSprite_set_color(self->reflected, Firefly_COLOR);
	FlxSprite_addAnimation((FlxSprite *)self, "on", LIST(any_num(0)), 6, true);
	FlxSprite_addAnimationCallback((FlxSprite *)self, any_fn(self, (void *)Light_dim));
	FlxSprite_play((FlxSprite *)self, "on", false);
	Light_setLight((Light *)self);
}

void Firefly_update(Firefly *self)
{
	AS3_SELF(self);
	/* Move around a bit */
	AS3_NN(FlxPoint *, self->velocity)->x += (((FlxG_random() - 0.5)) * 0.5);
	AS3_NN(FlxPoint *, self->velocity)->y += (((FlxG_random() - 0.5)) * 0.2);
	if ((Math_abs((AS3_NN(FlxPoint *, self->startPos)->x - self->x)) > Firefly_MAX_DIST) || (Math_abs((AS3_NN(FlxPoint *, self->startPos)->y - self->y)) > Firefly_MAX_DIST)) {
		self->x = AS3_NN(FlxPoint *, self->startPos)->x;
		self->y = AS3_NN(FlxPoint *, self->startPos)->y;
		AS3_NN(FlxPoint *, self->velocity)->x = 0;
		AS3_NN(FlxPoint *, self->velocity)->y = 0;
	}
	if (AS3_NN(Weather *, self->weather)->changed > self->weatherChanged) {
		FlxSprite_set_alpha(self->beam, ((1.5 * (AS3_NN(Weather *, self->weather)->darkness)) * ((1 - AS3_NN(Weather *, self->weather)->wind))));
		FlxSprite_drawFrame((FlxSprite *)self->beam, true);
		FlxSprite_set_alpha((FlxSprite *)self, FlxSprite_get_alpha(self->beam));
		if ((FlxSprite_get_alpha((FlxSprite *)self) < 0.1) && self->visible) {
			if (FlxG_random() < 0.05) {
				self->visible = false;
			}
		}
		if ((FlxSprite_get_alpha((FlxSprite *)self) >= 0.1) && !self->visible) {
			if (FlxG_random() < 0.05) {
				self->visible = true;
			}
		}
		self->weatherChanged = AS3_NN(Weather *, self->weather)->t;
	}
	SUPER(Light_update((Light *)self));
}

bool Firefly_inited;
void Firefly_static_init(void)
{
	if (Firefly_inited)
		return;
	Firefly_inited = true;
	Light_static_init();
}
