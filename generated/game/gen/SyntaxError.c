/* SyntaxError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class SyntaxError_class = {
	"SyntaxError", &Error_class, NULL,
};

SyntaxError *SyntaxError_new(const char *message, int32_t id)
{
	SyntaxError *self = as3_alloc_obj(sizeof *self);
	self->klass = &SyntaxError_class;
	Error_fields((Error *)self);
	SyntaxError_fields((SyntaxError *)self);
	SyntaxError_ctor(self, message, id);
	return self;
}

void SyntaxError_ctor(SyntaxError *self, const char *message, int32_t id)
{
	SUPER(Error_ctor((Error *)self, message, id));
	AS3_STORE_FIELD(const char *, self, self->name, "SyntaxError");
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SyntaxError_fields(SyntaxError *self)
{
}

void SyntaxError_static_init(void)
{
}
