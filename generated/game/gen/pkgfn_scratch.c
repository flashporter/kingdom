/* avm2/intrinsics/memory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_scratch_class = {
	"pkgfn_scratch", NULL, (void *(*)(void))pkgfn_scratch_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_scratch *pkgfn_scratch_new(void)
{
	pkgfn_scratch *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_scratch_class;
	pkgfn_scratch_ctor(self);
	return self;
}

void pkgfn_scratch_ctor(pkgfn_scratch *self)
{
}

As3Bytes *pkgfn_scratch_call(void)
{
	const void *_t1;
	if (pkgvar__scratch_value == NULL) {
		_t1 = &pkgvar__scratch_class, AS3_STORE_WB(As3Bytes *, pkgvar__scratch_value, As3Bytes_new());
	}
	AS3_STORE_WB(const char *, AS3_NN(As3Bytes *, pkgvar__scratch_value)->endian, "littleEndian");
	AS3_NN(As3Bytes *, pkgvar__scratch_value)->position = 0;
	return pkgvar__scratch_value;
	return NULL;
}

void pkgfn_scratch_static_init(void)
{
}
