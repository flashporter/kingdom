/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_mfence_class = {
	"pkgfn_mfence", NULL, (void *(*)(void))pkgfn_mfence_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_mfence *pkgfn_mfence_new(void)
{
	pkgfn_mfence *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_mfence_class;
	pkgfn_mfence_ctor(self);
	return self;
}

void pkgfn_mfence_ctor(pkgfn_mfence *self)
{
}

void pkgfn_mfence_call(void)
{
}

void pkgfn_mfence_static_init(void)
{
}
