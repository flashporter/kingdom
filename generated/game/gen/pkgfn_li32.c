/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_li32_class = {
	"pkgfn_li32", NULL, (void *(*)(void))pkgfn_li32_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_li32 *pkgfn_li32_new(void)
{
	pkgfn_li32 *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_li32_class;
	pkgfn_li32_ctor(self);
	return self;
}

void pkgfn_li32_ctor(pkgfn_li32 *self)
{
}

int32_t pkgfn_li32_call(int32_t addr)
{
	As3Bytes *m = NULL;
	m = pkgfn_domain_call();
	return (((As3Bytes_get(m, addr) | (((int32_t)((uint32_t)(As3Bytes_get(m, (int32_t)(uint32_t)(((int64_t)addr + 1)))) << (8 & 31))))) | (((int32_t)((uint32_t)(As3Bytes_get(m, (int32_t)(uint32_t)(((int64_t)addr + 2)))) << (16 & 31))))) | (((int32_t)((uint32_t)(As3Bytes_get(m, (int32_t)(uint32_t)(((int64_t)addr + 3)))) << (24 & 31)))));
	return 0;
}

void pkgfn_li32_static_init(void)
{
}
