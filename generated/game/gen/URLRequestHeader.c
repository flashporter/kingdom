/* flash/net/URLRequestHeader.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef URLRequestHeader_gcRefs[] = {
	{(uint16_t)offsetof(URLRequestHeader, name), 0},
	{(uint16_t)offsetof(URLRequestHeader, value), 0},
};
const As3Class URLRequestHeader_class = {
	"URLRequestHeader", NULL, NULL,
	.gcRefs = URLRequestHeader_gcRefs,
	.gcRefCount = 2,
};

URLRequestHeader *URLRequestHeader_new(const char *name, const char *value)
{
	URLRequestHeader *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URLRequestHeader_class;
	URLRequestHeader_fields((URLRequestHeader *)self);
	URLRequestHeader_ctor(self, name, value);
	return self;
}

void URLRequestHeader_ctor(URLRequestHeader *self, const char *name, const char *value)
{
	AS3_STORE_FIELD(const char *, self, self->name, name);
	AS3_STORE_FIELD(const char *, self, self->value, value);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URLRequestHeader_fields(URLRequestHeader *self)
{
}

void URLRequestHeader_static_init(void)
{
}
