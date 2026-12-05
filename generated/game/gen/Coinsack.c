/* Coinsack.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Coinsack_Img[] = "/assets/gfx/sack.png";
Number Coinsack_FADE_TIME = 20;
Number Coinsack_t = 0;

static const GameVT Coinsack_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)Coinsack_update,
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
const As3Class Coinsack_class = {
	"Coinsack", &FlxSprite_class, NULL,
	.gvt = &Coinsack_gvt,
};

Coinsack *Coinsack_new(Number X, Number Y)
{
	if (!Coinsack_inited)
		Coinsack_static_init();
	Coinsack *self = as3_alloc_obj(sizeof *self);
	self->klass = &Coinsack_class;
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
	Coinsack_ctor(self, X, Y);
	return self;
}

void Coinsack_ctor(Coinsack *self, Number X, Number Y)
{
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	FlxSprite_loadGraphic((FlxSprite *)self, Coinsack_Img, true, false, 16, 16, false);
	AS3_NN(FlxPoint *, self->scrollFactor)->x = (AS3_NN(FlxPoint *, self->scrollFactor)->y = 0);
	FlxSprite_addAnimation((FlxSprite *)self, "blink", LIST(any_num(8), any_num(0), any_num(8), any_num(0), any_num(8), any_num(0), any_num(8), any_num(0), any_num(8), any_num(0)), 5, false);
}

void Coinsack_show(Coinsack *self, int32_t c)
{
	AS3_SELF(self);
	if (c == 0) {
		FlxSprite_play((FlxSprite *)self, "blink", true);
	} else if (c == 1) {
		FlxSprite_set_frame((FlxSprite *)self, 1);
	} else if ((c >= 2) && (c <= 3)) {
		FlxSprite_set_frame((FlxSprite *)self, 2);
	} else if ((c >= 4) && (c <= 5)) {
		FlxSprite_set_frame((FlxSprite *)self, 3);
	} else if ((c >= 6) && (c <= 8)) {
		FlxSprite_set_frame((FlxSprite *)self, 4);
	} else if ((c >= 9) && (c <= 11)) {
		FlxSprite_set_frame((FlxSprite *)self, 5);
	} else if ((c >= 12) && (c <= 15)) {
		FlxSprite_set_frame((FlxSprite *)self, 6);
	} else if (c >= 15) {
		FlxSprite_set_frame((FlxSprite *)self, 7);
	}
	Coinsack_t = 0;
}

void Coinsack_update(Coinsack *self)
{
	AS3_SELF(self);
	Coinsack_t += FlxG_elapsed;
	FlxSprite_set_alpha((FlxSprite *)self, (Coinsack_FADE_TIME - Coinsack_t));
}

bool Coinsack_inited;
void Coinsack_static_init(void)
{
	if (Coinsack_inited)
		return;
	Coinsack_inited = true;
	FlxSprite_static_init();
}
