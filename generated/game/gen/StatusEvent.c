/* flash/events/StatusEvent.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *StatusEvent_STATUS = "status";

static const GameVT StatusEvent_gvt = {
	.Event_clone = (void *)StatusEvent_clone,
};
const As3Class StatusEvent_class = {
	"StatusEvent", &Event_class, NULL,
	.gvt = &StatusEvent_gvt,
};

StatusEvent *StatusEvent_new(const char *type, bool bubbles, bool cancelable, const char *code, const char *level)
{
	StatusEvent *self = as3_alloc_obj(sizeof *self);
	self->klass = &StatusEvent_class;
	Event_fields((Event *)self);
	StatusEvent_fields((StatusEvent *)self);
	StatusEvent_ctor(self, type, bubbles, cancelable, code, level);
	return self;
}

void StatusEvent_ctor(StatusEvent *self, const char *type, bool bubbles, bool cancelable, const char *code, const char *level)
{
	SUPER(Event_ctor((Event *)self, type, bubbles, cancelable));
	AS3_STORE_FIELD(const char *, self, self->code, code);
	AS3_STORE_FIELD(const char *, self, self->level, level);
}

Event *StatusEvent_clone(StatusEvent *self)
{
	AS3_SELF(self);
	return (Event *)StatusEvent_new(self->type, self->bubbles, self->cancelable, self->code, self->level);
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void StatusEvent_fields(StatusEvent *self)
{
}

void StatusEvent_static_init(void)
{
}
