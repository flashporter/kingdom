/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_lf64_class = {
	"pkgfn_lf64", NULL, (void *(*)(void))pkgfn_lf64_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_lf64 *pkgfn_lf64_new(void)
{
	pkgfn_lf64 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_lf64_class;
	pkgfn_lf64_ctor(self);
	return self;
}

void pkgfn_lf64_ctor(pkgfn_lf64 *self)
{
}

Number pkgfn_lf64_call(int32_t addr)
{
	As3Bytes *s = NULL;
	s = pkgfn_scratch_call();
	As3Bytes_writeInt(s, pkgfn_li32_call(addr));
	As3Bytes_writeInt(s, pkgfn_li32_call((int32_t)(uint32_t)(((int64_t)addr + 4))));
	AS3_NN(As3Bytes *, s)->position = 0;
	return As3Bytes_readDouble(s);
	return NAN;
}

void pkgfn_lf64_static_init(void)
{
}
