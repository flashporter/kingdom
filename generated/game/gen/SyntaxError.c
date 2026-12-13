/* SyntaxError.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef SyntaxError_gcRefs[] = {
	{(uint16_t)offsetof(SyntaxError, _dyn), 0},
	{(uint16_t)offsetof(SyntaxError, message), 0},
	{(uint16_t)offsetof(SyntaxError, name), 0},
};
const As3Class SyntaxError_class = {
	"SyntaxError", &Error_class, NULL,
	.gcRefs = SyntaxError_gcRefs,
	.gcRefCount = 3,
};

SyntaxError *SyntaxError_new(const char *message, int32_t id)
{
	SyntaxError *self = as3_alloc_class_obj(sizeof *self);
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
