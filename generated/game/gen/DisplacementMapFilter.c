/* flash/filters/DisplacementMapFilter.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT DisplacementMapFilter_gvt = {
	.BitmapFilter_clone = (void *)DisplacementMapFilter_clone,
	.BitmapFilter_applyTo = (void *)DisplacementMapFilter_applyTo,
	.BitmapFilter_padX = (void *)BitmapFilter_padX,
	.BitmapFilter_padY = (void *)BitmapFilter_padY,
	.BitmapFilter_filterKey = (void *)BitmapFilter_filterKey,
};
static const As3GcRef DisplacementMapFilter_gcRefs[] = {
	{(uint16_t)offsetof(DisplacementMapFilter, mapBitmap), 0},
	{(uint16_t)offsetof(DisplacementMapFilter, mapPoint), 0},
	{(uint16_t)offsetof(DisplacementMapFilter, mode), 0},
};
const As3Class DisplacementMapFilter_class = {
	"DisplacementMapFilter", &BitmapFilter_class, NULL,
	.gvt = &DisplacementMapFilter_gvt,
	.gcRefs = DisplacementMapFilter_gcRefs,
	.gcRefCount = 3,
};

DisplacementMapFilter *DisplacementMapFilter_new(BitmapData *mapBitmap, Point *mapPoint, uint32_t componentX, uint32_t componentY, Number scaleX, Number scaleY, const char *mode, uint32_t color, Number alpha)
{
	DisplacementMapFilter *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &DisplacementMapFilter_class;
	BitmapFilter_fields((BitmapFilter *)self);
	DisplacementMapFilter_fields((DisplacementMapFilter *)self);
	DisplacementMapFilter_ctor(self, mapBitmap, mapPoint, componentX, componentY, scaleX, scaleY, mode, color, alpha);
	return self;
}

void DisplacementMapFilter_ctor(DisplacementMapFilter *self, BitmapData *mapBitmap, Point *mapPoint, uint32_t componentX, uint32_t componentY, Number scaleX, Number scaleY, const char *mode, uint32_t color, Number alpha)
{
	DisplacementMapFilter *_t1;
	SUPER(BitmapFilter_ctor((BitmapFilter *)self));
	AS3_STORE_FIELD(BitmapData *, self, self->mapBitmap, mapBitmap);
	_t1 = self, AS3_STORE_FIELD(Point *, AS3_NN(DisplacementMapFilter *, _t1), AS3_NN(DisplacementMapFilter *, _t1)->mapPoint, ((mapPoint == NULL) ? Point_alloc(0, 0) : mapPoint));
	self->componentX = componentX;
	self->componentY = componentY;
	self->scaleX = scaleX;
	self->scaleY = scaleY;
	AS3_STORE_FIELD(const char *, self, self->mode, mode);
	self->color = color;
	self->alpha = alpha;
}

BitmapFilter *DisplacementMapFilter_clone(DisplacementMapFilter *self)
{
	BitmapData *_t1;
	Point *_t2;
	AS3_SELF(self);
	return (BitmapFilter *)(_t1 = self->mapBitmap, _t2 = Point_clone((Point *)self->mapPoint), DisplacementMapFilter_new(_t1, _t2, self->componentX, self->componentY, self->scaleX, self->scaleY, self->mode, self->color, self->alpha));
	return NULL;
}

void DisplacementMapFilter_applyTo(DisplacementMapFilter *self, BitmapData *target, BitmapData *source, Rectangle *sourceRect, Point *destPoint)
{
	AS3_SELF(self);
	if (self->mapBitmap != NULL) {
		FilterNative_displacement(target, (const BitmapData *)source, (*sourceRect), (*destPoint), self->mapBitmap, (*self->mapPoint), self->componentX, self->componentY, self->scaleX, self->scaleY, self->mode, self->color, self->alpha);
	}
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void DisplacementMapFilter_fields(DisplacementMapFilter *self)
{
	self->scaleX = NAN;
	self->scaleY = NAN;
	self->alpha = NAN;
}

void DisplacementMapFilter_static_init(void)
{
}
