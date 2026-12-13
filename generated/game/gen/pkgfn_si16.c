/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_si16_class = {
	"pkgfn_si16", NULL, (void *(*)(void))pkgfn_si16_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_si16 *pkgfn_si16_new(void)
{
	pkgfn_si16 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_si16_class;
	pkgfn_si16_ctor(self);
	return self;
}

void pkgfn_si16_ctor(pkgfn_si16 *self)
{
}

void pkgfn_si16_call(int32_t value, int32_t addr)
{
	As3Bytes *m = NULL;
	m = pkgfn_domain_call();
	As3Bytes_set(m, addr, value);
	As3Bytes_set(m, (int32_t)(uint32_t)(((int64_t)addr + 1)), AS3_SAR(value, 8));
}

void pkgfn_si16_static_init(void)
{
}
