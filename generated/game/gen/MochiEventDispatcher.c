/* mochi/as3/MochiEventDispatcher.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */

static const As3GcRef MochiEventDispatcher_gcRefs[] = {
	{(uint16_t)offsetof(MochiEventDispatcher, eventTable), 1},
};
const As3Class MochiEventDispatcher_class = {
	"MochiEventDispatcher", NULL, (void *(*)(void))MochiEventDispatcher_new,
	.gcRefs = MochiEventDispatcher_gcRefs,
	.gcRefCount = 1,
};

MochiEventDispatcher *MochiEventDispatcher_new(void)
{
	MochiEventDispatcher *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiEventDispatcher_class;
	AS3_STORE_WB_ANY(self->eventTable, ANY_NULL);
	MochiEventDispatcher_ctor(self);
	return self;
}

void MochiEventDispatcher_ctor(MochiEventDispatcher *self)
{
	AS3_STORE_WB_ANY(self->eventTable, any_obj(Dict_new()));
}

void MochiEventDispatcher_addEventListener(MochiEventDispatcher *self, const char *event, Any delegate)
{
	AS3_SELF(self);
	/* Make sure we don't refire events */
	MochiEventDispatcher_removeEventListener((MochiEventDispatcher *)self, event, delegate);
	dyn_callv_site(&_dx1, &MochiEventDispatcher_class, dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event)), "push", 1, (Any[]){delegate});
}

void MochiEventDispatcher_removeEventListener(MochiEventDispatcher *self, const char *event, Any delegate)
{
	Any s = ANY_NULL;
	uint32_t _i1;
	As3List *_l1;
	AS3_SELF(self);
	/* Abort if event is not monitored */
	if (any_eq(dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event)), ANY_UNDEF)) {
		dyn_index_set_in(&MochiEventDispatcher_class, self->eventTable, any_str(event), any_obj(List_new()));
		return;
	}
	for (_l1 = any_keys(dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event))), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		s = List_get(_l1, _i1);
		if (!any_eq(dyn_index_in(&MochiEventDispatcher_class, dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event)), s), delegate)) {
			continue;
		}
		dyn_callv_site(&_dx2, &MochiEventDispatcher_class, dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event)), "splice", 2, (Any[]){any_num(any_to_num(s)), any_num(1)});
	}
}

void MochiEventDispatcher_triggerEvent(MochiEventDispatcher *self, const char *event, Any args)
{
	Any i = ANY_NULL;
	uint32_t _i1;
	As3List *_l1;
	AS3_SELF(self);
	/* Abort if event is not monitored */
	if (any_eq(dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event)), ANY_UNDEF)) {
		return;
	}
	for (_l1 = any_keys(dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event))), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		i = List_get(_l1, _i1);
		dyn_call_index_in(&MochiEventDispatcher_class, dyn_index_in(&MochiEventDispatcher_class, self->eventTable, any_str(event)), i, 1, (Any[]){args});
	}
}

void MochiEventDispatcher_static_init(void)
{
}
