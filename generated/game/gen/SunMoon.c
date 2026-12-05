/* SunMoon.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char SunMoon_Img[] = "/assets/gfx/sunmoon.png";
const char SunMoon_LightMidImg[] = "/assets/gfx/light_mid.png";
const char SunMoon_LightReflectWideImg[] = "/assets/gfx/light_reflect_wide.png";
Number SunMoon_ZENITH = 20;
Number SunMoon_HORIZON = 100;

static const GameVT SunMoon_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)SunMoon_update,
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
const As3Class SunMoon_class = {
	"SunMoon", &Light_class, NULL,
	.gvt = &SunMoon_gvt,
};

SunMoon *SunMoon_new(Weather *weather)
{
	if (!SunMoon_inited)
		SunMoon_static_init();
	SunMoon *self = as3_alloc_obj(sizeof *self);
	self->klass = &SunMoon_class;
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
	SunMoon_ctor(self, weather);
	return self;
}

void SunMoon_ctor(SunMoon *self, Weather *weather)
{
	SUPER(Light_ctor((Light *)self, 0, 0));
	AS3_NN(FlxPoint *, self->offset)->x = (AS3_NN(FlxPoint *, self->offset)->y = 16);
	AS3_NN(FlxPoint *, self->scrollFactor)->x = (AS3_NN(FlxPoint *, self->scrollFactor)->y = 0.0);
	FlxSprite_loadGraphic((FlxSprite *)self, SunMoon_Img, true, false, 0, 0, false);
	FlxSprite_loadGraphic((FlxSprite *)self->beam, SunMoon_LightMidImg, false, false, 0, 0, false);
	FlxSprite_loadGraphic((FlxSprite *)self->reflected, SunMoon_LightReflectWideImg, false, false, 0, 0, false);
	V_FlxSprite_set_color(self->reflected, 0xFFfc8f53u);
	AS3_STORE_WB(const char *, AS3_NN(FlxSprite *, self->beam)->blend, "screen");
}

void SunMoon_update(SunMoon *self)
{
	Number progressX = NAN;
	Number progressY = NAN;
	AS3_SELF(self);
	/**
	 * the timeOfDay works as follows:
	 * 0 and 1 are night. 0.5 is mid-day.
	 */
	if (AS3_NN(Weather *, self->weather)->changed > self->weatherChanged) {
		progressX = as3_mod((((AS3_NN(Weather *, self->weather)->timeOfDay * 2) + 0.5)), 1);
		progressY = sin((Math_PI * progressX));
		self->x = (self->width + (((FlxG_width - (2 * self->width))) * progressX));
		self->y = (SunMoon_HORIZON - (progressY * ((SunMoon_HORIZON - SunMoon_ZENITH))));
		V_FlxSprite_set_color((FlxSprite *)self, AS3_NN(Weather *, self->weather)->sunTint);
		FlxSprite_set_alpha(self->beam, (progressY * 2));
		FlxSprite_set_frame((FlxSprite *)self, AS3_UINT(((((AS3_NN(Weather *, self->weather)->timeOfDay > 0.25) && (AS3_NN(Weather *, self->weather)->timeOfDay < 0.75))) ? 0 : 1)));
		self->dirty = true;
		FlxSprite_drawFrame((FlxSprite *)self->beam, true);
		self->weatherChanged = AS3_NN(Weather *, self->weather)->t;
	}
	SUPER(Light_update((Light *)self));
}

bool SunMoon_inited;
void SunMoon_static_init(void)
{
	if (SunMoon_inited)
		return;
	SunMoon_inited = true;
	Light_static_init();
}
