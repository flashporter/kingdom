/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_lf32_class = {
	"pkgfn_lf32", NULL, (void *(*)(void))pkgfn_lf32_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_lf32 *pkgfn_lf32_new(void)
{
	pkgfn_lf32 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_lf32_class;
	pkgfn_lf32_ctor(self);
	return self;
}

void pkgfn_lf32_ctor(pkgfn_lf32 *self)
{
}

Number pkgfn_lf32_call(int32_t addr)
{
	As3Bytes *s = NULL;
	s = pkgfn_scratch_call();
	As3Bytes_writeInt(s, pkgfn_li32_call(addr));
	AS3_NN(As3Bytes *, s)->position = 0;
	return As3Bytes_readFloat(s);
	return NAN;
}

void pkgfn_lf32_static_init(void)
{
}
