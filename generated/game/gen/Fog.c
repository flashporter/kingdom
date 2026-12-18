/* Fog.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char Fog_FogImg[] = "/assets/gfx/fog.png";
int32_t Fog_MAXFOG = 5;

static const GameVT Fog_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)Fog_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
};
static const As3GcRef Fog_gcRefs[] = {
	{(uint16_t)offsetof(Fog, cameras), 0},
	{(uint16_t)offsetof(Fog, members), 0},
	{(uint16_t)offsetof(Fog, _sortIndex), 0},
	{(uint16_t)offsetof(Fog, weather), 0},
	{(uint16_t)offsetof(Fog, _fg), 0},
	{(uint16_t)offsetof(Fog, _point), 0},
};
const As3Class Fog_class = {
	"Fog", &FlxGroup_class, NULL,
	.gvt = &Fog_gvt,
	.gcRefs = Fog_gcRefs,
	.gcRefCount = 6,
};

Fog *Fog_new(Weather *weather)
{
	Fog *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Fog_class;
	self->length = NAN;
	self->weatherChanged = (-1);
	Fog_ctor(self, weather);
	return self;
}

void Fog_ctor(Fog *self, Weather *weather)
{
	int32_t i = 0;
	FlxPoint *_t1;
	FlxSprite *_t2;
	uint32_t _t3;
	FlxSprite *_t4;
	int32_t _t5;
	AS3_STORE_FIELD(FlxPoint *, self, self->_point, FlxPoint_new(0, 0));
	SUPER(FlxGroup_ctor((FlxGroup *)self, AS3_UINT(Fog_MAXFOG)));
	AS3_STORE_FIELD(Weather *, self, self->weather, weather);
	for (i = 0; i < Fog_MAXFOG; i++) {
		AS3_STORE_FIELD(FlxSprite *, self, self->_fg, FlxSprite_loadGraphic((FlxSprite *)(FlxSprite_new(0, 0, NULL)), Fog_FogImg, true, true, 256, 96, false));
		AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_fg)->scrollFactor)->y = 1.2;
		_t1 = AS3_NN(FlxSprite *, self->_fg)->scrollFactor, AS3_NN(FlxPoint *, _t1)->x = (((FlxG_random() < 0.5)) ? 1.5 : 2.5);
		_t2 = self->_fg, FlxSprite_set_facing(_t2, (_t3 = (((FlxG_random() < 0.5)) ? (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_LEFT)) : (*((FlxObject_inited ? (void)0 : FlxObject_static_init()), &FlxObject_RIGHT)))));
		_t4 = self->_fg, FlxSprite_set_frame(_t4, AS3_UINT((_t5 = AS3_INT((FlxG_random() * 4)))));
		V_FlxBasic_kill(self->_fg);
		FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_fg);
	}
}

void Fog_update(Fog *self)
{
	int32_t i = 0;
	uint32_t comp = 0;
	uint32_t color = 0;
	FlxSprite *_t1;
	AS3_SELF(self);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->members))); i++) {
		AS3_STORE_FIELD(FlxSprite *, self, self->_fg, AS3_ITEM_TO(FlxSprite *, List_get(self->members, i), List_getObj(self->members, i), &FlxSprite_class));
		if (AS3_NN(FlxSprite *, self->_fg)->exists) {
			FlxObject_getScreenXY((FlxObject *)self->_fg, self->_point, NULL);
			if (((AS3_NN(FlxPoint *, self->_point)->x + AS3_NN(FlxSprite *, self->_fg)->width) < (-100)) || (AS3_NN(FlxPoint *, self->_point)->x > ((int64_t)FlxG_width + 100))) {
				V_FlxBasic_kill(self->_fg);
			} else {
				AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_fg)->velocity)->x = ((-(AS3_NN(Weather *, self->weather)->wind)) * 20);
			}
		}
	}
	if (AS3_NN(Weather *, self->weather)->changed > self->weatherChanged) {
		/* TODO: Does this run every frame? */
		if (FlxGroup_countLiving((FlxGroup *)self) < (Fog_MAXFOG * AS3_NN(Weather *, self->weather)->fog)) {
			AS3_STORE_FIELD(FlxSprite *, self, self->_fg, AS3_AS((void *)FlxGroup_getFirstAvailable((FlxGroup *)self, NULL), FlxSprite));
			V_FlxObject_reset(self->_fg, 0, 0);
			if (FlxG_random() < 0.5) {
				AS3_NN(FlxSprite *, self->_fg)->x = ((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, FlxG_camera)->scroll)->x * AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_fg)->scrollFactor)->x) - AS3_NN(FlxSprite *, self->_fg)->width);
			} else {
				AS3_NN(FlxSprite *, self->_fg)->x = (((AS3_NN(FlxPoint *, AS3_NN(FlxCamera *, FlxG_camera)->scroll)->x) * AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_fg)->scrollFactor)->x) + FlxG_width);
			}
			_t1 = self->_fg, AS3_NN(FlxSprite *, _t1)->y = (112 + (50 * FlxG_random()));
			comp = AS3_UINT((((1 - AS3_NN(Weather *, self->weather)->darkness)) * 255));
			color = AS3_UINT(((((int32_t)((uint32_t)(int32_t)(comp) << (16 & 31))) | ((int32_t)((uint32_t)(int32_t)(comp) << (8 & 31)))) | (int32_t)(comp)));
			V_FlxSprite_set_color(self->_fg, color);
			FlxSprite_set_alpha(self->_fg, (((Number)(AS3_NN(Weather *, self->weather)->fog) / 6) + 0.3));
		}
		self->weatherChanged = AS3_NN(Weather *, self->weather)->t;
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
}

void Fog_static_init(void)
{
}
