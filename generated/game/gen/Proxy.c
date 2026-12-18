/* flash/utils/Proxy.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Proxy_gvt = {
	.Proxy_getProperty = (void *)Proxy_getProperty,
	.Proxy_setProperty = (void *)Proxy_setProperty,
	.Proxy_hasProperty = (void *)Proxy_hasProperty,
	.Proxy_deleteProperty = (void *)Proxy_deleteProperty,
	.Proxy_nextNameIndex = (void *)Proxy_nextNameIndex,
	.Proxy_nextName = (void *)Proxy_nextName,
};
const As3Class Proxy_class = {
	"Proxy", NULL, (void *(*)(void))Proxy_new,
	.gvt = &Proxy_gvt,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

Proxy *Proxy_new(void)
{
	Proxy *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Proxy_class;
	Proxy_fields((Proxy *)self);
	Proxy_ctor(self);
	return self;
}

void Proxy_ctor(Proxy *self)
{
}

Any Proxy_notImplemented(const char *method)
{
	as3_throw(any_obj(IllegalOperationError_new(AS3_CAT("Error #2088: The Proxy class does not implement ", method, ". It must be overridden by a subclass."), 2088)));
	return ANY_UNDEF;
}

Any Proxy_getProperty(Proxy *self, Any name)
{
	AS3_SELF(self);
	return Proxy_notImplemented("getProperty");
	return ANY_UNDEF;
}

void Proxy_setProperty(Proxy *self, Any name, Any value)
{
	AS3_SELF(self);
	Proxy_notImplemented("setProperty");
}

Any Proxy_callProperty(Proxy *self, Any name, As3List *rest)
{
	AS3_SELF(self);
	return Proxy_notImplemented("callProperty");
	return ANY_UNDEF;
}

bool Proxy_hasProperty(Proxy *self, Any name)
{
	AS3_SELF(self);
	return any_to_bool(Proxy_notImplemented("hasProperty"));
	return false;
}

bool Proxy_deleteProperty(Proxy *self, Any name)
{
	AS3_SELF(self);
	return any_to_bool(Proxy_notImplemented("deleteProperty"));
	return false;
}

Any Proxy_getDescendants(Proxy *self, Any name)
{
	AS3_SELF(self);
	return Proxy_notImplemented("getDescendants");
	return ANY_UNDEF;
}

bool Proxy_isAttribute(Proxy *self, Any name)
{
	AS3_SELF(self);
	return any_to_bool(Proxy_notImplemented("isAttribute"));
	return false;
}

int32_t Proxy_nextNameIndex(Proxy *self, int32_t index_)
{
	AS3_SELF(self);
	return AS3_INT(any_to_num(Proxy_notImplemented("nextNameIndex")));
	return 0;
}

const char *Proxy_nextName(Proxy *self, int32_t index_)
{
	AS3_SELF(self);
	return any_coerce_str(Proxy_notImplemented("nextName"));
	return NULL;
}

Any Proxy_nextValue(Proxy *self, int32_t index_)
{
	AS3_SELF(self);
	return Proxy_notImplemented("nextValue");
	return ANY_UNDEF;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Proxy_fields(Proxy *self)
{
}

void Proxy_static_init(void)
{
}
