/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_sf32_class = {
	"pkgfn_sf32", NULL, (void *(*)(void))pkgfn_sf32_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_sf32 *pkgfn_sf32_new(void)
{
	pkgfn_sf32 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_sf32_class;
	pkgfn_sf32_ctor(self);
	return self;
}

void pkgfn_sf32_ctor(pkgfn_sf32 *self)
{
}

void pkgfn_sf32_call(Number value, int32_t addr)
{
	As3Bytes *s = NULL;
	int32_t _t1;
	s = pkgfn_scratch_call();
	As3Bytes_writeFloat(s, value);
	AS3_NN(As3Bytes *, s)->position = 0;
	_t1 = As3Bytes_readInt(s), pkgfn_si32_call(_t1, addr);
}

void pkgfn_sf32_static_init(void)
{
}
