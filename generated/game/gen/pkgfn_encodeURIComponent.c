/* encodeURIComponent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_encodeURIComponent_class = {
	"pkgfn_encodeURIComponent", NULL, (void *(*)(void))pkgfn_encodeURIComponent_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

pkgfn_encodeURIComponent *pkgfn_encodeURIComponent_new(void)
{
	pkgfn_encodeURIComponent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &pkgfn_encodeURIComponent_class;
	pkgfn_encodeURIComponent_ctor(self);
	return self;
}

void pkgfn_encodeURIComponent_ctor(pkgfn_encodeURIComponent *self)
{
}

const char *pkgfn_encodeURIComponent_call(const char *uri)
{
	return URICodec_encode(uri, "-_.!~*'()");
	return NULL;
}

void pkgfn_encodeURIComponent_static_init(void)
{
}
