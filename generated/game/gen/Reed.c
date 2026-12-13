/* Reed.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Reed_ReedImg[] = "/assets/gfx/reed.png";
static const GameVT Reed_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Reed_update,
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
static const As3GcRef Reed_gcRefs[] = {
	{(uint16_t)offsetof(Reed, cameras), 0},
	{(uint16_t)offsetof(Reed, velocity), 0},
	{(uint16_t)offsetof(Reed, acceleration), 0},
	{(uint16_t)offsetof(Reed, drag), 0},
	{(uint16_t)offsetof(Reed, maxVelocity), 0},
	{(uint16_t)offsetof(Reed, scrollFactor), 0},
	{(uint16_t)offsetof(Reed, _point), 0},
	{(uint16_t)offsetof(Reed, _rect), 0},
	{(uint16_t)offsetof(Reed, last), 0},
	{(uint16_t)offsetof(Reed, path), 0},
	{(uint16_t)offsetof(Reed, origin), 0},
	{(uint16_t)offsetof(Reed, offset), 0},
	{(uint16_t)offsetof(Reed, scale), 0},
	{(uint16_t)offsetof(Reed, blend), 0},
	{(uint16_t)offsetof(Reed, framePixels), 0},
	{(uint16_t)offsetof(Reed, _animations), 0},
	{(uint16_t)offsetof(Reed, _curAnim), 0},
	{(uint16_t)offsetof(Reed, _callback), 1},
	{(uint16_t)offsetof(Reed, _pixels), 0},
	{(uint16_t)offsetof(Reed, _flashPoint), 0},
	{(uint16_t)offsetof(Reed, _flashRect), 0},
	{(uint16_t)offsetof(Reed, _flashRect2), 0},
	{(uint16_t)offsetof(Reed, _flashPointZero), 0},
	{(uint16_t)offsetof(Reed, _colorTransform), 0},
	{(uint16_t)offsetof(Reed, _matrix), 0},
	{(uint16_t)offsetof(Reed, weather), 0},
};
const As3Class Reed_class = {
	"Reed", &FlxSprite_class, NULL,
	.gvt = &Reed_gvt,
	.gcRefs = Reed_gcRefs,
	.gcRefCount = 26,
};

Reed *Reed_new(int32_t X, int32_t Y)
{
	if (!Reed_inited)
		Reed_static_init();
	Reed *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Reed_class;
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
	self->t = 0;
	Reed_ctor(self, X, Y);
	return self;
}

void Reed_ctor(Reed *self, int32_t X, int32_t Y)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Reed_ReedImg, true, false, 32, 32, false);
	AS3_STORE_FIELD(Weather *, self, self->weather, AS3_NN(PlayState *, (AS3_AS((void *)FlxG_get_state(), PlayState)))->weather);
}

void Reed_update(Reed *self)
{
	Number _t1;
	AS3_SELF(self);
	self->t += AS3_NN(Weather *, self->weather)->wind;
	FlxSprite_set_frame((FlxSprite *)self, AS3_UINT(AS3_INT((_t1 = (3 * ((0.5 + (0.5 * sin(((0.05 * self->t) + self->x)))))), (_t1 + (0.3 * sin((0.2 * self->t))))))));
	/*if (weather.changed > weatherChanged) {
	 weatherChanged = weather.t;
	 var wind:Number = weather.wind;
	 wind = wind * (0.5 + 0.5*Math.sin(x + weather.t*wind*3) + 0.3*Math.sin(x + weather.t*wind*5));
	 frame = int(3*(1-wind))
	 }*/
}

bool Reed_inited;
void Reed_static_init(void)
{
	if (Reed_inited)
		return;
	Reed_inited = true;
	FlxSprite_static_init();
}
