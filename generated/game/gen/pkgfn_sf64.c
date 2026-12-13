/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_sf64_class = {
	"pkgfn_sf64", NULL, (void *(*)(void))pkgfn_sf64_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_sf64 *pkgfn_sf64_new(void)
{
	pkgfn_sf64 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_sf64_class;
	pkgfn_sf64_ctor(self);
	return self;
}

void pkgfn_sf64_ctor(pkgfn_sf64 *self)
{
}

void pkgfn_sf64_call(Number value, int32_t addr)
{
	As3Bytes *s = NULL;
	int32_t _t1;
	int32_t _t2;
	s = pkgfn_scratch_call();
	As3Bytes_writeDouble(s, value);
	AS3_NN(As3Bytes *, s)->position = 0;
	_t1 = As3Bytes_readInt(s), pkgfn_si32_call(_t1, addr);
	_t2 = As3Bytes_readInt(s), pkgfn_si32_call(_t2, (int32_t)(uint32_t)(((int64_t)addr + 4)));
}

void pkgfn_sf64_static_init(void)
{
}
