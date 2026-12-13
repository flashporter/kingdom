/* flash/net/LocalConnection.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

typedef struct LocalConnection_send_env LocalConnection_send_env;
struct LocalConnection_send_env {
	void *up;
	LocalConnection *self;
	LocalConnection *self_;
};
static void LocalConnection_fn1(LocalConnection_send_env *_penv);
static Any LocalConnection_fn1_thunk(void *_penv, int argc, const Any *argv);

bool LocalConnection_isSupported = true;

static const GameVT LocalConnection_gvt = {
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
static const As3GcRef LocalConnection_gcRefs[] = {
	{(uint16_t)offsetof(LocalConnection, _listeners), 1},
	{(uint16_t)offsetof(LocalConnection, _dispatchTarget), 1},
	{(uint16_t)offsetof(LocalConnection, client), 1},
};
const As3Class LocalConnection_class = {
	"LocalConnection", &EventDispatcher_class, (void *(*)(void))LocalConnection_new,
	.gvt = &LocalConnection_gvt,
	.gcRefs = LocalConnection_gcRefs,
	.gcRefCount = 3,
};

LocalConnection *LocalConnection_new(void)
{
	if (!LocalConnection_inited)
		LocalConnection_static_init();
	LocalConnection *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &LocalConnection_class;
	EventDispatcher_fields((EventDispatcher *)self);
	LocalConnection_fields((LocalConnection *)self);
	LocalConnection_ctor(self);
	return self;
}

void LocalConnection_ctor(LocalConnection *self)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	AS3_STORE_WB_ANY(self->client, any_obj(self));
}

const char *LocalConnection_get_domain(LocalConnection *self)
{
	AS3_SELF(self);
	return "localhost";
	return NULL;
}

void LocalConnection_allowDomain(LocalConnection *self, As3List *domains)
{
	AS3_SELF(self);
}

void LocalConnection_allowInsecureDomain(LocalConnection *self, As3List *domains)
{
	AS3_SELF(self);
}

void LocalConnection_connect(LocalConnection *self, const char *connectionName)
{
	AS3_SELF(self);
}

void LocalConnection_close(LocalConnection *self)
{
	AS3_SELF(self);
}

void LocalConnection_send(LocalConnection *self, const char *connectionName, const char *methodName, As3List *args)
{
	AS3_SELF(self);
	LocalConnection_send_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->self_ = NULL;
	AS3_STORE_WB(LocalConnection *, _env->self_, self);
	(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(any_fn4(_env, (void *)LocalConnection_fn1, LocalConnection_fn1_thunk, 0), 0, List_new(), false);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void LocalConnection_fields(LocalConnection *self)
{
	self->client = ANY_NULL;
	self->isPerUser = false;
}

bool LocalConnection_inited;
void LocalConnection_static_init(void)
{
	if (LocalConnection_inited)
		return;
	LocalConnection_inited = true;
	EventDispatcher_static_init();
}

static void LocalConnection_fn1(LocalConnection_send_env *_penv)
{
	(void)_penv;
	LocalConnection *self = _penv->self;
	(void)self;
	EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, (Event *)StatusEvent_new(StatusEvent_STATUS, false, false, NULL, "error"));
}

static Any LocalConnection_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	LocalConnection_fn1(_penv);
	return ANY_UNDEF;
}

