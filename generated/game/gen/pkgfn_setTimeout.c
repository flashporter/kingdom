/* flash/utils/setTimeout.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_setTimeout_class = {
	"pkgfn_setTimeout", NULL, (void *(*)(void))pkgfn_setTimeout_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_setTimeout *pkgfn_setTimeout_new(void)
{
	pkgfn_setTimeout *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_setTimeout_class;
	pkgfn_setTimeout_ctor(self);
	return self;
}

void pkgfn_setTimeout_ctor(pkgfn_setTimeout *self)
{
}

uint32_t pkgfn_setTimeout_call(Any closure, Number delay, As3List *args)
{
	return ((TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(closure, delay, args, false));
	return 0;
}

void pkgfn_setTimeout_static_init(void)
{
}
