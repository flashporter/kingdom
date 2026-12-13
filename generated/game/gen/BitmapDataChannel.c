/* flash/display/BitmapDataChannel.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t BitmapDataChannel_RED = 1;
uint32_t BitmapDataChannel_GREEN = 2;
uint32_t BitmapDataChannel_BLUE = 4;
uint32_t BitmapDataChannel_ALPHA = 8;

const As3Class BitmapDataChannel_class = {
	"BitmapDataChannel", NULL, (void *(*)(void))BitmapDataChannel_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

BitmapDataChannel *BitmapDataChannel_new(void)
{
	BitmapDataChannel *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &BitmapDataChannel_class;
	BitmapDataChannel_fields((BitmapDataChannel *)self);
	BitmapDataChannel_ctor(self);
	return self;
}

void BitmapDataChannel_ctor(BitmapDataChannel *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void BitmapDataChannel_fields(BitmapDataChannel *self)
{
}

void BitmapDataChannel_static_init(void)
{
}
