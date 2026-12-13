/* flash/net/ObjectEncoding.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t ObjectEncoding_AMF0 = 0;
uint32_t ObjectEncoding_AMF3 = 3;
uint32_t ObjectEncoding_DEFAULT = 3;

const As3Class ObjectEncoding_class = {
	"ObjectEncoding", NULL, (void *(*)(void))ObjectEncoding_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

ObjectEncoding *ObjectEncoding_new(void)
{
	ObjectEncoding *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &ObjectEncoding_class;
	ObjectEncoding_fields((ObjectEncoding *)self);
	ObjectEncoding_ctor(self);
	return self;
}

void ObjectEncoding_ctor(ObjectEncoding *self)
{
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void ObjectEncoding_fields(ObjectEncoding *self)
{
}

void ObjectEncoding_static_init(void)
{
}
