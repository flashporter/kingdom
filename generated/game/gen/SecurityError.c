/* SecurityError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef SecurityError_gcRefs[] = {
	{(uint16_t)offsetof(SecurityError, _dyn), 0},
	{(uint16_t)offsetof(SecurityError, message), 0},
	{(uint16_t)offsetof(SecurityError, name), 0},
};
const As3Class SecurityError_class = {
	"SecurityError", &Error_class, NULL,
	.gcRefs = SecurityError_gcRefs,
	.gcRefCount = 3,
};

SecurityError *SecurityError_new(const char *message, int32_t id)
{
	SecurityError *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SecurityError_class;
	Error_fields((Error *)self);
	SecurityError_fields((SecurityError *)self);
	SecurityError_ctor(self, message, id);
	return self;
}

void SecurityError_ctor(SecurityError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "SecurityError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SecurityError_fields(SecurityError *self)
{
}

void SecurityError_static_init(void)
{
}
