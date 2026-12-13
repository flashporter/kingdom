/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_casi32_class = {
	"pkgfn_casi32", NULL, (void *(*)(void))pkgfn_casi32_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_casi32 *pkgfn_casi32_new(void)
{
	pkgfn_casi32 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_casi32_class;
	pkgfn_casi32_ctor(self);
	return self;
}

void pkgfn_casi32_ctor(pkgfn_casi32 *self)
{
}

int32_t pkgfn_casi32_call(int32_t addr, int32_t expectedVal, int32_t newVal)
{
	int32_t old = 0;
	old = pkgfn_li32_call(addr);
	if (old == expectedVal) {
		pkgfn_si32_call(newVal, addr);
	}
	return old;
	return 0;
}

void pkgfn_casi32_static_init(void)
{
}
