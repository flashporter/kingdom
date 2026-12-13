/* mochi/as3/MochiCoins.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */

typedef struct MochiCoins_$static_static_env MochiCoins_$static_static_env;
struct MochiCoins_$static_static_env {
	void *up;
};
static void MochiCoins_fn1(MochiCoins_$static_static_env *_penv, Any args);
static Any MochiCoins_fn1_thunk(void *_penv, int argc, const Any *argv);
static void MochiCoins_fn2(MochiCoins_$static_static_env *_penv, Any args);
static Any MochiCoins_fn2_thunk(void *_penv, int argc, const Any *argv);

const char *MochiCoins_STORE_SHOW = "StoreShow";
const char *MochiCoins_STORE_HIDE = "StoreHide";
const char *MochiCoins_ITEM_OWNED = "ItemOwned";
const char *MochiCoins_ITEM_NEW = "ItemNew";
const char *MochiCoins_STORE_ITEMS = "StoreItems";
const char *MochiCoins_ERROR = "Error";
const char *MochiCoins_IO_ERROR = "IOError";
const char *MochiCoins_NO_USER = "NoUser";
MochiInventory *MochiCoins__inventory;
MochiEventDispatcher *MochiCoins__dispatcher;

const As3Class MochiCoins_class = {
	"MochiCoins", NULL, (void *(*)(void))MochiCoins_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

MochiCoins *MochiCoins_new(void)
{
	if (!MochiCoins_inited)
		MochiCoins_static_init();
	MochiCoins *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiCoins_class;
	MochiCoins_ctor(self);
	return self;
}

void MochiCoins_ctor(MochiCoins *self)
{
}

MochiInventory *MochiCoins_get_inventory(void)
{
	return MochiCoins__inventory;
	return NULL;
}

const char *MochiCoins_getVersion(void)
{
	return ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_getVersion());
	return NULL;
}

/**
 * Method: showStore
 * Displays the MochiGames Store.
 * @param   options object containing variables representing the changeable parameters <see: GUI Options>
 */
void MochiCoins_showStore(Any options)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("coins_showStore", any_obj(Dict_of(1, "options", options)), any_obj(NULL), any_obj(NULL));
}

/**
 * Method: showItem
 * Displays the MochiGames with one item.
 * @param   options object containing variables representing the changeable parameters <see: GUI Options>
 */
void MochiCoins_showItem(Any options)
{
	if ((!(any_to_bool(options))) || (!as3_streq(any_typeof((dyn_get_site(&_dx1, &MochiCoins_class, options, "item"))), "string"))) {
		As3_traceOn ? as3_trace("ERROR: showItem call must pass an Object with an item key") : (void)0;
		return;
	}
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("coins_showItem", any_obj(Dict_of(1, "options", options)), any_obj(NULL), any_obj(NULL));
}

/**
 * Method: showVideo
 * Displays the demonstration video for an item
 * @param   options object containing variables representing the changeable parameters <see: GUI Options>
 */
void MochiCoins_showVideo(Any options)
{
	if ((!(any_to_bool(options))) || (!as3_streq(any_typeof((dyn_get_site(&_dx2, &MochiCoins_class, options, "item"))), "string"))) {
		As3_traceOn ? as3_trace("ERROR: showVideo call must pass an Object with an item key") : (void)0;
		return;
	}
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("coins_showVideo", any_obj(Dict_of(1, "options", options)), any_obj(NULL), any_obj(NULL));
}

/**
 * Method: getStoreItems
 * Calls STORE_ITEMS event, passing an object with all store items, keyed by itemID
 * { ab473e7f87129ecb: { name: "Super Cannon", desc: "A Super Cannon", imgURL: "http://..", cost: 150, maxNum: 1, tags:{ levels: "level-1" } } }
 */
void MochiCoins_getStoreItems(void)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("coins_getStoreItems", any_obj(NULL), any_obj(NULL), any_obj(NULL));
}

/**
 * Method: requestFunding
 * Offers the user (asking they login first) if they wish to fund their account
 */
void MochiCoins_requestFunding(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_requestFunding", properties, any_obj(NULL), any_obj(NULL));
}

/* --- Callback system ---------- */
void MochiCoins_addEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_addEventListener((MochiEventDispatcher *)MochiCoins__dispatcher, eventType, delegate);
}

void MochiCoins_triggerEvent(const char *eventType, Any args)
{
	MochiEventDispatcher_triggerEvent((MochiEventDispatcher *)MochiCoins__dispatcher, eventType, args);
}

void MochiCoins_removeEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_removeEventListener((MochiEventDispatcher *)MochiCoins__dispatcher, eventType, delegate);
}

bool MochiCoins_inited;
/* the statements written in the class body (outside any function) */
static void MochiCoins_static_block(void)
{
	MochiCoins_$static_static_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	MochiCoins_addEventListener((*((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), &MochiSocial_LOGGED_IN)), any_fn4(_env, (void *)MochiCoins_fn1, MochiCoins_fn1_thunk, 1));
	MochiCoins_addEventListener((*((MochiSocial_inited ? (void)0 : MochiSocial_static_init()), &MochiSocial_LOGGED_OUT)), any_fn4(_env, (void *)MochiCoins_fn2, MochiCoins_fn2_thunk, 1));
}

void MochiCoins_static_init(void)
{
	if (MochiCoins_inited)
		return;
	MochiCoins_inited = true;
	MochiCoins__dispatcher = MochiEventDispatcher_new();
	MochiCoins_static_block();
}

static void MochiCoins_fn1(MochiCoins_$static_static_env *_penv, Any args)
{
	(void)_penv;
	MochiCoins__inventory = MochiInventory_new();
}

static Any MochiCoins_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiCoins_fn1(_penv, (argc > 0 ? argv[0] : ANY_UNDEF));
	return ANY_UNDEF;
}

static void MochiCoins_fn2(MochiCoins_$static_static_env *_penv, Any args)
{
	(void)_penv;
	MochiCoins__inventory = NULL;
}

static Any MochiCoins_fn2_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiCoins_fn2(_penv, (argc > 0 ? argv[0] : ANY_UNDEF));
	return ANY_UNDEF;
}

