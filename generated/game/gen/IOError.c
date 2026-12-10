/* flash/errors/IOError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class IOError_class = {
	"IOError", &Error_class, NULL,
};

IOError *IOError_new(const char *message, int32_t id)
{
	IOError *self = as3_alloc_obj(sizeof *self);
	self->klass = &IOError_class;
	Error_fields((Error *)self);
	IOError_fields((IOError *)self);
	IOError_ctor(self, message, id);
	return self;
}

void IOError_ctor(IOError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "IOError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void IOError_fields(IOError *self)
{
}

void IOError_static_init(void)
{
}
