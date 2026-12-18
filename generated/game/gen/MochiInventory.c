/* mochi/as3/MochiInventory.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */
static As3DynSite _dx6; /* a dynamic access's site */
static As3DynSite _dx7; /* a dynamic access's site */
static As3DynSite _dx8; /* a dynamic access's site */
static As3DynSite _dx9; /* a dynamic access's site */
static As3DynSite _dx10; /* a dynamic access's site */
static As3DynSite _dx11; /* a dynamic access's site */
static As3DynSite _dx12; /* a dynamic access's site */
static As3DynSite _dx13; /* a dynamic access's site */
static As3DynSite _dx14; /* a dynamic access's site */
static As3DynSite _dx15; /* a dynamic access's site */
static As3DynSite _dx16; /* a dynamic access's site */
static As3DynSite _dx17; /* a dynamic access's site */
static As3DynSite _dx18; /* a dynamic access's site */
static As3DynSite _dx19; /* a dynamic access's site */
static As3DynSite _dx20; /* a dynamic access's site */
static As3DynSite _dx21; /* a dynamic access's site */
static As3DynSite _dx22; /* a dynamic access's site */
static As3DynSite _dx23; /* a dynamic access's site */
static As3DynSite _dx24; /* a dynamic access's site */
static As3DynSite _dx25; /* a dynamic access's site */
static As3DynSite _dx26; /* a dynamic access's site */

const char *MochiInventory_CONSUMER_KEY = "MochiConsumables";
const char *MochiInventory_KEY_SALT = " syncMaint\001";
const char *MochiInventory_READY = "InvReady";
const char *MochiInventory_WRITTEN = "InvWritten";
const char *MochiInventory_ERROR = "Error";
const char *MochiInventory_IO_ERROR = "IoError";
const char *MochiInventory_VALUE_ERROR = "InvValueError";
const char *MochiInventory_NOT_READY = "InvNotReady";
MochiEventDispatcher *MochiInventory__dispatcher;

static const GameVT MochiInventory_gvt = {
	.Proxy_getProperty = (void *)MochiInventory_getProperty,
	.Proxy_setProperty = (void *)MochiInventory_setProperty,
	.Proxy_hasProperty = (void *)MochiInventory_hasProperty,
	.Proxy_deleteProperty = (void *)MochiInventory_deleteProperty,
	.Proxy_nextNameIndex = (void *)MochiInventory_nextNameIndex,
	.Proxy_nextName = (void *)MochiInventory_nextName,
};
static const As3GcRef MochiInventory_gcRefs[] = {
	{(uint16_t)offsetof(MochiInventory, _dyn), 0},
	{(uint16_t)offsetof(MochiInventory, _timer), 0},
	{(uint16_t)offsetof(MochiInventory, _consumableProperties), 1},
	{(uint16_t)offsetof(MochiInventory, _names), 0},
	{(uint16_t)offsetof(MochiInventory, _storeSync), 1},
};
const As3Class MochiInventory_class = {
	"MochiInventory", &Proxy_class, (void *(*)(void))MochiInventory_new,
	.gvt = &MochiInventory_gvt,
	.gcRefs = MochiInventory_gcRefs,
	.gcRefCount = 5,
};

MochiInventory *MochiInventory_new(void)
{
	if (!MochiInventory_inited)
		MochiInventory_static_init();
	MochiInventory *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiInventory_class;
	Proxy_fields((Proxy *)self);
	AS3_STORE_WB_ANY(self->_consumableProperties, ANY_NULL);
	self->_outstandingID = NAN;
	self->_syncID = NAN;
	AS3_STORE_WB_ANY(self->_storeSync, ANY_NULL);
	MochiInventory_ctor(self);
	return self;
}

void MochiInventory_ctor(MochiInventory *self)
{
	SUPER(Proxy_ctor((Proxy *)self));
	(MochiCoins_inited ? (void)0 : MochiCoins_static_init()), MochiCoins_addEventListener((*((MochiCoins_inited ? (void)0 : MochiCoins_static_init()), &MochiCoins_ITEM_OWNED)), any_fn(self, (void *)MochiInventory_itemOwned));
	(MochiCoins_inited ? (void)0 : MochiCoins_static_init()), MochiCoins_addEventListener((*((MochiCoins_inited ? (void)0 : MochiCoins_static_init()), &MochiCoins_ITEM_NEW)), any_fn(self, (void *)MochiInventory_newItems));
	(MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_addEventListener((*((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), &MochiSocial_LOGGED_IN)), any_fn(self, (void *)MochiInventory_loggedIn));
	(MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_addEventListener((*((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), &MochiSocial_LOGGED_OUT)), any_fn(self, (void *)MochiInventory_loggedOut));
	AS3_STORE_WB_ANY(self->_storeSync, any_obj(Dict_new()));
	self->_syncPending = false;
	self->_outstandingID = 0;
	self->_syncID = 0;
	/* 1 Second pooled update interval */
	AS3_STORE_FIELD(Timer *, self, self->_timer, Timer_new(1000, 0));
	V_EventDispatcher_addEventListener(self->_timer, TimerEvent_TIMER, any_fn(self, (void *)MochiInventory_sync), false, 0, false);
	Timer_start((Timer *)self->_timer);
	/* Defer property snag until a login occurs */
	if ((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_get_loggedIn()) {
		MochiInventory_loggedIn((MochiInventory *)self, any_obj(NULL));
	} else {
		MochiInventory_loggedOut((MochiInventory *)self, any_obj(NULL));
	}
}

void MochiInventory_release(MochiInventory *self)
{
	AS3_SELF(self);
	(MochiCoins_inited ? (void)0 : MochiCoins_static_init()), MochiCoins_removeEventListener((*((MochiCoins_inited ? (void)0 : MochiCoins_static_init()), &MochiCoins_ITEM_NEW)), any_fn(self, (void *)MochiInventory_newItems));
	(MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_removeEventListener((*((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), &MochiSocial_LOGGED_IN)), any_fn(self, (void *)MochiInventory_loggedIn));
	(MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_removeEventListener((*((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), &MochiSocial_LOGGED_OUT)), any_fn(self, (void *)MochiInventory_loggedOut));
}

void MochiInventory_loggedOut(MochiInventory *self, Any args)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->_consumableProperties, any_obj(NULL));
}

void MochiInventory_loggedIn(MochiInventory *self, Any args)
{
	AS3_SELF(self);
	(MochiUserData_inited ? (void)0 : MochiUserData_static_init()), MochiUserData_get(MochiInventory_CONSUMER_KEY, any_fn(self, (void *)MochiInventory_getConsumableBag));
}

/* --- Callback system ---------- */
void MochiInventory_addEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_addEventListener((MochiEventDispatcher *)MochiInventory__dispatcher, eventType, delegate);
}

void MochiInventory_triggerEvent(const char *eventType, Any args)
{
	MochiEventDispatcher_triggerEvent((MochiEventDispatcher *)MochiInventory__dispatcher, eventType, args);
}

void MochiInventory_removeEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_removeEventListener((MochiEventDispatcher *)MochiInventory__dispatcher, eventType, delegate);
}

void MochiInventory_newItems(MochiInventory *self, Any event)
{
	AS3_SELF(self);
	if (!(any_to_bool(dyn_index_in(&MochiInventory_class, any_obj(self), any_str(AS3_CAT(as3_any_add_str(dyn_get_site(&_dx1, &MochiInventory_class, event, "id"), MochiInventory_KEY_SALT))))))) {
		dyn_index_set_in(&MochiInventory_class, any_obj(self), any_str(AS3_CAT(as3_any_add_str(dyn_get_site(&_dx2, &MochiInventory_class, event, "id"), MochiInventory_KEY_SALT))), any_num(0));
	}
	if (!(any_to_bool(dyn_index_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx3, &MochiInventory_class, event, "id"))))) {
		dyn_index_set_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx4, &MochiInventory_class, event, "id"), any_num(0));
	}
	dyn_index_set_in(&MochiInventory_class, any_obj(self), any_str(AS3_CAT(as3_any_add_str(dyn_get_site(&_dx5, &MochiInventory_class, event, "id"), MochiInventory_KEY_SALT))), any_add(dyn_index_in(&MochiInventory_class, any_obj(self), any_str(AS3_CAT(as3_any_add_str(dyn_get_site(&_dx5, &MochiInventory_class, event, "id"), MochiInventory_KEY_SALT)))), dyn_get_site(&_dx6, &MochiInventory_class, event, "count")));
	dyn_index_set_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx7, &MochiInventory_class, event, "id"), any_add(dyn_index_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx7, &MochiInventory_class, event, "id")), dyn_get_site(&_dx8, &MochiInventory_class, event, "count")));
	/* Do consumables! */
	if (dyn_bool_site(&_dx9, &MochiInventory_class, event, "privateProperties") && dyn_bool_site(&_dx11, &MochiInventory_class, dyn_get_site(&_dx10, &MochiInventory_class, event, "privateProperties"), "consumable")) {
		if (!(any_to_bool(dyn_index_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx13, &MochiInventory_class, dyn_get_site(&_dx12, &MochiInventory_class, event, "privateProperties"), "tag"))))) {
			dyn_index_set_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx15, &MochiInventory_class, dyn_get_site(&_dx14, &MochiInventory_class, event, "privateProperties"), "tag"), any_num(0));
		}
		dyn_index_set_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx17, &MochiInventory_class, dyn_get_site(&_dx16, &MochiInventory_class, event, "privateProperties"), "tag"), any_add(dyn_index_in(&MochiInventory_class, any_obj(self), dyn_get_site(&_dx17, &MochiInventory_class, dyn_get_site(&_dx16, &MochiInventory_class, event, "privateProperties"), "tag")), any_num((any_to_num(dyn_get_site(&_dx19, &MochiInventory_class, dyn_get_site(&_dx18, &MochiInventory_class, event, "privateProperties"), "inc")) * any_to_num(dyn_get_site(&_dx20, &MochiInventory_class, event, "count"))))));
	}
}

void MochiInventory_itemOwned(MochiInventory *self, Any event)
{
	AS3_SELF(self);
	dyn_index_set_in(&MochiInventory_class, self->_storeSync, dyn_get_site(&_dx23, &MochiInventory_class, event, "id"), any_obj(Dict_of(2, "properties", dyn_get_site(&_dx21, &MochiInventory_class, event, "properties"), "count", dyn_get_site(&_dx22, &MochiInventory_class, event, "count"))));
}

void MochiInventory_getConsumableBag(MochiInventory *self, MochiUserData *userData)
{
	const char *key = NULL;
	Number unsynced = NAN;
	uint32_t _i1;
	As3List *_l1;
	Any _t2;
	const char *_t3;
	MochiDigits *_t4;
	uint32_t _i5;
	As3List *_l5;
	AS3_SELF(self);
	if (AS3_NN(MochiUserData *, userData)->error != NULL) {
		MochiInventory_triggerEvent(MochiInventory_ERROR, any_obj(Dict_of(2, "type", any_str(MochiInventory_IO_ERROR), "error", any_obj(AS3_NN(MochiUserData *, userData)->error))));
		return;
	}
	AS3_STORE_WB_ANY(self->_consumableProperties, any_obj(Dict_new()));
	AS3_STORE_FIELD(As3List *, self, self->_names, List_new());
	if (any_to_bool(AS3_NN(MochiUserData *, userData)->data)) {
		for (_l1 = any_keys(AS3_NN(MochiUserData *, userData)->data), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
			key = any_coerce_str(List_get(_l1, _i1));
			List_push(AS3_NN(As3List *, self->_names), any_str(key));
			_t2 = self->_consumableProperties, _t3 = key, _t4 = MochiDigits_new(any_to_num(dyn_index_in(&MochiInventory_class, AS3_NN(MochiUserData *, userData)->data, any_str(key))), 0), dyn_index_set_in(&MochiInventory_class, _t2, any_str(_t3), any_obj(_t4));
		}
	}
	for (_l5 = any_keys(self->_storeSync), _i5 = 0; _l5 != NULL && _i5 < _l5->length; _i5++) {
		key = any_coerce_str(List_get(_l5, _i5));
		unsynced = any_to_num(dyn_get_site(&_dx24, &MochiInventory_class, dyn_index_in(&MochiInventory_class, self->_storeSync, any_str(key)), "count"));
		if (any_to_bool(dyn_index_in(&MochiInventory_class, self->_consumableProperties, any_str(AS3_CAT(key, MochiInventory_KEY_SALT))))) {
			unsynced -= any_to_num(dyn_get_site(&_dx25, &MochiInventory_class, dyn_index_in(&MochiInventory_class, self->_consumableProperties, any_str(AS3_CAT(key, MochiInventory_KEY_SALT))), "value"));
		}
		if (unsynced == 0) {
			continue;
		}
		MochiInventory_newItems((MochiInventory *)self, any_obj(Dict_of(3, "id", any_str(key), "count", any_num(unsynced), "properties", dyn_get_site(&_dx26, &MochiInventory_class, dyn_index_in(&MochiInventory_class, self->_storeSync, any_str(key)), "properties"))));
	}
	MochiInventory_triggerEvent(MochiInventory_READY, any_obj(Dict_new()));
}

void MochiInventory_putConsumableBag(MochiInventory *self, MochiUserData *userData)
{
	AS3_SELF(self);
	self->_syncPending = false;
	if (AS3_NN(MochiUserData *, userData)->error != NULL) {
		MochiInventory_triggerEvent(MochiInventory_ERROR, any_obj(Dict_of(2, "type", any_str(MochiInventory_IO_ERROR), "error", any_obj(AS3_NN(MochiUserData *, userData)->error))));
		self->_outstandingID = (-1);
	}
	MochiInventory_triggerEvent(MochiInventory_WRITTEN, any_obj(Dict_new()));
}

void MochiInventory_sync(MochiInventory *self, Event *e)
{
	Any output = ANY_NULL;
	const char *key = NULL;
	uint32_t _i1;
	As3List *_l1;
	Any _t2;
	const char *_t3;
	Number _t4;
	AS3_SELF(self);
	if (self->_syncPending || (self->_syncID == self->_outstandingID)) {
		return;
	}
	self->_outstandingID = self->_syncID;
	/* Push consumables through to the server */
	output = any_obj(Dict_new());
	for (_l1 = any_keys(self->_consumableProperties), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		key = any_coerce_str(List_get(_l1, _i1));
		_t2 = output, _t3 = key, _t4 = MochiDigits_get_value(((MochiDigits *)any_cast(dyn_index_in(&MochiInventory_class, self->_consumableProperties, any_str(key)), &MochiDigits_class))), dyn_index_set_in(&MochiInventory_class, _t2, any_str(_t3), any_num(_t4));
	}
	(MochiUserData_inited ? (void)0 : MochiUserData_static_init()), MochiUserData_put(MochiInventory_CONSUMER_KEY, output, any_fn(self, (void *)MochiInventory_putConsumableBag));
	self->_syncPending = true;
}

Any MochiInventory_getProperty(MochiInventory *self, Any name)
{
	AS3_SELF(self);
	if (any_is_null(self->_consumableProperties)) {
		MochiInventory_triggerEvent(MochiInventory_ERROR, any_obj(Dict_of(1, "type", any_str(MochiInventory_NOT_READY))));
		return any_num((-1));
	}
	if (any_to_bool(dyn_index_in(&MochiInventory_class, self->_consumableProperties, name))) {
		return any_num(MochiDigits_get_value(((MochiDigits *)any_cast(dyn_index_in(&MochiInventory_class, self->_consumableProperties, name), &MochiDigits_class))));
	} else {
		return ANY_UNDEF;
	}
	return ANY_UNDEF;
}

bool MochiInventory_deleteProperty(MochiInventory *self, Any name)
{
	AS3_SELF(self);
	if (!(any_to_bool(dyn_index_in(&MochiInventory_class, self->_consumableProperties, name)))) {
		return false;
	}
	List_spliceDrop(AS3_NN(As3List *, self->_names), List_indexOf(AS3_NN(As3List *, self->_names), name), 1, NULL);
	dyn_delete(self->_consumableProperties, name);
	return true;
	return false;
}

bool MochiInventory_hasProperty(MochiInventory *self, Any name)
{
	AS3_SELF(self);
	if (any_is_null(self->_consumableProperties)) {
		MochiInventory_triggerEvent(MochiInventory_ERROR, any_obj(Dict_of(1, "type", any_str(MochiInventory_NOT_READY))));
		return false;
	}
	if (any_eq(dyn_index_in(&MochiInventory_class, self->_consumableProperties, name), ANY_UNDEF)) {
		return false;
	}
	return true;
	return false;
}

void MochiInventory_setProperty(MochiInventory *self, Any name, Any value)
{
	MochiDigits *d = NULL;
	Any _t1;
	Any _t2;
	MochiDigits *_t3;
	AS3_SELF(self);
	if (any_is_null(self->_consumableProperties)) {
		MochiInventory_triggerEvent(MochiInventory_ERROR, any_obj(Dict_of(1, "type", any_str(MochiInventory_NOT_READY))));
		return;
	}
	if (!(any_is_num(value))) {
		MochiInventory_triggerEvent(MochiInventory_ERROR, any_obj(Dict_of(3, "type", any_str(MochiInventory_VALUE_ERROR), "error", any_str("Invalid type"), "arg", value)));
		return;
	}
	if (any_to_bool(dyn_index_in(&MochiInventory_class, self->_consumableProperties, name))) {
		d = ((MochiDigits *)any_cast(dyn_index_in(&MochiInventory_class, self->_consumableProperties, name), &MochiDigits_class));
		if (any_eq(any_num(MochiDigits_get_value(d)), value)) {
			return;
		}
		MochiDigits_set_value(d, any_to_num(value));
	} else {
		List_push(AS3_NN(As3List *, self->_names), name);
		_t1 = self->_consumableProperties, _t2 = name, _t3 = MochiDigits_new(any_to_num(value), 0), dyn_index_set_in(&MochiInventory_class, _t1, _t2, any_obj(_t3));
	}
	self->_syncID++;
}

int32_t MochiInventory_nextNameIndex(MochiInventory *self, int32_t index_)
{
	AS3_SELF(self);
	return AS3_INT(((((int64_t)index_ >= (int64_t)(List_length(AS3_NN(As3List *, self->_names))))) ? 0 : (Number)((((int64_t)index_ + 1)))));
	return 0;
}

const char *MochiInventory_nextName(MochiInventory *self, int32_t index_)
{
	AS3_SELF(self);
	return any_coerce_str(List_getN(self->_names, (Number)(((int64_t)index_ - 1))));
	return NULL;
}

bool MochiInventory_inited;
void MochiInventory_static_init(void)
{
	if (MochiInventory_inited)
		return;
	MochiInventory_inited = true;
	MochiInventory__dispatcher = MochiEventDispatcher_new();
}
