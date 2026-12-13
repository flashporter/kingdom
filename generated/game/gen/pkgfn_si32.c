/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_si32_class = {
	"pkgfn_si32", NULL, (void *(*)(void))pkgfn_si32_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_si32 *pkgfn_si32_new(void)
{
	pkgfn_si32 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_si32_class;
	pkgfn_si32_ctor(self);
	return self;
}

void pkgfn_si32_ctor(pkgfn_si32 *self)
{
}

void pkgfn_si32_call(int32_t value, int32_t addr)
{
	As3Bytes *m = NULL;
	m = pkgfn_domain_call();
	As3Bytes_set(m, addr, value);
	As3Bytes_set(m, (int32_t)(uint32_t)(((int64_t)addr + 1)), AS3_SAR(value, 8));
	As3Bytes_set(m, (int32_t)(uint32_t)(((int64_t)addr + 2)), AS3_SAR(value, 16));
	As3Bytes_set(m, (int32_t)(uint32_t)(((int64_t)addr + 3)), AS3_SAR(value, 24));
}

void pkgfn_si32_static_init(void)
{
}
