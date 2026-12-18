/* flash/filters/ColorMatrixFilter.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT ColorMatrixFilter_gvt = {
	.BitmapFilter_clone = (void *)ColorMatrixFilter_clone,
	.BitmapFilter_applyTo = (void *)ColorMatrixFilter_applyTo,
	.BitmapFilter_padX = (void *)BitmapFilter_padX,
	.BitmapFilter_padY = (void *)BitmapFilter_padY,
	.BitmapFilter_filterKey = (void *)ColorMatrixFilter_filterKey,
};
static const As3GcRef ColorMatrixFilter_gcRefs[] = {
	{(uint16_t)offsetof(ColorMatrixFilter, _matrix), 0},
};
const As3Class ColorMatrixFilter_class = {
	"ColorMatrixFilter", &BitmapFilter_class, NULL,
	.gvt = &ColorMatrixFilter_gvt,
	.gcRefs = ColorMatrixFilter_gcRefs,
	.gcRefCount = 1,
};

ColorMatrixFilter *ColorMatrixFilter_new(As3List *matrix)
{
	ColorMatrixFilter *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ColorMatrixFilter_class;
	BitmapFilter_fields((BitmapFilter *)self);
	ColorMatrixFilter_fields((ColorMatrixFilter *)self);
	ColorMatrixFilter_ctor(self, matrix);
	return self;
}

void ColorMatrixFilter_ctor(ColorMatrixFilter *self, As3List *matrix)
{
	SUPER(BitmapFilter_ctor((BitmapFilter *)self));
	ColorMatrixFilter_set_matrix(self, matrix);
}

/* Flash keeps 20 numbers: a shorter array is filled with 0, the getter returns a copy */
As3List *ColorMatrixFilter_get_matrix(ColorMatrixFilter *self)
{
	AS3_SELF(self);
	return List_slice(AS3_NN(As3List *, self->_matrix), 0, 16777215);
	return NULL;
}

void ColorMatrixFilter_set_matrix(ColorMatrixFilter *self, As3List *value)
{
	int32_t i = 0;
	AS3_SELF(self);
	if (value == NULL) {
		AS3_STORE_FIELD(As3List *, self, self->_matrix, LIST(any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0), any_num(0), any_num(0), any_num(0), any_num(0), any_num(1), any_num(0)));
		return;
	}
	AS3_STORE_FIELD(As3List *, self, self->_matrix, List_new());
	for (i = 0; i < 20; i++) {
		List_push(AS3_NN(As3List *, self->_matrix), any_num((((int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, value)))) ? any_to_num(List_get(value, i)) : 0)));
	}
}

BitmapFilter *ColorMatrixFilter_clone(ColorMatrixFilter *self)
{
	AS3_SELF(self);
	return (BitmapFilter *)ColorMatrixFilter_new(self->_matrix);
	return NULL;
}

void ColorMatrixFilter_applyTo(ColorMatrixFilter *self, BitmapData *target, BitmapData *source, Rectangle *sourceRect, Point *destPoint)
{
	AS3_SELF(self);
	FilterNative_colorMatrix(target, (const BitmapData *)source, (*sourceRect), (*destPoint), self->_matrix);
}

Number ColorMatrixFilter_filterKey(ColorMatrixFilter *self, Number h)
{
	int32_t i = 0;
	AS3_SELF(self);
	h = ((h * 0.97) + 6.0);
	for (i = 0; i < 20; i++) {
		h = ((h * 0.97) + (any_to_num(List_get(self->_matrix, i)) * ((2.3 + (i * 0.37)))));
	}
	return h;
	return NAN;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void ColorMatrixFilter_fields(ColorMatrixFilter *self)
{
}

void ColorMatrixFilter_static_init(void)
{
}
