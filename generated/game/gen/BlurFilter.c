/* flash/filters/BlurFilter.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT BlurFilter_gvt = {
	.BitmapFilter_clone = (void *)BlurFilter_clone,
	.BitmapFilter_applyTo = (void *)BlurFilter_applyTo,
};
const As3Class BlurFilter_class = {
	"BlurFilter", &BitmapFilter_class, NULL,
	.gvt = &BlurFilter_gvt,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

BlurFilter *BlurFilter_new(Number blurX, Number blurY, int32_t quality)
{
	BlurFilter *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &BlurFilter_class;
	BitmapFilter_fields((BitmapFilter *)self);
	BlurFilter_fields((BlurFilter *)self);
	BlurFilter_ctor(self, blurX, blurY, quality);
	return self;
}

void BlurFilter_ctor(BlurFilter *self, Number blurX, Number blurY, int32_t quality)
{
	SUPER(BitmapFilter_ctor((BitmapFilter *)self));
	self->blurX = blurX;
	self->blurY = blurY;
	self->quality = quality;
}

BitmapFilter *BlurFilter_clone(BlurFilter *self)
{
	AS3_SELF(self);
	return (BitmapFilter *)BlurFilter_new(self->blurX, self->blurY, self->quality);
	return NULL;
}

void BlurFilter_applyTo(BlurFilter *self, BitmapData *target, BitmapData *source, Rectangle *sourceRect, Point *destPoint)
{
	As3List *px = NULL;
	As3List *_t1;
	int32_t _t2;
	int32_t _t3;
	int32_t _t4;
	int32_t _t5;
	AS3_SELF(self);
	px = BitmapFilter_read(source, sourceRect);
	_t1 = px, _t2 = AS3_INT(sourceRect->width), _t3 = AS3_INT(sourceRect->height), _t4 = AS3_INT(((Number)self->blurX / 2)), _t5 = AS3_INT(((Number)self->blurY / 2)), BitmapFilter_boxBlur(_t1, _t2, _t3, _t4, _t5, AS3_INT(Math_max(1, self->quality)));
	BitmapFilter_write(target, px, AS3_INT(sourceRect->width), AS3_INT(sourceRect->height), destPoint);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void BlurFilter_fields(BlurFilter *self)
{
	self->blurX = NAN;
	self->blurY = NAN;
}

void BlurFilter_static_init(void)
{
}
