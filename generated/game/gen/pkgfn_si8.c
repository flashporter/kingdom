/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_si8_class = {
	"pkgfn_si8", NULL, (void *(*)(void))pkgfn_si8_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_si8 *pkgfn_si8_new(void)
{
	pkgfn_si8 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_si8_class;
	pkgfn_si8_ctor(self);
	return self;
}

void pkgfn_si8_ctor(pkgfn_si8 *self)
{
}

void pkgfn_si8_call(int32_t value, int32_t addr)
{
	As3Bytes *_t1;
	int32_t _t2;
	int32_t _t3;
	_t1 = pkgfn_domain_call(), _t2 = addr, _t3 = value, As3Bytes_set(_t1, _t2, _t3);
}

void pkgfn_si8_static_init(void)
{
}
