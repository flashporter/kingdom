/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_li8_class = {
	"pkgfn_li8", NULL, (void *(*)(void))pkgfn_li8_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_li8 *pkgfn_li8_new(void)
{
	pkgfn_li8 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_li8_class;
	pkgfn_li8_ctor(self);
	return self;
}

void pkgfn_li8_ctor(pkgfn_li8 *self)
{
}

int32_t pkgfn_li8_call(int32_t addr)
{
	As3Bytes *_t1;
	int32_t _t2;
	return AS3_SAR(((int32_t)((uint32_t)(_t1 = pkgfn_domain_call(), _t2 = addr, As3Bytes_get(_t1, _t2)) << (24 & 31))), 24);
	return 0;
}

void pkgfn_li8_static_init(void)
{
}
