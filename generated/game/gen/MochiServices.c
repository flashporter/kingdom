/* mochi/as3/MochiServices.as (translated by as2c: do not edit, fix the tool) */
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
static As3DynSite _dx27; /* a dynamic access's site */
static As3DynSite _dx28; /* a dynamic access's site */
static As3DynSite _dx29; /* a dynamic access's site */
static As3DynSite _dx30; /* a dynamic access's site */
static As3DynSite _dx31; /* a dynamic access's site */
static As3DynSite _dx32; /* a dynamic access's site */
static As3DynSite _dx33; /* a dynamic access's site */
static As3DynSite _dx34; /* a dynamic access's site */
static As3DynSite _dx35; /* a dynamic access's site */
static As3DynSite _dx36; /* a dynamic access's site */
static As3DynSite _dx37; /* a dynamic access's site */
static As3DynSite _dx38; /* a dynamic access's site */
static As3DynSite _dx39; /* a dynamic access's site */
static As3DynSite _dx40; /* a dynamic access's site */
static As3DynSite _dx41; /* a dynamic access's site */
static As3DynSite _dx42; /* a dynamic access's site */
static As3DynSite _dx43; /* a dynamic access's site */
static As3DynSite _dx44; /* a dynamic access's site */
static As3DynSite _dx45; /* a dynamic access's site */
static As3DynSite _dx46; /* a dynamic access's site */
static As3DynSite _dx47; /* a dynamic access's site */
static As3DynSite _dx48; /* a dynamic access's site */
static As3DynSite _dx49; /* a dynamic access's site */
static As3DynSite _dx50; /* a dynamic access's site */
static As3DynSite _dx51; /* a dynamic access's site */
static As3DynSite _dx52; /* a dynamic access's site */
static As3DynSite _dx53; /* a dynamic access's site */
static As3DynSite _dx54; /* a dynamic access's site */
static As3DynSite _dx55; /* a dynamic access's site */
static As3DynSite _dx56; /* a dynamic access's site */
static As3DynSite _dx57; /* a dynamic access's site */
static As3DynSite _dx58; /* a dynamic access's site */
static As3DynSite _dx59; /* a dynamic access's site */
static As3DynSite _dx60; /* a dynamic access's site */
static As3DynSite _dx61; /* a dynamic access's site */
static As3DynSite _dx62; /* a dynamic access's site */
static As3DynSite _dx63; /* a dynamic access's site */
static As3DynSite _dx64; /* a dynamic access's site */
static As3DynSite _dx65; /* a dynamic access's site */
static As3DynSite _dx66; /* a dynamic access's site */
static As3DynSite _dx67; /* a dynamic access's site */
static As3DynSite _dx68; /* a dynamic access's site */
static As3DynSite _dx69; /* a dynamic access's site */
static As3DynSite _dx70; /* a dynamic access's site */
static As3DynSite _dx71; /* a dynamic access's site */
static As3DynSite _dx72; /* a dynamic access's site */
static As3DynSite _dx73; /* a dynamic access's site */
static As3DynSite _dx74; /* a dynamic access's site */
static As3DynSite _dx75; /* a dynamic access's site */
static As3DynSite _dx76; /* a dynamic access's site */
static As3DynSite _dx77; /* a dynamic access's site */
static As3DynSite _dx78; /* a dynamic access's site */
static As3DynSite _dx79; /* a dynamic access's site */
static As3DynSite _dx80; /* a dynamic access's site */
static As3DynSite _dx81; /* a dynamic access's site */
static As3DynSite _dx82; /* a dynamic access's site */
static As3DynSite _dx83; /* a dynamic access's site */
static As3DynSite _dx84; /* a dynamic access's site */
static As3DynSite _dx85; /* a dynamic access's site */
static As3DynSite _dx86; /* a dynamic access's site */

typedef struct MochiServices_connect_env MochiServices_connect_env;
struct MochiServices_connect_env {
	void *up;
};
static void MochiServices_fn1(MochiServices_connect_env *_penv, const char *errorCode);
static Any MochiServices_fn1_thunk(void *_penv, int argc, const Any *argv);
typedef struct MochiServices_listen_env MochiServices_listen_env;
struct MochiServices_listen_env {
	void *up;
};
static void MochiServices_fn2(MochiServices_listen_env *_penv, Any args);
static Any MochiServices_fn2_thunk(void *_penv, int argc, const Any *argv);
typedef struct MochiServices_initComChannels_env MochiServices_initComChannels_env;
struct MochiServices_initComChannels_env {
	void *up;
};
static void MochiServices_fn3(MochiServices_initComChannels_env *_penv);
static Any MochiServices_fn3_thunk(void *_penv, int argc, const Any *argv);
typedef struct MochiServices_addLinkEvent_env MochiServices_addLinkEvent_env;
struct MochiServices_addLinkEvent_env {
	void *up;
	const char *burl;
	DisplayObjectContainer *btn;
	Any onClick;
	DisplayObject *avm1Click;
	Any setURL;
};
static void MochiServices_fn4(MochiServices_addLinkEvent_env *_penv, const char *url);
static Any MochiServices_fn4_thunk(void *_penv, int argc, const Any *argv);
static void MochiServices_fn5(MochiServices_addLinkEvent_env *_penv, Any ev);
static Any MochiServices_fn5_thunk(void *_penv, int argc, const Any *argv);
static void MochiServices_fn6(MochiServices_addLinkEvent_env *_penv, Any ev);
static Any MochiServices_fn6_thunk(void *_penv, int argc, const Any *argv);
static const Number _table4[416] = {
	150, 21, 0, 7, 1, 0, 0, 0, 0, 98, 116, 110, 0, 7, 2, 0,
	0, 0, 0, 116, 104, 105, 115, 0, 28, 150, 22, 0, 0, 99, 114, 101,
	97, 116, 101, 69, 109, 112, 116, 121, 77, 111, 118, 105, 101, 67, 108, 105,
	112, 0, 82, 135, 1, 0, 0, 23, 150, 13, 0, 4, 0, 0, 111, 110,
	82, 101, 108, 101, 97, 115, 101, 0, 142, 8, 0, 0, 0, 0, 2, 42,
	0, 114, 0, 150, 17, 0, 0, 32, 0, 7, 1, 0, 0, 0, 8, 0,
	0, 115, 112, 108, 105, 116, 0, 82, 135, 1, 0, 1, 23, 150, 7, 0,
	4, 1, 7, 0, 0, 0, 0, 78, 150, 8, 0, 0, 95, 98, 108, 97,
	110, 107, 0, 154, 1, 0, 0, 150, 7, 0, 0, 99, 108, 105, 99, 107,
	0, 150, 7, 0, 4, 1, 7, 1, 0, 0, 0, 78, 150, 27, 0, 7,
	2, 0, 0, 0, 7, 0, 0, 0, 0, 0, 76, 111, 99, 97, 108, 67,
	111, 110, 110, 101, 99, 116, 105, 111, 110, 0, 64, 150, 6, 0, 0, 115,
	101, 110, 100, 0, 82, 79, 150, 15, 0, 4, 0, 0, 95, 97, 108, 112,
	104, 97, 0, 7, 0, 0, 0, 0, 79, 150, 23, 0, 7, 255, 0, 255,
	0, 7, 1, 0, 0, 0, 4, 0, 0, 98, 101, 103, 105, 110, 70, 105,
	108, 108, 0, 82, 23, 150, 25, 0, 7, 0, 0, 0, 0, 7, 0, 0,
	0, 0, 7, 2, 0, 0, 0, 4, 0, 0, 109, 111, 118, 101, 84, 111,
	0, 82, 23, 150, 25, 0, 7, 100, 0, 0, 0, 7, 0, 0, 0, 0,
	7, 2, 0, 0, 0, 4, 0, 0, 108, 105, 110, 101, 84, 111, 0, 82,
	23, 150, 25, 0, 7, 100, 0, 0, 0, 7, 100, 0, 0, 0, 7, 2,
	0, 0, 0, 4, 0, 0, 108, 105, 110, 101, 84, 111, 0, 82, 23, 150,
	25, 0, 7, 0, 0, 0, 0, 7, 100, 0, 0, 0, 7, 2, 0, 0,
	0, 4, 0, 0, 108, 105, 110, 101, 84, 111, 0, 82, 23, 150, 25, 0,
	7, 0, 0, 0, 0, 7, 0, 0, 0, 0, 7, 2, 0, 0, 0, 4,
	0, 0, 108, 105, 110, 101, 84, 111, 0, 82, 23, 150, 16, 0, 7, 0,
	0, 0, 0, 4, 0, 0, 101, 110, 100, 70, 105, 108, 108, 0, 82, 23,
};

const char *MochiServices_CONNECTED = "onConnected";
const char *MochiServices__id;
Any MochiServices__container = {.tag = ANY_T_NULL};
MovieClip *MochiServices__clip;
Loader *MochiServices__loader;
Timer *MochiServices__timer;
Any MochiServices__preserved = {.tag = ANY_T_NULL};
const char *MochiServices__servURL = "http://www.mochiads.com/static/lib/services/";
const char *MochiServices__services = "services.swf";
const char *MochiServices__mochiLC = "MochiLC.swf";
const char *MochiServices__swfVersion;
const char *MochiServices__listenChannelName = "__ms_";
LocalConnection *MochiServices__sendChannel;
const char *MochiServices__sendChannelName;
bool MochiServices__connecting = false;
bool MochiServices__connected = false;
bool MochiServices_netup = true;
bool MochiServices_netupAttempted = false;
Any MochiServices_onError = {.tag = ANY_T_NULL};
bool MochiServices_widget = false;
MovieClip *MochiServices__mochiLocalConnection;
As3List *MochiServices__queue;
Number MochiServices__nextCallbackID = NAN;
Any MochiServices__callbacks = {.tag = ANY_T_NULL};
MochiEventDispatcher *MochiServices__dispatcher;

const As3Class MochiServices_class = {
	"MochiServices", NULL, (void *(*)(void))MochiServices_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

MochiServices *MochiServices_new(void)
{
	if (!MochiServices_inited)
		MochiServices_static_init();
	MochiServices *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiServices_class;
	MochiServices_ctor(self);
	return self;
}

void MochiServices_ctor(MochiServices *self)
{
}

const char *MochiServices_get_id(void)
{
	return MochiServices__id;
	return NULL;
}

Any MochiServices_get_clip(void)
{
	return MochiServices__container;
	return ANY_NULL;
}

Any MochiServices_get_childClip(void)
{
	return any_obj(MochiServices__clip);
	return ANY_NULL;
}

const char *MochiServices_getVersion(void)
{
	return "4.1.2 as3";
	return NULL;
}

const char *MochiServices_allowDomains(const char *server)
{
	const char *hostname = NULL;
	if (!as3_streq(Security_sandboxType, "application")) {
		Security_allowDomain(LIST(any_str("*")));
		Security_allowInsecureDomain(LIST(any_str("*")));
	}
	if (as3_str_indexOf(AS3_NN(const char *, server), "http://", 0) != (-1)) {
		hostname = any_coerce_str(dyn_index_in(&MochiServices_class, dyn_callv_site(&_dx1, &MochiServices_class, List_get(as3_str_split(AS3_NN(const char *, server), "/", 0x7fffffff), 2), "split", 1, (Any[]){any_str(":")}), any_num(0)));
		if (!as3_streq(Security_sandboxType, "application")) {
			Security_allowDomain(LIST(any_str(hostname)));
			Security_allowInsecureDomain(LIST(any_str(hostname)));
		}
	}
	return hostname;
	return NULL;
}

bool MochiServices_isNetworkAvailable(void)
{
	return !as3_streq(Security_sandboxType, "localWithFile");
	return false;
}

void MochiServices_set_comChannelName(const char *val)
{
	if (val != NULL) {
		if (as3_strlen(AS3_NN(const char *, val)) > 3) {
			MochiServices__sendChannelName = AS3_CAT(val, "_fromgame");
			MochiServices_initComChannels();
		}
	}
}

bool MochiServices_get_connected(void)
{
	return MochiServices__connected;
	return false;
}

void MochiServices_warnID(const char *bid, bool leaderboard)
{
	Number i = NAN;
	int _s1;
	const char *_t2;
	bid = as3_str_toLowerCase(AS3_NN(const char *, bid));
	if (as3_strlen(AS3_NN(const char *, bid)) != 16) {
		As3_traceOn ? as3_trace(AS3_CAT("WARNING: ", ((leaderboard ? "board" : "game")), " ID is not the appropriate length")) : (void)0;
		return;
	} else if (as3_streq(bid, "1e113c7239048b3f")) {
		if (leaderboard) {
			As3_traceOn ? as3_trace("WARNING: Using testing board ID") : (void)0;
		} else {
			As3_traceOn ? as3_trace("WARNING: Using testing board ID as game ID") : (void)0;
		}
		return;
	} else if (as3_streq(bid, "84993a1de4031cd8")) {
		if (leaderboard) {
			As3_traceOn ? as3_trace("WARNING: Using testing game ID as board ID") : (void)0;
		} else {
			As3_traceOn ? as3_trace("WARNING: Using testing game ID") : (void)0;
		}
		return;
	}
	for (i = 0; i < as3_strlen(AS3_NN(const char *, bid)); i++) {
		_t2 = as3_str_charAt(AS3_NN(const char *, bid), i);
		_s1 = as3_streq(_t2, "0") ? 0 : as3_streq(_t2, "1") ? 1 : as3_streq(_t2, "2") ? 2 : as3_streq(_t2, "3") ? 3 : as3_streq(_t2, "4") ? 4 : as3_streq(_t2, "5") ? 5 : as3_streq(_t2, "6") ? 6 : as3_streq(_t2, "7") ? 7 : as3_streq(_t2, "8") ? 8 : as3_streq(_t2, "9") ? 9 : as3_streq(_t2, "a") ? 10 : as3_streq(_t2, "b") ? 11 : as3_streq(_t2, "c") ? 12 : as3_streq(_t2, "d") ? 13 : as3_streq(_t2, "e") ? 14 : as3_streq(_t2, "f") ? 15 : 16;
		switch (_s1) {
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			continue;
		case 16:
			As3_traceOn ? as3_trace(AS3_CAT("WARNING: Board ID contains illegal characters: ", bid)) : (void)0;
			return;
			;
		}
	}
}

/**
 * Method: connect
 * Connects your game to the MochiServices API
 * @param    id the MochiAds ID of your game
 * @param    clip the MovieClip in which to load the API (optional for all but AS3, defaults to _root)
 * @param    onError a function to call upon connection or IO error
 */
void MochiServices_connect(const char *id, Any clip, Any onError)
{
	MochiServices_connect_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	MochiServices_warnID(id, false);
	if (!any_is_null(onError)) {
		MochiServices_onError = onError;
	} else if (any_is_null(MochiServices_onError)) {
		MochiServices_onError = any_fn4(_env, (void *)MochiServices_fn1, MochiServices_fn1_thunk, 1);
	}
	if (as3_is(any_to_inst(clip), &DisplayObject_class)) {
		if (any_is_null(dyn_get_site(&_dx2, &MochiServices_class, clip, "stage"))) {
			As3_traceOn ? as3_trace("MochiServices connect requires the containing clip be attached to the stage") : (void)0;
		}
		if (!MochiServices__connected && (MochiServices__clip == NULL)) {
			As3_traceOn ? as3_trace("MochiServices Connecting...") : (void)0;
			MochiServices__connecting = true;
			MochiServices_init(id, clip);
		}
	} else {
		As3_traceOn ? as3_trace("Error, MochiServices requires a Sprite, Movieclip or instance of the stage.") : (void)0;
	}
}

void MochiServices_disconnect(void)
{
	if (MochiServices__connected || MochiServices__connecting) {
		if (MochiServices__clip != NULL) {
			if (DisplayObject_get_parent((DisplayObject *)MochiServices__clip) != NULL) {
				if (as3_is((void *)DisplayObject_get_parent((DisplayObject *)MochiServices__clip), &Sprite_class)) {
					DisplayObjectContainer_removeChild((DisplayObjectContainer *)((Sprite *)as3_cast((void *)(DisplayObject_get_parent((DisplayObject *)MochiServices__clip)), &Sprite_class)), (DisplayObject *)MochiServices__clip);
					MochiServices__clip = NULL;
				}
			}
		}
		MochiServices__connecting = (MochiServices__connected = false);
		MochiServices_flush(true);
		{
			As3Try _try1;
			bool _try1_pass = false;
			as3_try_enter(&_try1);
			if (setjmp(_try1.jb) == 0) {
				dyn_callv_site(&_dx3, &MochiServices_class, any_obj(MochiServices__mochiLocalConnection), "close", 0, NULL);
				as3_try_leave();
			}
			else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
				Error *error = AS3_ANY_TO(Error *, _try1.error, &Error_class);
				(void)error;
			}
			else
				_try1_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try1_pass)
				as3_throw(_try1.error);
		}
	}
	if (MochiServices__timer != NULL) {
		{
			As3Try _try2;
			bool _try2_pass = false;
			as3_try_enter(&_try2);
			if (setjmp(_try2.jb) == 0) {
				Timer_stop((Timer *)MochiServices__timer);
				V_EventDispatcher_removeEventListener(MochiServices__timer, TimerEvent_TIMER, any_fn(NULL, (void *)MochiServices_connectWait), false);
				MochiServices__timer = NULL;
				as3_try_leave();
			}
			else if (as3_is(any_to_inst(_try2.error), &Error_class)) {
				Error *error = AS3_ANY_TO(Error *, _try2.error, &Error_class);
				(void)error;
			}
			else
				_try2_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try2_pass)
				as3_throw(_try2.error);
		}
	}
}

void MochiServices_stayOnTop(void)
{
	dyn_callv_site(&_dx4, &MochiServices_class, MochiServices__container, "addEventListener", 5, (Any[]){any_str(Event_ENTER_FRAME), any_fn(NULL, (void *)MochiServices_bringToTop), any_bool(false), any_num(0), any_bool(true)});
	if (MochiServices__clip != NULL) {
		AS3_NN(MovieClip *, MochiServices__clip)->visible = true;
	}
}

void MochiServices_doClose(void)
{
	dyn_callv_site(&_dx5, &MochiServices_class, MochiServices__container, "removeEventListener", 2, (Any[]){any_str(Event_ENTER_FRAME), any_fn(NULL, (void *)MochiServices_bringToTop)});
}

void MochiServices_bringToTop(Event *volatile e)
{
	if (!any_is_null(MochiServices_get_clip()) && !any_is_null(MochiServices_get_childClip())) {
		{
			As3Try _try1;
			bool _try1_pass = false;
			as3_try_enter(&_try1);
			if (setjmp(_try1.jb) == 0) {
				if (any_to_num(dyn_get_site(&_dx6, &MochiServices_class, MochiServices_get_clip(), "numChildren")) > 1) {
					dyn_callv_site(&_dx7, &MochiServices_class, MochiServices_get_clip(), "setChildIndex", 2, (Any[]){MochiServices_get_childClip(), any_num((any_to_num(dyn_get_site(&_dx8, &MochiServices_class, MochiServices_get_clip(), "numChildren")) - 1))});
				}
				as3_try_leave();
			}
			else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
				Error *errorObject = AS3_ANY_TO(Error *, _try1.error, &Error_class);
				(void)errorObject;
				As3_traceOn ? as3_trace("Warning: Depth sort error.") : (void)0;
				dyn_callv_site(&_dx9, &MochiServices_class, MochiServices__container, "removeEventListener", 2, (Any[]){any_str(Event_ENTER_FRAME), any_fn(NULL, (void *)MochiServices_bringToTop)});
			}
			else
				_try1_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try1_pass)
				as3_throw(_try1.error);
		}
	}
}

void MochiServices_init(const char *id, Any clip)
{
	MochiServices__id = id;
	if (!any_is_null(clip)) {
		MochiServices__container = clip;
		MochiServices_loadCommunicator(id, MochiServices__container);
	}
}

void MochiServices_setContainer(Any container, bool doAdd)
{
	if (DisplayObject_get_parent((DisplayObject *)MochiServices__clip) != NULL) {
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)(DisplayObject_get_parent((DisplayObject *)MochiServices__clip)), (DisplayObject *)MochiServices__clip);
	}
	if (!any_is_null(container)) {
		if (as3_is(any_to_inst(container), &DisplayObjectContainer_class)) {
			MochiServices__container = container;
		}
	}
	if (doAdd) {
		if (as3_is(any_to_inst(MochiServices__container), &DisplayObjectContainer_class)) {
			DisplayObjectContainer_addChild((DisplayObjectContainer *)((DisplayObjectContainer *)any_cast(MochiServices__container, &DisplayObjectContainer_class)), (DisplayObject *)MochiServices__clip);
		}
	}
}

MovieClip *MochiServices_loadCommunicator(const char *id, Any clip)
{
	const char *servicesURL = NULL;
	URLRequest *req = NULL;
	URLVariables *vars = NULL;
	URLVariables *_t1;
	if (MochiServices__clip != NULL) {
		return MochiServices__clip;
	}
	if (!(MochiServices_isNetworkAvailable())) {
		any_callv(MochiServices_onError, 1, (Any[]){any_str("NotConnected")});
		return NULL;
	}
	if (dyn_bool_site(&_dx10, &MochiServices_class, MochiServices_urlOptions(clip), "servURL")) {
		MochiServices__servURL = any_coerce_str(dyn_get_site(&_dx11, &MochiServices_class, MochiServices_urlOptions(clip), "servURL"));
	}
	servicesURL = AS3_CAT(MochiServices__servURL, MochiServices__services);
	if (dyn_bool_site(&_dx12, &MochiServices_class, MochiServices_urlOptions(clip), "servicesURL")) {
		servicesURL = any_coerce_str(dyn_get_site(&_dx13, &MochiServices_class, MochiServices_urlOptions(clip), "servicesURL"));
	}
	MochiServices__listenChannelName = AS3_CAT(MochiServices__listenChannelName, AS3_CAT(as3_num_str(as3_floor(Date_get_time((Date_new(any_obj(NULL), NAN, 1, 0, 0, 0, 0))))), "_", as3_num_str(as3_floor((Math_random() * 99999)))));
	MochiServices_allowDomains(servicesURL);
	MochiServices__clip = MovieClip_new();
	MochiServices_loadLCBridge(any_obj(MochiServices__clip));
	/* load services swf into container */
	MochiServices__loader = Loader_new();
	V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(MochiServices__loader), Event_COMPLETE, any_fn(NULL, (void *)MochiServices_detach), false, 0, false);
	V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(MochiServices__loader), IOErrorEvent_IO_ERROR, any_fn(NULL, (void *)MochiServices_detach), false, 0, false);
	V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(MochiServices__loader), IOErrorEvent_IO_ERROR, any_fn(NULL, (void *)MochiServices_loadError), false, 0, false);
	req = URLRequest_new(servicesURL);
	vars = URLVariables_new(NULL);
	/* variables for services.swf */
	dyn_set_site(&_dx14, &MochiServices_class, any_obj(vars), "listenLC", any_str(MochiServices__listenChannelName));
	dyn_set_site(&_dx18, &MochiServices_class, any_obj(vars), "mochiad_options", dyn_get_site(&_dx17, &MochiServices_class, dyn_get_site(&_dx16, &MochiServices_class, dyn_get_site(&_dx15, &MochiServices_class, clip, "loaderInfo"), "parameters"), "mochiad_options"));
	_t1 = vars, dyn_set_site(&_dx19, &MochiServices_class, any_obj(_t1), "api_version", any_str(MochiServices_getVersion()));
	if (MochiServices_widget) {
		dyn_set_site(&_dx20, &MochiServices_class, any_obj(vars), "widget", any_bool(true));
	}
	AS3_STORE_WB_ANY(AS3_NN(URLRequest *, req)->data, any_obj(vars));
	Loader_load((Loader *)MochiServices__loader, req, any_obj(NULL));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)MochiServices__clip, (DisplayObject *)MochiServices__loader);
	/* init send channel */
	MochiServices__sendChannel = LocalConnection_new();
	MochiServices__queue = List_new();
	MochiServices__nextCallbackID = 0;
	MochiServices__callbacks = any_obj(Dict_new());
	MochiServices__timer = Timer_new(10000, 1);
	V_EventDispatcher_addEventListener(MochiServices__timer, TimerEvent_TIMER, any_fn(NULL, (void *)MochiServices_connectWait), false, 0, false);
	Timer_start((Timer *)MochiServices__timer);
	return MochiServices__clip;
	return NULL;
}

void MochiServices_detach(Event *event)
{
	LoaderInfo *loader = NULL;
	/* Remove event listeners for this Loader */
	loader = ((LoaderInfo *)any_cast(AS3_NN(Event *, event)->target, &LoaderInfo_class));
	V_EventDispatcher_removeEventListener(loader, Event_COMPLETE, any_fn(NULL, (void *)MochiServices_detach), false);
	V_EventDispatcher_removeEventListener(loader, IOErrorEvent_IO_ERROR, any_fn(NULL, (void *)MochiServices_detach), false);
	V_EventDispatcher_removeEventListener(loader, Event_COMPLETE, any_fn(NULL, (void *)MochiServices_loadLCBridgeComplete), false);
	V_EventDispatcher_removeEventListener(loader, IOErrorEvent_IO_ERROR, any_fn(NULL, (void *)MochiServices_loadError), false);
}

void MochiServices_loadLCBridge(Any clip)
{
	Loader *loader = NULL;
	const char *mochiLCURL = NULL;
	URLRequest *req = NULL;
	loader = Loader_new();
	mochiLCURL = AS3_CAT(MochiServices__servURL, MochiServices__mochiLC);
	req = URLRequest_new(mochiLCURL);
	V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(loader), Event_COMPLETE, any_fn(NULL, (void *)MochiServices_detach), false, 0, false);
	V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(loader), IOErrorEvent_IO_ERROR, any_fn(NULL, (void *)MochiServices_detach), false, 0, false);
	V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(loader), Event_COMPLETE, any_fn(NULL, (void *)MochiServices_loadLCBridgeComplete), false, 0, false);
	V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(loader), IOErrorEvent_IO_ERROR, any_fn(NULL, (void *)MochiServices_loadError), false, 0, false);
	Loader_load((Loader *)loader, req, any_obj(NULL));
	dyn_callv_site(&_dx21, &MochiServices_class, clip, "addChild", 1, (Any[]){any_obj(loader)});
}

void MochiServices_loadLCBridgeComplete(Event *e)
{
	Loader *loader = NULL;
	loader = AS3_ANY_TO(Loader *, AS3_NN(LoaderInfo *, ((LoaderInfo *)any_cast(AS3_NN(Event *, e)->target, &LoaderInfo_class)))->loader, &Loader_class);
	MochiServices__mochiLocalConnection = ((MovieClip *)as3_cast((void *)(Loader_get_content(loader)), &MovieClip_class));
	MochiServices_listen();
}

void MochiServices_loadError(Any ev)
{
	dyn_set_site(&_dx22, &MochiServices_class, any_obj(MochiServices__clip), "_mochiad_ctr_failed", any_bool(true));
	As3_traceOn ? as3_trace("MochiServices could not load.") : (void)0;
	MochiServices_disconnect();
	any_callv(MochiServices_onError, 1, (Any[]){any_str("IOError")});
}

void MochiServices_connectWait(TimerEvent *e)
{
	if (!MochiServices__connected) {
		dyn_set_site(&_dx23, &MochiServices_class, any_obj(MochiServices__clip), "_mochiad_ctr_failed", any_bool(true));
		As3_traceOn ? as3_trace("MochiServices could not load. (timeout)") : (void)0;
		MochiServices_disconnect();
		any_callv(MochiServices_onError, 1, (Any[]){any_str("IOError")});
	} else {
		Timer_stop((Timer *)MochiServices__timer);
		V_EventDispatcher_removeEventListener(MochiServices__timer, TimerEvent_TIMER, any_fn(NULL, (void *)MochiServices_connectWait), false);
		MochiServices__timer = NULL;
	}
}

void MochiServices_listen(void)
{
	MochiServices_listen_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	dyn_callv_site(&_dx24, &MochiServices_class, any_obj(MochiServices__mochiLocalConnection), "connect", 1, (Any[]){any_str(MochiServices__listenChannelName)});
	dyn_set_site(&_dx26, &MochiServices_class, any_obj(MochiServices__clip), "handshake", any_fn4(_env, (void *)MochiServices_fn2, MochiServices_fn2_thunk, 1));
	As3_traceOn ? as3_trace("Waiting for MochiAds services to connect...") : (void)0;
}

void MochiServices_initComChannels(void)
{
	Any _t1;
	Any _t2;
	Any _t3;
	MochiServices_initComChannels_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	if (!MochiServices__connected) {
		As3_traceOn ? as3_trace("[SERVICES_API] connected!") : (void)0;
		MochiServices__connecting = false;
		MochiServices__connected = true;
		dyn_callv_site(&_dx27, &MochiServices_class, any_obj(MochiServices__mochiLocalConnection), "send", 3, (Any[]){any_str(MochiServices__sendChannelName), any_str("onReceive"), any_obj(Dict_of(1, "methodName", any_str("handshakeDone")))});
		dyn_callv_site(&_dx28, &MochiServices_class, any_obj(MochiServices__mochiLocalConnection), "send", 3, (Any[]){any_str(MochiServices__sendChannelName), any_str("onReceive"), (_t1 = MochiServices__preserved, _t2 = any_str(MochiServices__id), _t3 = any_str(MochiServices_getVersion()), any_obj(Dict_of(5, "methodName", any_str("registerGame"), "preserved", _t1, "id", _t2, "version", _t3, "parentURL", dyn_get_site(&_dx30, &MochiServices_class, dyn_get_site(&_dx29, &MochiServices_class, MochiServices__container, "loaderInfo"), "loaderURL"))))});
		dyn_set_site(&_dx31, &MochiServices_class, any_obj(MochiServices__clip), "onReceive", any_fn(NULL, (void *)MochiServices_onReceive));
		dyn_set_site(&_dx32, &MochiServices_class, any_obj(MochiServices__clip), "onEvent", any_fn(NULL, (void *)MochiServices_onEvent));
		dyn_set_site(&_dx33, &MochiServices_class, any_obj(MochiServices__clip), "onError", any_fn4(_env, (void *)MochiServices_fn3, MochiServices_fn3_thunk, 0));
		while ((int64_t)(List_length(AS3_NN(As3List *, MochiServices__queue))) > (int64_t)0) {
			dyn_callv_site(&_dx34, &MochiServices_class, any_obj(MochiServices__mochiLocalConnection), "send", 3, (Any[]){any_str(MochiServices__sendChannelName), any_str("onReceive"), List_shift(AS3_NN(As3List *, MochiServices__queue))});
		}
	}
}

void MochiServices_onReceive(Any volatile pkg)
{
	const char *volatile cb = NULL;
	Any volatile cblst = ANY_NULL;
	Any volatile method = ANY_UNDEF;
	const char *volatile methodName = NULL;
	Any volatile obj = ANY_NULL;
	const char *_t2;
	const char *_t4;
	cb = any_coerce_str(dyn_get_site(&_dx35, &MochiServices_class, pkg, "callbackID"));
	cblst = dyn_index_in(&MochiServices_class, MochiServices__callbacks, any_str(cb));
	if (!(any_to_bool(cblst))) {
		return;
	}
	method = dyn_get_site(&_dx36, &MochiServices_class, cblst, "callbackMethod");
	methodName = "";
	obj = dyn_get_site(&_dx37, &MochiServices_class, cblst, "callbackObject");
	if (any_to_bool(obj) && as3_streq(any_typeof((method)), "string")) {
		methodName = any_coerce_str(method);
		if (!any_is_null(dyn_index_in(&MochiServices_class, obj, method))) {
			method = dyn_index_in(&MochiServices_class, obj, method);
		} else {
			As3_traceOn ? as3_trace(AS3_CAT("Error: Method  ", any_to_str(method), " does not exist.")) : (void)0;
		}
	}
	if (!any_eq(method, ANY_UNDEF)) {
		{
			As3Try _try1;
			bool _try1_pass = false;
			as3_try_enter(&_try1);
			if (setjmp(_try1.jb) == 0) {
				dyn_callv_site(&_dx38, &MochiServices_class, method, "apply", 2, (Any[]){obj, dyn_get_site(&_dx39, &MochiServices_class, pkg, "args")});
				as3_try_leave();
			}
			else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
				Error *error = AS3_ANY_TO(Error *, _try1.error, &Error_class);
				(void)error;
				_t2 = AS3_CAT("Error invoking callback method '", methodName, "': ", Error_toString((Error *)error)), (As3_traceOn ? as3_trace(_t2) : (void)0);
			}
			else
				_try1_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try1_pass)
				as3_throw(_try1.error);
		}
	} else if (!any_is_null(obj)) {
		{
			As3Try _try3;
			bool _try3_pass = false;
			as3_try_enter(&_try3);
			if (setjmp(_try3.jb) == 0) {
				any_callv(obj, 1, (Any[]){dyn_get_site(&_dx40, &MochiServices_class, pkg, "args")});
				as3_try_leave();
			}
			else if (as3_is(any_to_inst(_try3.error), &Error_class)) {
				Error *error = AS3_ANY_TO(Error *, _try3.error, &Error_class);
				(void)error;
				_t4 = AS3_CAT("Error invoking method on object: ", Error_toString((Error *)error)), (As3_traceOn ? as3_trace(_t4) : (void)0);
			}
			else
				_try3_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try3_pass)
				as3_throw(_try3.error);
		}
	}
	dyn_delete(MochiServices__callbacks, any_str(cb));
}

void MochiServices_onEvent(Any pkg)
{
	const char *target = NULL;
	const char *event = NULL;
	int _s1;
	const char *_t2;
	target = any_coerce_str(dyn_get_site(&_dx41, &MochiServices_class, pkg, "target"));
	event = any_coerce_str(dyn_get_site(&_dx42, &MochiServices_class, pkg, "event"));
	_t2 = target;
	_s1 = as3_streq(_t2, "services") ? 0 : as3_streq(_t2, "events") ? 1 : as3_streq(_t2, "coins") ? 2 : as3_streq(_t2, "social") ? 3 : -1;
	switch (_s1) {
	case 0:
		/* MochiServices core events */
		MochiServices_triggerEvent(any_coerce_str(dyn_get_site(&_dx43, &MochiServices_class, pkg, "event")), dyn_get_site(&_dx44, &MochiServices_class, pkg, "args"));
		break;
	case 1:
		/* MochiEvents tunnel */
		(MochiEvents_inited ? (void)0 : MochiEvents_static_init()), MochiEvents_triggerEvent(any_coerce_str(dyn_get_site(&_dx45, &MochiServices_class, pkg, "event")), dyn_get_site(&_dx46, &MochiServices_class, pkg, "args"));
		break;
	case 2:
		/* MochiSocial tunnel */
		(MochiCoins_inited ? (void)0 : MochiCoins_static_init()), MochiCoins_triggerEvent(any_coerce_str(dyn_get_site(&_dx47, &MochiServices_class, pkg, "event")), dyn_get_site(&_dx48, &MochiServices_class, pkg, "args"));
		break;
	case 3:
		/* MochiSocial tunnel */
		(MochiSocial_inited ? (void)0 : MochiSocial_static_init()), MochiSocial_triggerEvent(any_coerce_str(dyn_get_site(&_dx49, &MochiServices_class, pkg, "event")), dyn_get_site(&_dx50, &MochiServices_class, pkg, "args"));
		break;
		;
	}
}

void MochiServices_flush(bool error)
{
	Any request = ANY_NULL;
	Any callback = ANY_NULL;
	if ((MochiServices__clip != NULL) && (MochiServices__queue != NULL)) {
		while ((int64_t)(List_length(AS3_NN(As3List *, MochiServices__queue))) > (int64_t)0) {
			request = List_shift(AS3_NN(As3List *, MochiServices__queue));
			callback = any_obj(NULL);
			if (!any_is_null(request)) {
				if (!any_is_null(dyn_get_site(&_dx51, &MochiServices_class, request, "callbackID"))) {
					callback = dyn_index_in(&MochiServices_class, MochiServices__callbacks, dyn_get_site(&_dx52, &MochiServices_class, request, "callbackID"));
				}
				dyn_delete(MochiServices__callbacks, dyn_get_site(&_dx53, &MochiServices_class, request, "callbackID"));
				if (error && !any_is_null(callback)) {
					MochiServices_handleError(dyn_get_site(&_dx54, &MochiServices_class, request, "args"), dyn_get_site(&_dx55, &MochiServices_class, callback, "callbackObject"), dyn_get_site(&_dx56, &MochiServices_class, callback, "callbackMethod"));
				}
			}
		}
	}
}

void MochiServices_handleError(Any volatile args, Any volatile callbackObject, Any volatile callbackMethod)
{
	if (!any_is_null(args)) {
		if (!any_is_null(dyn_get_site(&_dx57, &MochiServices_class, args, "onError"))) {
			dyn_callv_site(&_dx58, &MochiServices_class, args, "onError", 1, (Any[]){any_str("NotConnected")});
		}
		if (!any_is_null(dyn_get_site(&_dx59, &MochiServices_class, args, "options")) && !any_is_null(dyn_get_site(&_dx61, &MochiServices_class, dyn_get_site(&_dx60, &MochiServices_class, args, "options"), "onError"))) {
			dyn_callv_site(&_dx63, &MochiServices_class, dyn_get_site(&_dx62, &MochiServices_class, args, "options"), "onError", 1, (Any[]){any_str("NotConnected")});
		}
	}
	if (!any_is_null(callbackMethod)) {
		args = any_obj(Dict_new());
		dyn_set_site(&_dx64, &MochiServices_class, args, "error", any_bool(true));
		dyn_set_site(&_dx65, &MochiServices_class, args, "errorCode", any_str("NotConnected"));
		if (!any_is_null(callbackObject) && any_is_str(callbackMethod)) {
			{
				As3Try _try1;
				bool _try1_pass = false;
				as3_try_enter(&_try1);
				if (setjmp(_try1.jb) == 0) {
					dyn_call_index_in(&MochiServices_class, callbackObject, callbackMethod, 1, (Any[]){args});
					as3_try_leave();
				}
				else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
					Error *error = AS3_ANY_TO(Error *, _try1.error, &Error_class);
					(void)error;
				}
				else
					_try1_pass = true; /* no catch for this error: on to the next try, after finally */
				if (_try1_pass)
					as3_throw(_try1.error);
			}
		} else if (!any_is_null(callbackMethod)) {
			{
				As3Try _try2;
				bool _try2_pass = false;
				as3_try_enter(&_try2);
				if (setjmp(_try2.jb) == 0) {
					dyn_callv_site(&_dx66, &MochiServices_class, callbackMethod, "apply", 1, (Any[]){args});
					as3_try_leave();
				}
				else if (as3_is(any_to_inst(_try2.error), &Error_class)) {
					Error *error = AS3_ANY_TO(Error *, _try2.error, &Error_class);
					(void)error;
				}
				else
					_try2_pass = true; /* no catch for this error: on to the next try, after finally */
				if (_try2_pass)
					as3_throw(_try2.error);
			}
		}
	}
}

void MochiServices_send(const char *methodName, Any args, Any callbackObject, Any callbackMethod)
{
	if (MochiServices__connected) {
		dyn_callv_site(&_dx67, &MochiServices_class, any_obj(MochiServices__mochiLocalConnection), "send", 3, (Any[]){any_str(MochiServices__sendChannelName), any_str("onReceive"), any_obj(Dict_of(3, "methodName", any_str(methodName), "args", args, "callbackID", any_num(MochiServices__nextCallbackID)))});
	} else if ((MochiServices__clip == NULL) || !MochiServices__connecting) {
		As3_traceOn ? as3_trace(AS3_CAT("Error: MochiServices not connected.   Please call MochiServices.connect().  Function: ", methodName)) : (void)0;
		MochiServices_handleError(args, callbackObject, callbackMethod);
		MochiServices_flush(true);
		return;
	} else {
		List_push(AS3_NN(As3List *, MochiServices__queue), any_obj(Dict_of(3, "methodName", any_str(methodName), "args", args, "callbackID", any_num(MochiServices__nextCallbackID))));
	}
	if (MochiServices__clip != NULL) {
		if (!any_is_null(MochiServices__callbacks)) {
			dyn_index_set_in(&MochiServices_class, MochiServices__callbacks, any_num(MochiServices__nextCallbackID), any_obj(Dict_of(2, "callbackObject", callbackObject, "callbackMethod", callbackMethod)));
			MochiServices__nextCallbackID++;
		}
	}
}

Any MochiServices_urlOptions(Any clip)
{
	Any opts = ANY_NULL;
	const char *options = NULL;
	As3List *pairs = NULL;
	Number i = NAN;
	As3List *kv = NULL;
	Any _t1;
	const char *_t2;
	const char *_t3;
	opts = any_obj(Dict_new());
	if (dyn_bool_site(&_dx68, &MochiServices_class, clip, "stage")) {
		options = any_coerce_str(dyn_get_site(&_dx72, &MochiServices_class, dyn_get_site(&_dx71, &MochiServices_class, dyn_get_site(&_dx70, &MochiServices_class, dyn_get_site(&_dx69, &MochiServices_class, clip, "stage"), "loaderInfo"), "parameters"), "mochiad_options"));
	} else {
		options = any_coerce_str(dyn_get_site(&_dx75, &MochiServices_class, dyn_get_site(&_dx74, &MochiServices_class, dyn_get_site(&_dx73, &MochiServices_class, clip, "loaderInfo"), "parameters"), "mochiad_options"));
	}
	if (as3_str_truthy(options)) {
		pairs = as3_str_split(AS3_NN(const char *, options), "&", 0x7fffffff);
		for (i = 0; i < List_length(AS3_NN(As3List *, pairs)); i++) {
			kv = ((As3List *)any_to_obj(dyn_callv_site(&_dx76, &MochiServices_class, List_getN(pairs, i), "split", 1, (Any[]){any_str("=")})));
			_t1 = opts, _t2 = pkgfn_unescape_call(any_coerce_str(List_get(kv, 0))), _t3 = pkgfn_unescape_call(any_coerce_str(List_get(kv, 1))), dyn_index_set_in(&MochiServices_class, _t1, any_str(_t2), any_str(_t3));
		}
	}
	return opts;
	return ANY_NULL;
}

void MochiServices_addLinkEvent(const char *url, const char *burl, DisplayObjectContainer *btn, Any onClick)
{
	Any vars = ANY_NULL;
	const char *s = NULL;
	Number i = NAN;
	const char *x = NULL;
	URLRequest *req = NULL;
	Loader *loader = NULL;
	Any err = ANY_NULL;
	Any complete = ANY_NULL;
	Any _t1;
	const char *_t2;
	uint32_t _i3;
	As3List *_l3;
	MochiServices_addLinkEvent_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->burl = burl;
	_env->btn = btn;
	_env->onClick = onClick;
	_env->avm1Click = NULL;
	_env->setURL = ANY_NULL;
	vars = any_obj(Dict_new());
	_t1 = vars, _t2 = MochiServices_getVersion(), dyn_index_set_in(&MochiServices_class, _t1, any_str("mav"), any_str(_t2));
	dyn_index_set_in(&MochiServices_class, vars, any_str("swfv"), any_str("9"));
	dyn_index_set_in(&MochiServices_class, vars, any_str("swfurl"), any_str(AS3_NN(LoaderInfo *, DisplayObject_get_loaderInfo((DisplayObject *)_env->btn))->loaderURL));
	dyn_index_set_in(&MochiServices_class, vars, any_str("fv"), any_str(Capabilities_version));
	dyn_index_set_in(&MochiServices_class, vars, any_str("os"), any_str(Capabilities_os));
	dyn_index_set_in(&MochiServices_class, vars, any_str("lang"), any_str(Capabilities_language));
	dyn_index_set_in(&MochiServices_class, vars, any_str("scres"), any_str((AS3_CAT(as3_num_str(Capabilities_screenResolutionX), "x", as3_num_str(Capabilities_screenResolutionY)))));
	s = "?";
	i = 0;
	for (_l3 = any_keys(vars), _i3 = 0; _l3 != NULL && _i3 < _l3->length; _i3++) {
		x = any_coerce_str(List_get(_l3, _i3));
		if (i != 0) {
			s = AS3_CAT(s, "&");
		}
		i++;
		s = AS3_CAT(s, x, "=", pkgfn_escape_call(any_coerce_str(dyn_index_in(&MochiServices_class, vars, any_str(x)))));
	}
	req = URLRequest_new("http://link.mochiads.com/linkping.swf");
	loader = Loader_new();
	AS3_STORE_WB_ANY(_env->setURL, any_fn4(_env, (void *)MochiServices_fn4, MochiServices_fn4_thunk, 1));
	err = any_fn4(_env, (void *)MochiServices_fn5, MochiServices_fn5_thunk, 1);
	complete = any_fn4(_env, (void *)MochiServices_fn6, MochiServices_fn6_thunk, 1);
	if (MochiServices_netup) {
		any_callv(_env->setURL, 1, (Any[]){any_str(AS3_CAT(url, s))});
	} else {
		any_callv(_env->setURL, 1, (Any[]){any_str(_env->burl)});
	}
	if (!((MochiServices_netupAttempted || MochiServices__connected))) {
		MochiServices_netupAttempted = true;
		V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(loader), IOErrorEvent_IO_ERROR, err, false, 0, false);
		V_EventDispatcher_addEventListener(Loader_get_contentLoaderInfo(loader), Event_COMPLETE, complete, false, 0, false);
		Loader_load((Loader *)loader, req, any_obj(NULL));
	}
}

MovieClip *MochiServices_clickMovie(const char *url, Any cb)
{
	As3List *avm1_bytecode = NULL;
	int32_t b = 0;
	As3List *header = NULL;
	As3List *footer = NULL;
	MovieClip *mc = NULL;
	LocalConnection *lc = NULL;
	const char *lc_name = NULL;
	As3Bytes *ba = NULL;
	As3Bytes *cpool = NULL;
	uint32_t actionLength = 0;
	uint32_t fileLength = 0;
	Loader *loader = NULL;
	uint32_t _i1;
	As3List *_l1;
	uint32_t _i2;
	As3List *_l2;
	uint32_t _i3;
	As3List *_l3;
	avm1_bytecode = List_ofNums(_table4, 416);
	header = LIST(any_num(0x68), any_num(0x00), any_num(0x1f), any_num(0x40), any_num(0x00), any_num(0x07), any_num(0xd0), any_num(0x00), any_num(0x00), any_num(0x0c), any_num(0x01), any_num(0x00), any_num(0x43), any_num(0x02), any_num(0xff), any_num(0xff), any_num(0xff), any_num(0x3f), any_num(0x03));
	footer = LIST(any_num(0x00), any_num(0x40), any_num(0x00), any_num(0x00), any_num(0x00));
	mc = MovieClip_new();
	lc = LocalConnection_new();
	lc_name = AS3_CAT("_click_", as3_num_str(as3_floor((Math_random() * 999999))), "_", as3_num_str(as3_floor(Date_get_time((Date_new(any_obj(NULL), NAN, 1, 0, 0, 0, 0))))));
	lc = LocalConnection_new();
	dyn_set_site(&_dx85, &MochiServices_class, any_obj(mc), "lc", any_obj(lc));
	dyn_set_site(&_dx86, &MochiServices_class, any_obj(mc), "click", cb);
	AS3_STORE_WB_ANY(AS3_NN(LocalConnection *, lc)->client, any_obj(mc));
	LocalConnection_connect((LocalConnection *)lc, lc_name);
	ba = As3Bytes_new();
	cpool = As3Bytes_new();
	AS3_STORE_WB(const char *, AS3_NN(As3Bytes *, cpool)->endian, Endian_LITTLE_ENDIAN);
	As3Bytes_writeShort(cpool, 1);
	As3Bytes_writeUTFBytes(cpool, AS3_CAT(url, " ", lc_name));
	As3Bytes_writeByte(cpool, 0);
	actionLength = (uint32_t)(((int64_t)((int64_t)(List_length(AS3_NN(As3List *, avm1_bytecode))) + (AS3_NN(As3Bytes *, cpool)->length)) + 4));
	fileLength = (uint32_t)(((int64_t)actionLength + 35));
	AS3_STORE_WB(const char *, AS3_NN(As3Bytes *, ba)->endian, Endian_LITTLE_ENDIAN);
	As3Bytes_writeUTFBytes(ba, "FWS");
	As3Bytes_writeByte(ba, 8);
	As3Bytes_writeUnsignedInt(ba, fileLength);
	for (_l1 = header, _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		if (!list_has_item(_l1, _i1))
			continue;
		b = AS3_INT(any_to_num(List_get(_l1, _i1)));
		As3Bytes_writeByte(ba, b);
	}
	As3Bytes_writeUnsignedInt(ba, actionLength);
	As3Bytes_writeByte(ba, 0x88);
	As3Bytes_writeShort(ba, (int32_t)(AS3_NN(As3Bytes *, cpool)->length));
	As3Bytes_writeBytes(ba, cpool, 0, 0);
	for (_l2 = avm1_bytecode, _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
		if (!list_has_item(_l2, _i2))
			continue;
		b = AS3_INT(any_to_num(List_get(_l2, _i2)));
		As3Bytes_writeByte(ba, b);
	}
	for (_l3 = footer, _i3 = 0; _l3 != NULL && _i3 < _l3->length; _i3++) {
		if (!list_has_item(_l3, _i3))
			continue;
		b = AS3_INT(any_to_num(List_get(_l3, _i3)));
		As3Bytes_writeByte(ba, b);
	}
	loader = Loader_new();
	Loader_loadBytes((Loader *)loader, any_obj(ba), any_obj(NULL));
	DisplayObjectContainer_addChild((DisplayObjectContainer *)mc, (DisplayObject *)loader);
	return mc;
	return NULL;
}

/* --- Callback system ---------- */
void MochiServices_addEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_addEventListener((MochiEventDispatcher *)MochiServices__dispatcher, eventType, delegate);
}

void MochiServices_triggerEvent(const char *eventType, Any args)
{
	MochiEventDispatcher_triggerEvent((MochiEventDispatcher *)MochiServices__dispatcher, eventType, args);
}

void MochiServices_removeEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_removeEventListener((MochiEventDispatcher *)MochiServices__dispatcher, eventType, delegate);
}

bool MochiServices_inited;
void MochiServices_static_init(void)
{
	if (MochiServices_inited)
		return;
	MochiServices_inited = true;
	MochiServices__dispatcher = MochiEventDispatcher_new();
}

static void MochiServices_fn1(MochiServices_connect_env *_penv, const char *errorCode)
{
	(void)_penv;
	As3_traceOn ? as3_trace(errorCode) : (void)0;
}

static Any MochiServices_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiServices_fn1(_penv, (argc > 0 ? any_coerce_str(argv[0]) : any_coerce_str(ANY_UNDEF)));
	return ANY_UNDEF;
}

static void MochiServices_fn2(MochiServices_listen_env *_penv, Any args)
{
	(void)_penv;
	MochiServices_set_comChannelName(any_coerce_str(dyn_get_site(&_dx25, &MochiServices_class, args, "newChannel")));
}

static Any MochiServices_fn2_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiServices_fn2(_penv, (argc > 0 ? argv[0] : ANY_UNDEF));
	return ANY_UNDEF;
}

static void MochiServices_fn3(MochiServices_initComChannels_env *_penv)
{
	(void)_penv;
	any_callv(MochiServices_onError, 1, (Any[]){any_str("IOError")});
}

static Any MochiServices_fn3_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiServices_fn3(_penv);
	return ANY_UNDEF;
}

static void MochiServices_fn4(MochiServices_addLinkEvent_env *_penv, const char *url)
{
	(void)_penv;
	Rectangle *rect = NULL;
	if (_penv->avm1Click != NULL) {
		DisplayObjectContainer_removeChild((DisplayObjectContainer *)_penv->btn, _penv->avm1Click);
	}
	AS3_STORE_WB(DisplayObject *, _penv->avm1Click, (DisplayObject *)MochiServices_clickMovie(url, _penv->onClick));
	rect = DisplayObject_getBounds((DisplayObject *)_penv->btn, (DisplayObject *)_penv->btn);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)_penv->btn, _penv->avm1Click);
	AS3_NN(DisplayObject *, _penv->avm1Click)->x = rect->x;
	AS3_NN(DisplayObject *, _penv->avm1Click)->y = rect->y;
	AS3_NN(DisplayObject *, _penv->avm1Click)->scaleX = (0.01 * rect->width);
	AS3_NN(DisplayObject *, _penv->avm1Click)->scaleY = (0.01 * rect->height);
}

static Any MochiServices_fn4_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiServices_fn4(_penv, (argc > 0 ? any_coerce_str(argv[0]) : any_coerce_str(ANY_UNDEF)));
	return ANY_UNDEF;
}

static void MochiServices_fn5(MochiServices_addLinkEvent_env *_penv, Any ev)
{
	(void)_penv;
	int32_t _argc = as3_argc;
	const Any *_argv = as3_argv;
	as3_argc = -1, as3_argv = NULL;
	As3List *arguments = LIST(ev);
	(void)_argc;
	for (int32_t _a = 1; _argv != NULL && _a < _argc; _a++) {
		List_push(arguments, _argv[_a]);
	}
	MochiServices_netup = false;
	dyn_callv_site(&_dx78, &MochiServices_class, dyn_get_site(&_dx77, &MochiServices_class, ev, "target"), "removeEventListener", 2, (Any[]){dyn_get_site(&_dx79, &MochiServices_class, ev, "type"), dyn_get_site(&_dx80, &MochiServices_class, any_obj(arguments), "callee")});
	any_callv(_penv->setURL, 1, (Any[]){any_str(_penv->burl)});
}

static Any MochiServices_fn5_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	as3_argc = argc, as3_argv = argv; /* arguments (arguments_lines) */
	MochiServices_fn5(_penv, (argc > 0 ? argv[0] : ANY_UNDEF));
	return ANY_UNDEF;
}

static void MochiServices_fn6(MochiServices_addLinkEvent_env *_penv, Any ev)
{
	(void)_penv;
	int32_t _argc = as3_argc;
	const Any *_argv = as3_argv;
	as3_argc = -1, as3_argv = NULL;
	As3List *arguments = LIST(ev);
	(void)_argc;
	for (int32_t _a = 1; _argv != NULL && _a < _argc; _a++) {
		List_push(arguments, _argv[_a]);
	}
	dyn_callv_site(&_dx82, &MochiServices_class, dyn_get_site(&_dx81, &MochiServices_class, ev, "target"), "removeEventListener", 2, (Any[]){dyn_get_site(&_dx83, &MochiServices_class, ev, "type"), dyn_get_site(&_dx84, &MochiServices_class, any_obj(arguments), "callee")});
}

static Any MochiServices_fn6_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	as3_argc = argc, as3_argv = argv; /* arguments (arguments_lines) */
	MochiServices_fn6(_penv, (argc > 0 ? argv[0] : ANY_UNDEF));
	return ANY_UNDEF;
}

