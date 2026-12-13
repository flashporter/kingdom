/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_sxi8_class = {
	"pkgfn_sxi8", NULL, (void *(*)(void))pkgfn_sxi8_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_sxi8 *pkgfn_sxi8_new(void)
{
	pkgfn_sxi8 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_sxi8_class;
	pkgfn_sxi8_ctor(self);
	return self;
}

void pkgfn_sxi8_ctor(pkgfn_sxi8 *self)
{
}

int32_t pkgfn_sxi8_call(int32_t value)
{
	return AS3_SAR(((int32_t)((uint32_t)value << (24 & 31))), 24);
	return 0;
}

void pkgfn_sxi8_static_init(void)
{
}
