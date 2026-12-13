/* FlxBackdrop.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT FlxBackdrop_gvt = {
	.FlxBasic_destroy = (void *)FlxSprite_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBackdrop_update,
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
static const As3GcRef FlxBackdrop_gcRefs[] = {
	{(uint16_t)offsetof(FlxBackdrop, cameras), 0},
	{(uint16_t)offsetof(FlxBackdrop, velocity), 0},
	{(uint16_t)offsetof(FlxBackdrop, acceleration), 0},
	{(uint16_t)offsetof(FlxBackdrop, drag), 0},
	{(uint16_t)offsetof(FlxBackdrop, maxVelocity), 0},
	{(uint16_t)offsetof(FlxBackdrop, scrollFactor), 0},
	{(uint16_t)offsetof(FlxBackdrop, _point), 0},
	{(uint16_t)offsetof(FlxBackdrop, _rect), 0},
	{(uint16_t)offsetof(FlxBackdrop, last), 0},
	{(uint16_t)offsetof(FlxBackdrop, path), 0},
	{(uint16_t)offsetof(FlxBackdrop, origin), 0},
	{(uint16_t)offsetof(FlxBackdrop, offset), 0},
	{(uint16_t)offsetof(FlxBackdrop, scale), 0},
	{(uint16_t)offsetof(FlxBackdrop, blend), 0},
	{(uint16_t)offsetof(FlxBackdrop, framePixels), 0},
	{(uint16_t)offsetof(FlxBackdrop, _animations), 0},
	{(uint16_t)offsetof(FlxBackdrop, _curAnim), 0},
	{(uint16_t)offsetof(FlxBackdrop, _callback), 1},
	{(uint16_t)offsetof(FlxBackdrop, _pixels), 0},
	{(uint16_t)offsetof(FlxBackdrop, _flashPoint), 0},
	{(uint16_t)offsetof(FlxBackdrop, _flashRect), 0},
	{(uint16_t)offsetof(FlxBackdrop, _flashRect2), 0},
	{(uint16_t)offsetof(FlxBackdrop, _flashPointZero), 0},
	{(uint16_t)offsetof(FlxBackdrop, _colorTransform), 0},
	{(uint16_t)offsetof(FlxBackdrop, _matrix), 0},
};
const As3Class FlxBackdrop_class = {
	"FlxBackdrop", &FlxSprite_class, NULL,
	.gvt = &FlxBackdrop_gvt,
	.gcRefs = FlxBackdrop_gcRefs,
	.gcRefCount = 25,
};

FlxBackdrop *FlxBackdrop_new(const void *graphicClass, Number XScroll, Number YScroll, uint32_t Color)
{
	if (!FlxBackdrop_inited)
		FlxBackdrop_static_init();
	FlxBackdrop *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxBackdrop_class;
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
	FlxBackdrop_ctor(self, graphicClass, XScroll, YScroll, Color);
	return self;
}

void FlxBackdrop_ctor(FlxBackdrop *self, const void *graphicClass, Number XScroll, Number YScroll, uint32_t Color)
{
	BitmapData *graphic = NULL;
	Point *p = NULL;
	SUPER(FlxSprite_ctor((FlxSprite *)self, 0, 0, NULL));
	graphic = FlxG_addBitmap(graphicClass, false, false, NULL);
	self->w = graphic->width;
	FlxSprite_makeGraphic((FlxSprite *)self, (uint32_t)(((int64_t)self->w + FlxG_width)), AS3_UINT(graphic->height), AS3_UINT(0x00000000), true, NULL);
	self->y = ((Number)(((int64_t)FlxG_height - graphic->height)) / 2);
	/* Copy the graphic's pixels to this sprite pixels, adding an extra "fold" */
	p = Point_alloc(0, 0);
	BitmapData_copyPixels((BitmapData *)(FlxSprite_get_pixels((FlxSprite *)self)), (const BitmapData *)graphic, BitmapData_get_rect(graphic), (*p), false);
	p->x = self->w;
	BitmapData_copyPixels((BitmapData *)(FlxSprite_get_pixels((FlxSprite *)self)), (const BitmapData *)graphic, BitmapData_get_rect(graphic), (*p), false);
	self->dirty = true;
	AS3_NN(FlxPoint *, self->scrollFactor)->x = XScroll;
	AS3_NN(FlxPoint *, self->scrollFactor)->y = YScroll;
	V_FlxSprite_set_color((FlxSprite *)self, Color);
}

void FlxBackdrop_update(FlxBackdrop *self)
{
	AS3_SELF(self);
	FlxObject_getScreenXY((FlxObject *)self, self->_point, NULL);
	if (AS3_NN(FlxPoint *, self->_point)->x < (-(Number)self->w)) {
		self->x += self->w;
	} else if (AS3_NN(FlxPoint *, self->_point)->x > 0) {
		self->x -= self->w;
	}
	SUPER(FlxBasic_update((FlxBasic *)self));
}

bool FlxBackdrop_inited;
void FlxBackdrop_static_init(void)
{
	if (FlxBackdrop_inited)
		return;
	FlxBackdrop_inited = true;
	FlxSprite_static_init();
}
