/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_sxi1_class = {
	"pkgfn_sxi1", NULL, (void *(*)(void))pkgfn_sxi1_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_sxi1 *pkgfn_sxi1_new(void)
{
	pkgfn_sxi1 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_sxi1_class;
	pkgfn_sxi1_ctor(self);
	return self;
}

void pkgfn_sxi1_ctor(pkgfn_sxi1 *self)
{
}

int32_t pkgfn_sxi1_call(int32_t value)
{
	return AS3_SAR(((int32_t)((uint32_t)value << (31 & 31))), 31);
	return 0;
}

void pkgfn_sxi1_static_init(void)
{
}
