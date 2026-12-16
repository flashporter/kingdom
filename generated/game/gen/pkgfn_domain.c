/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_domain_class = {
	"pkgfn_domain", NULL, (void *(*)(void))pkgfn_domain_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_domain *pkgfn_domain_new(void)
{
	pkgfn_domain *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_domain_class;
	pkgfn_domain_ctor(self);
	return self;
}

void pkgfn_domain_ctor(pkgfn_domain *self)
{
}

As3Bytes *pkgfn_domain_call(void)
{
	Any memory = ANY_NULL;
	memory = AS3_NN(ApplicationDomain *, ApplicationDomain_get_currentDomain())->domainMemory;
	if (any_is_null(memory)) {
		as3_throw(any_obj(RangeError_new("Error #1506: the supplied index is out of bounds: domainMemory is not set.", 0)));
	}
	return (As3Bytes *)as3_as(any_to_inst(memory), &As3Bytes_class);
	return NULL;
}

void pkgfn_domain_static_init(void)
{
}
