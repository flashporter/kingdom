/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

As3Bytes *pkgvar__scratch_value;

const As3Class pkgvar__scratch_class = {
	"pkgvar__scratch", NULL, (void *(*)(void))pkgvar__scratch_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgvar__scratch *pkgvar__scratch_new(void)
{
	pkgvar__scratch *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgvar__scratch_class;
	pkgvar__scratch_ctor(self);
	return self;
}

/* one buffer for the float <-> bits conversions, made once (no allocation per call) */
void pkgvar__scratch_ctor(pkgvar__scratch *self)
{
}

void pkgvar__scratch_static_init(void)
{
}
