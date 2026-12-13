/* flash/net/URLRequestMethod.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *URLRequestMethod_GET = "GET";
const char *URLRequestMethod_POST = "POST";
const char *URLRequestMethod_PUT = "PUT";
const char *URLRequestMethod_DELETE = "DELETE";
const char *URLRequestMethod_HEAD = "HEAD";
const char *URLRequestMethod_OPTIONS = "OPTIONS";

const As3Class URLRequestMethod_class = {
	"URLRequestMethod", NULL, (void *(*)(void))URLRequestMethod_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

URLRequestMethod *URLRequestMethod_new(void)
{
	URLRequestMethod *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URLRequestMethod_class;
	URLRequestMethod_fields((URLRequestMethod *)self);
	URLRequestMethod_ctor(self);
	return self;
}

void URLRequestMethod_ctor(URLRequestMethod *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URLRequestMethod_fields(URLRequestMethod *self)
{
}

void URLRequestMethod_static_init(void)
{
}
