/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_sxi16_class = {
	"pkgfn_sxi16", NULL, (void *(*)(void))pkgfn_sxi16_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_sxi16 *pkgfn_sxi16_new(void)
{
	pkgfn_sxi16 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_sxi16_class;
	pkgfn_sxi16_ctor(self);
	return self;
}

void pkgfn_sxi16_ctor(pkgfn_sxi16 *self)
{
}

int32_t pkgfn_sxi16_call(int32_t value)
{
	return AS3_SAR(((int32_t)((uint32_t)value << (16 & 31))), 16);
	return 0;
}

void pkgfn_sxi16_static_init(void)
{
}
