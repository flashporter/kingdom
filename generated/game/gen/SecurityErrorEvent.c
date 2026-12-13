/* flash/events/SecurityErrorEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *SecurityErrorEvent_SECURITY_ERROR = "securityError";

static const GameVT SecurityErrorEvent_gvt = {
	.Event_clone = (void *)SecurityErrorEvent_clone,
};
static const As3GcRef SecurityErrorEvent_gcRefs[] = {
	{(uint16_t)offsetof(SecurityErrorEvent, type), 0},
	{(uint16_t)offsetof(SecurityErrorEvent, target), 1},
	{(uint16_t)offsetof(SecurityErrorEvent, currentTarget), 1},
	{(uint16_t)offsetof(SecurityErrorEvent, text), 0},
};
const As3Class SecurityErrorEvent_class = {
	"SecurityErrorEvent", &ErrorEvent_class, NULL,
	.gvt = &SecurityErrorEvent_gvt,
	.gcRefs = SecurityErrorEvent_gcRefs,
	.gcRefCount = 4,
};

SecurityErrorEvent *SecurityErrorEvent_new(const char *type, bool bubbles, bool cancelable, const char *text, int32_t id)
{
	SecurityErrorEvent *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SecurityErrorEvent_class;
	Event_fields((Event *)self);
	TextEvent_fields((TextEvent *)self);
	ErrorEvent_fields((ErrorEvent *)self);
	SecurityErrorEvent_fields((SecurityErrorEvent *)self);
	SecurityErrorEvent_ctor(self, type, bubbles, cancelable, text, id);
	return self;
}

void SecurityErrorEvent_ctor(SecurityErrorEvent *self, const char *type, bool bubbles, bool cancelable, const char *text, int32_t id)
{
	SUPER(ErrorEvent_ctor((ErrorEvent *)self, type, bubbles, cancelable, text, id));
}

Event *SecurityErrorEvent_clone(SecurityErrorEvent *self)
{
	AS3_SELF(self);
	return (Event *)SecurityErrorEvent_new(self->type, self->bubbles, self->cancelable, self->text, ErrorEvent_get_errorID((ErrorEvent *)self));
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SecurityErrorEvent_fields(SecurityErrorEvent *self)
{
}

void SecurityErrorEvent_static_init(void)
{
}
