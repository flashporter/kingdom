/* Minimap.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Minimap_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)Minimap_draw,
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
static const As3GcRef Minimap_gcRefs[] = {
	{(uint16_t)offsetof(Minimap, cameras), 0},
	{(uint16_t)offsetof(Minimap, velocity), 0},
	{(uint16_t)offsetof(Minimap, acceleration), 0},
	{(uint16_t)offsetof(Minimap, drag), 0},
	{(uint16_t)offsetof(Minimap, maxVelocity), 0},
	{(uint16_t)offsetof(Minimap, scrollFactor), 0},
	{(uint16_t)offsetof(Minimap, _point), 0},
	{(uint16_t)offsetof(Minimap, _rect), 0},
	{(uint16_t)offsetof(Minimap, last), 0},
	{(uint16_t)offsetof(Minimap, path), 0},
	{(uint16_t)offsetof(Minimap, origin), 0},
	{(uint16_t)offsetof(Minimap, offset), 0},
	{(uint16_t)offsetof(Minimap, scale), 0},
	{(uint16_t)offsetof(Minimap, blend), 0},
	{(uint16_t)offsetof(Minimap, framePixels), 0},
	{(uint16_t)offsetof(Minimap, _animations), 0},
	{(uint16_t)offsetof(Minimap, _curAnim), 0},
	{(uint16_t)offsetof(Minimap, _callback), 1},
	{(uint16_t)offsetof(Minimap, _pixels), 0},
	{(uint16_t)offsetof(Minimap, _flashPoint), 0},
	{(uint16_t)offsetof(Minimap, _flashRect), 0},
	{(uint16_t)offsetof(Minimap, _flashRect2), 0},
	{(uint16_t)offsetof(Minimap, _flashPointZero), 0},
	{(uint16_t)offsetof(Minimap, _colorTransform), 0},
	{(uint16_t)offsetof(Minimap, _matrix), 0},
	{(uint16_t)offsetof(Minimap, members), 0},
	{(uint16_t)offsetof(Minimap, colors), 0},
};
const As3Class Minimap_class = {
	"Minimap", &FlxSprite_class, NULL,
	.gvt = &Minimap_gvt,
	.gcRefs = Minimap_gcRefs,
	.gcRefCount = 27,
};

Minimap *Minimap_new(Number X, Number Y, int32_t w, int32_t h)
{
	if (!Minimap_inited)
		Minimap_static_init();
	Minimap *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Minimap_class;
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
	Minimap_ctor(self, X, Y, w, h);
	return self;
}

void Minimap_ctor(Minimap *self, Number X, Number Y, int32_t w, int32_t h)
{
	FlxPoint *_t1;
	AS3_STORE_FIELD(As3List *, self, self->members, List_new());
	AS3_STORE_FIELD(As3List *, self, self->colors, List_new());
	SUPER(FlxSprite_ctor((FlxSprite *)self, X, Y, NULL));
	_t1 = self->scrollFactor, AS3_NN(FlxPoint *, _t1)->x = (AS3_NN(FlxPoint *, self->scrollFactor)->y = 0);
	FlxSprite_makeGraphic((FlxSprite *)self, AS3_UINT(w), AS3_UINT(h), 0, true, NULL);
}

void Minimap_add(Minimap *self, FlxBasic *member, uint32_t color)
{
	AS3_SELF(self);
	List_push(AS3_NN(As3List *, self->members), any_obj(member));
	List_push(AS3_NN(As3List *, self->colors), any_num(color));
}

void Minimap_draw(Minimap *self)
{
	int32_t i = 0;
	AS3_SELF(self);
	FlxSprite_fill((FlxSprite *)self, AS3_UINT(0x55000000));
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, self->members))); i++) {
		Minimap_drawDot((Minimap *)self, AS3_ITEM_TO(FlxBasic *, List_get(self->members, i), List_getObj(self->members, i), &FlxBasic_class), AS3_UINT(any_to_num(List_get(self->colors, i))));
	}
	self->dirty = true;
	SUPER(FlxSprite_draw((FlxSprite *)self));
}

void Minimap_drawDot(Minimap *self, FlxBasic *m, uint32_t color)
{
	FlxGroup *group = NULL;
	int32_t i = 0;
	FlxSprite *sprite = NULL;
	int32_t ex = 0;
	int32_t ey = 0;
	AS3_SELF(self);
	if (as3_is((void *)m, &FlxGroup_class)) {
		group = AS3_AS((void *)m, FlxGroup);
		for (i = 0; i < AS3_NN(FlxGroup *, group)->length; i++) {
			Minimap_drawDot((Minimap *)self, AS3_ITEM_TO(FlxBasic *, List_get(AS3_NN(FlxGroup *, group)->members, i), List_getObj(AS3_NN(FlxGroup *, group)->members, i), &FlxBasic_class), color);
		}
	} else if (as3_is((void *)m, &FlxSprite_class)) {
		if (!(AS3_NN(FlxBasic *, m)->alive) || !(AS3_NN(FlxBasic *, m)->visible)) {
			return;
		}
		if (as3_is((void *)m, &Wall_class) && (AS3_NN(Wall *, (AS3_AS((void *)m, Wall)))->stage == 0)) {
			return;
		}
		sprite = AS3_AS((void *)m, FlxSprite);
		ex = AS3_INT(((((Number)(AS3_NN(FlxSprite *, sprite)->x) / (AS3_NN(FlxRect *, FlxG_worldBounds)->width))) * self->width));
		ey = AS3_INT(((((Number)(AS3_NN(FlxSprite *, sprite)->y) / (AS3_NN(FlxRect *, FlxG_worldBounds)->height))) * self->height));
		BitmapData_setPixel32((BitmapData *)(FlxSprite_get_pixels((FlxSprite *)self)), ex, ey, color);
	}
}

bool Minimap_inited;
void Minimap_static_init(void)
{
	if (Minimap_inited)
		return;
	Minimap_inited = true;
	FlxSprite_static_init();
}
