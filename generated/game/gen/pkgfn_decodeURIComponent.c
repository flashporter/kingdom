/* decodeURIComponent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class pkgfn_decodeURIComponent_class = {
	"pkgfn_decodeURIComponent", NULL, (void *(*)(void))pkgfn_decodeURIComponent_new,
};

pkgfn_decodeURIComponent *pkgfn_decodeURIComponent_new(void)
{
	pkgfn_decodeURIComponent *self = as3_alloc_obj(sizeof *self);
	self->klass = &pkgfn_decodeURIComponent_class;
	pkgfn_decodeURIComponent_ctor(self);
	return self;
}

void pkgfn_decodeURIComponent_ctor(pkgfn_decodeURIComponent *self)
{
}

const char *pkgfn_decodeURIComponent_call(const char *uri)
{
	return URICodec_decode(uri, "");
	return NULL;
}

void pkgfn_decodeURIComponent_static_init(void)
{
}
