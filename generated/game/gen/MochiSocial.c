/* mochi/as3/MochiSocial.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */

typedef struct MochiSocial_$static_static_env MochiSocial_$static_static_env;
struct MochiSocial_$static_static_env {
	void *up;
};
static void MochiSocial_fn1(MochiSocial_$static_static_env *_penv, Any args);
static Any MochiSocial_fn1_thunk(void *_penv, int argc, const Any *argv);
static void MochiSocial_fn2(MochiSocial_$static_static_env *_penv, Any args);
static Any MochiSocial_fn2_thunk(void *_penv, int argc, const Any *argv);

const char *MochiSocial_LOGGED_IN = "LoggedIn";
const char *MochiSocial_LOGGED_OUT = "LoggedOut";
const char *MochiSocial_LOGIN_SHOW = "LoginShow";
const char *MochiSocial_LOGIN_HIDE = "LoginHide";
const char *MochiSocial_LOGIN_SHOWN = "LoginShown";
const char *MochiSocial_PROFILE_SHOW = "ProfileShow";
const char *MochiSocial_PROFILE_HIDE = "ProfileHide";
const char *MochiSocial_PROPERTIES_SAVED = "PropertySaved";
const char *MochiSocial_WIDGET_LOADED = "WidgetLoaded";
const char *MochiSocial_FRIEND_LIST = "FriendsList";
const char *MochiSocial_PROFILE_DATA = "ProfileData";
const char *MochiSocial_GAMEPLAY_DATA = "GameplayData";
const char *MochiSocial_ACTION_CANCELED = "onCancel";
const char *MochiSocial_ACTION_COMPLETE = "onComplete";
const char *MochiSocial_USER_INFO = "UserInfo";
const char *MochiSocial_ERROR = "Error";
const char *MochiSocial_IO_ERROR = "IOError";
const char *MochiSocial_NO_USER = "NoUser";
const char *MochiSocial_PROPERTIES_SIZE = "PropertiesSize";
MochiEventDispatcher *MochiSocial__dispatcher;
Any MochiSocial__user_info = {.tag = ANY_T_NULL};

const As3Class MochiSocial_class = {
	"MochiSocial", NULL, (void *(*)(void))MochiSocial_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

MochiSocial *MochiSocial_new(void)
{
	if (!MochiSocial_inited)
		MochiSocial_static_init();
	MochiSocial *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiSocial_class;
	MochiSocial_ctor(self);
	return self;
}

void MochiSocial_ctor(MochiSocial *self)
{
}

const char *MochiSocial_getVersion(void)
{
	return ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_getVersion());
	return NULL;
}

const char *MochiSocial_getAPIURL(void)
{
	if (!(any_to_bool(MochiSocial__user_info))) {
		return NULL;
	}
	return any_coerce_str(dyn_get_site(&_dx1, &MochiSocial_class, MochiSocial__user_info, "api_url"));
	return NULL;
}

const char *MochiSocial_getAPIToken(void)
{
	if (!(any_to_bool(MochiSocial__user_info))) {
		return NULL;
	}
	return any_coerce_str(dyn_get_site(&_dx2, &MochiSocial_class, MochiSocial__user_info, "api_token"));
	return NULL;
}

/**
 * Method: showLoginWidget
 * Displays the MochiGames Login widget.
 * @param   options object containing variables representing the changeable parameters <see: GUI Options>
 * {x: 150, y: 10}
 */
void MochiSocial_showLoginWidget(Any options)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_showLoginWidget", any_obj(Dict_of(1, "options", options)), any_obj(NULL), any_obj(NULL));
}

void MochiSocial_hideLoginWidget(void)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_hideLoginWidget", any_obj(NULL), any_obj(NULL), any_obj(NULL));
}

void MochiSocial_requestLogin(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_requestLogin", properties, any_obj(NULL), any_obj(NULL));
}

void MochiSocial_showProfile(Any options)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_stayOnTop();
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_showProfile", options, any_obj(NULL), any_obj(NULL));
}

void MochiSocial_saveUserProperties(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_saveUserProperties", properties, any_obj(NULL), any_obj(NULL));
}

/**
 * Method: getFriendsList
 * Asyncronously request friend graph
 * Response returned in MochiSocial.FRIEND_LIST event
 */
void MochiSocial_getFriendsList(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_getFriendsList", properties, any_obj(NULL), any_obj(NULL));
}

/* <--- BEGIN MochiSocial experimental calls --- */
/**
 * Method: getProfileData
 * Asyncronously request mochigames user profile data (non-game specific)
 * @param   properties  Object containing user information
 * Response returned in MochiSocial.PROFILE_DATA event
 * { uid: 'user_id' }
 */
/*
 public static function getProfileData(properties:Object = null):void
 {
 MochiServices.send("social_getProfileData", properties);
 }
 */
/**
 * Method: getGameplayData
 * Asyncronously request mochigames user gameplay data (game specific)
 * @param   properties  Object containing user and game information
 * Response returned in MochiSocial.GAMEPLAY_DATA event
 * { uid: 'user_id', gameID: 'xxx' }
 */
/*
 public static function getGameplayData(properties:Object = null):void
 {
 MochiServices.send("social_getGameplayData", properties);
 }
 */
/* --- END MochiSocial experimental calls ---> */
/**
 * Method: postToStream
 * Post (optionally with a reward) a message to user's public stream. The stream post goes both on MochiGames as well as their other social networks.
 * Item id's must be marked as 'giftable' in your developer account.
 * Items are given as a reward only to the current player as incentive for posting about the game.
 * @param   properties  Object containing message
 * { channel: 'xxx', item: 'xxx', title: 'xxx', message: 'xxx' }
 */
void MochiSocial_postToStream(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_postToStream", properties, any_obj(NULL), any_obj(NULL));
}

/**
 * Method: inviteFriends
 * Post (optionally with a gift) invite to friends
 * also may include prepopulated list of friends. Item id's must be marked as giftable in your developer account.
 * Each invited player and the current player will be given the gifted item.
 * @param   properties  Object containing message
 * { friends: ['xxx'], item: 'xxx', title: 'xxx', message: 'xxx' }
 */
void MochiSocial_inviteFriends(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_inviteFriends", properties, any_obj(NULL), any_obj(NULL));
}

/**
 * Method: requestFan
 * Ask the current player to become a fan and follow your developer updates.
 * Your messages are recieved by players both through MochiGames.com and in-game via the login widget or leaderboards.
 * You can configure your update settings on mochimedia.com
 * @param   properties  Object containing message
 * { channel: 'xxx' }
 */
void MochiSocial_requestFan(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("social_requestFan", properties, any_obj(NULL), any_obj(NULL));
}

/* --- Callback system ---------- */
void MochiSocial_addEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_addEventListener((MochiEventDispatcher *)MochiSocial__dispatcher, eventType, delegate);
}

bool MochiSocial_get_loggedIn(void)
{
	return !any_is_null(MochiSocial__user_info);
	return false;
}

void MochiSocial_triggerEvent(const char *eventType, Any args)
{
	MochiEventDispatcher_triggerEvent((MochiEventDispatcher *)MochiSocial__dispatcher, eventType, args);
}

void MochiSocial_removeEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_removeEventListener((MochiEventDispatcher *)MochiSocial__dispatcher, eventType, delegate);
}

bool MochiSocial_inited;
/* the statements written in the class body (outside any function) */
static void MochiSocial_static_block(void)
{
	MochiSocial_$static_static_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	MochiSocial_addEventListener(MochiSocial_LOGGED_IN, any_fn4(_env, (void *)MochiSocial_fn1, MochiSocial_fn1_thunk, 1));
	MochiSocial_addEventListener(MochiSocial_LOGGED_OUT, any_fn4(_env, (void *)MochiSocial_fn2, MochiSocial_fn2_thunk, 1));
}

void MochiSocial_static_init(void)
{
	if (MochiSocial_inited)
		return;
	MochiSocial_inited = true;
	MochiSocial__dispatcher = MochiEventDispatcher_new();
	MochiSocial__user_info = any_obj(NULL);
	MochiSocial_static_block();
}

static void MochiSocial_fn1(MochiSocial_$static_static_env *_penv, Any args)
{
	(void)_penv;
	MochiSocial__user_info = args;
}

static Any MochiSocial_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiSocial_fn1(_penv, (argc > 0 ? argv[0] : ANY_UNDEF));
	return ANY_UNDEF;
}

static void MochiSocial_fn2(MochiSocial_$static_static_env *_penv, Any args)
{
	(void)_penv;
	MochiSocial__user_info = any_obj(NULL);
}

static Any MochiSocial_fn2_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	MochiSocial_fn2(_penv, (argc > 0 ? argv[0] : ANY_UNDEF));
	return ANY_UNDEF;
}

