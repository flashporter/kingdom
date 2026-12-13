/* flash/display/KongregateOfflinePart.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT KongregateOfflinePart_gvt = {
	.EventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.EventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.EventDispatcher_eventParent = (void *)EventDispatcher_eventParent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)EventDispatcher_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)EventDispatcher_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef KongregateOfflinePart_gcRefs[] = {
	{(uint16_t)offsetof(KongregateOfflinePart, _dyn), 0},
	{(uint16_t)offsetof(KongregateOfflinePart, _listeners), 1},
	{(uint16_t)offsetof(KongregateOfflinePart, _dispatchTarget), 1},
};
const As3Class KongregateOfflinePart_class = {
	"KongregateOfflinePart", &EventDispatcher_class, (void *(*)(void))KongregateOfflinePart_new,
	.gvt = &KongregateOfflinePart_gvt,
	.gcRefs = KongregateOfflinePart_gcRefs,
	.gcRefCount = 3,
};

KongregateOfflinePart *KongregateOfflinePart_new(void)
{
	if (!KongregateOfflinePart_inited)
		KongregateOfflinePart_static_init();
	KongregateOfflinePart *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &KongregateOfflinePart_class;
	EventDispatcher_fields((EventDispatcher *)self);
	KongregateOfflinePart_fields((KongregateOfflinePart *)self);
	KongregateOfflinePart_ctor(self);
	return self;
}

void KongregateOfflinePart_ctor(KongregateOfflinePart *self)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
}

bool KongregateOfflinePart_connect(KongregateOfflinePart *self, As3List *args)
{
	AS3_SELF(self);
	return true;
	return false;
}

bool KongregateOfflinePart_isGuest(KongregateOfflinePart *self)
{
	AS3_SELF(self);
	return true;
	return false;
}

bool KongregateOfflinePart_isConnected(KongregateOfflinePart *self)
{
	AS3_SELF(self);
	return false;
	return false;
}

const char *KongregateOfflinePart_getUsername(KongregateOfflinePart *self)
{
	AS3_SELF(self);
	return "Guest";
	return NULL;
}

Number KongregateOfflinePart_getUserId(KongregateOfflinePart *self)
{
	AS3_SELF(self);
	return 0;
	return NAN;
}

const char *KongregateOfflinePart_getGameAuthToken(KongregateOfflinePart *self)
{
	AS3_SELF(self);
	return "";
	return NULL;
}

void KongregateOfflinePart_submit(KongregateOfflinePart *self, As3List *args)
{
	AS3_SELF(self);
}

void KongregateOfflinePart_submitArray(KongregateOfflinePart *self, As3List *args)
{
	AS3_SELF(self);
}

void KongregateOfflinePart_setMode(KongregateOfflinePart *self, As3List *args)
{
	AS3_SELF(self);
}

void KongregateOfflinePart_requestList(KongregateOfflinePart *self, As3List *args)
{
	AS3_SELF(self);
}

void KongregateOfflinePart_showSignInBox(KongregateOfflinePart *self, As3List *args)
{
	AS3_SELF(self);
}

void KongregateOfflinePart_showRegistrationBox(KongregateOfflinePart *self, As3List *args)
{
	AS3_SELF(self);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void KongregateOfflinePart_fields(KongregateOfflinePart *self)
{
}

bool KongregateOfflinePart_inited;
void KongregateOfflinePart_static_init(void)
{
	if (KongregateOfflinePart_inited)
		return;
	KongregateOfflinePart_inited = true;
	EventDispatcher_static_init();
}
