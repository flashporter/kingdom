/* Light.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Light_CampfireImg[] = "/assets/gfx/campfire.png";
const char Light_TorchImg[] = "/assets/gfx/torch.png";
const char Light_LightMidImg[] = "/assets/gfx/light_mid.png";
const char Light_LightLargeImg[] = "/assets/gfx/light_large.png";
const char Light_LightReflectSmallImg[] = "/assets/gfx/light_reflect_small.png";
const char Light_LightReflectWideImg[] = "/assets/gfx/light_reflect_wide.png";
static const GameVT Light_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Light_update,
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
static const As3GcRef Light_gcRefs[] = {
	{(uint16_t)offsetof(Light, cameras), 0},
	{(uint16_t)offsetof(Light, velocity), 0},
	{(uint16_t)offsetof(Light, acceleration), 0},
	{(uint16_t)offsetof(Light, drag), 0},
	{(uint16_t)offsetof(Light, maxVelocity), 0},
	{(uint16_t)offsetof(Light, scrollFactor), 0},
	{(uint16_t)offsetof(Light, _point), 0},
	{(uint16_t)offsetof(Light, _rect), 0},
	{(uint16_t)offsetof(Light, last), 0},
	{(uint16_t)offsetof(Light, path), 0},
	{(uint16_t)offsetof(Light, origin), 0},
	{(uint16_t)offsetof(Light, offset), 0},
	{(uint16_t)offsetof(Light, scale), 0},
	{(uint16_t)offsetof(Light, blend), 0},
	{(uint16_t)offsetof(Light, framePixels), 0},
	{(uint16_t)offsetof(Light, _animations), 0},
	{(uint16_t)offsetof(Light, _curAnim), 0},
	{(uint16_t)offsetof(Light, _callback), 1},
	{(uint16_t)offsetof(Light, _pixels), 0},
	{(uint16_t)offsetof(Light, _flashPoint), 0},
	{(uint16_t)offsetof(Light, _flashRect), 0},
	{(uint16_t)offsetof(Light, _flashRect2), 0},
	{(uint16_t)offsetof(Light, _flashPointZero), 0},
	{(uint16_t)offsetof(Light, _colorTransform), 0},
	{(uint16_t)offsetof(Light, _matrix), 0},
	{(uint16_t)offsetof(Light, beam), 0},
	{(uint16_t)offsetof(Light, reflected), 0},
	{(uint16_t)offsetof(Light, darkness), 0},
	{(uint16_t)offsetof(Light, playstate), 0},
	{(uint16_t)offsetof(Light, weather), 0},
};
const As3Class Light_class = {
	"Light", &FlxSprite_class, NULL,
	.gvt = &Light_gvt,
	.gcRefs = Light_gcRefs,
	.gcRefCount = 30,
};

Light *Light_new(Number X, Number Y)
{
	if (!Light_inited)
		Light_static_init();
	Light *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Light_class;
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
	Light_ctor(self, X, Y);
	return self;
}

void Light_ctor(Light *self, Number X, Number Y)
{
	AS3_STORE_FIELD(FlxSprite *, self, self->beam, FlxSprite_new(0, 0, NULL));
	AS3_STORE_FIELD(FlxSprite *, self, self->reflected, FlxSprite_new(0, 0, NULL));
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	AS3_STORE_FIELD(PlayState *, self, self->playstate, AS3_AS((void *)FlxG_get_state(), PlayState));
	AS3_STORE_FIELD(FlxSprite *, self, self->darkness, AS3_NN(PlayState *, self->playstate)->darkness);
	AS3_STORE_FIELD(Weather *, self, self->weather, AS3_NN(PlayState *, self->playstate)->weather);
}

/* Performs some additional settings that can only be done
 * after the extending class' constructor is done.
 */
void Light_setLight(Light *self)
{
	AS3_SELF(self);
	AS3_STORE_WB(const char *, AS3_NN(FlxSprite *, self->beam)->blend, "screen");
}

void Light_update(Light *self)
{
	AS3_SELF(self);
	FlxObject_getScreenXY((FlxObject *)self, self->_point, NULL);
	self->burning = ((((-128) < AS3_NN(FlxPoint *, self->_point)->x) && (AS3_NN(FlxPoint *, self->_point)->x < ((int64_t)FlxG_width + 128))));
}

void Light_draw(Light *self)
{
	FlxSprite *_t1;
	int32_t _t2;
	AS3_SELF(self);
	if (self->burning) {
		FlxObject_getScreenXY((FlxObject *)self, self->_point, NULL);
		_t1 = self->beam, _t2 = AS3_INT(as3_floor((AS3_NN(FlxPoint *, self->_point)->x - ((Number)(AS3_NN(FlxSprite *, self->beam)->width) / 2)))), FlxSprite_stamp((FlxSprite *)self->darkness, _t1, _t2, AS3_INT(as3_floor((AS3_NN(FlxPoint *, self->_point)->y - ((Number)(AS3_NN(FlxSprite *, self->beam)->height) / 2)))));
	}
	SUPER(FlxSprite_draw((FlxSprite *)self));
}

void Light_dim(Light *self, const char *animName, uint32_t frameNumber, uint32_t frameIndex)
{
	FlxSprite *_t1;
	Number _t2;
	AS3_SELF(self);
	if (self->burning) {
		_t1 = self->beam, FlxSprite_set_alpha(_t1, (_t2 = FlxSprite_get_alpha(self->beam), (_t2 + ((FlxG_random() * 0.15) - 0.075))));
		if (FlxSprite_get_alpha(self->beam) < 0.3) {
			FlxSprite_set_alpha(self->beam, (FlxSprite_get_alpha(self->beam) + 0.01));
		}
		FlxSprite_drawFrame((FlxSprite *)self->beam, true);
	}
}

bool Light_inited;
void Light_static_init(void)
{
	if (Light_inited)
		return;
	Light_inited = true;
	FlxSprite_static_init();
}
