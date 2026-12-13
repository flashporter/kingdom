/* mochi/as3/MochiEvents.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *MochiEvents_ACHIEVEMENTS_OWNED = "AchievementOwned";
const char *MochiEvents_ACHIEVEMENT_NEW = "AchievementReceived";
const char *MochiEvents_GAME_ACHIEVEMENTS = "GameAchievements";
const char *MochiEvents_ERROR = "Error";
const char *MochiEvents_IO_ERROR = "IOError";
const char *MochiEvents_IO_PENDING = "IOPending";
const char *MochiEvents_ALIGN_TOP_LEFT = "ALIGN_TL";
const char *MochiEvents_ALIGN_TOP = "ALIGN_T";
const char *MochiEvents_ALIGN_TOP_RIGHT = "ALIGN_TR";
const char *MochiEvents_ALIGN_LEFT = "ALIGN_L";
const char *MochiEvents_ALIGN_CENTER = "ALIGN_C";
const char *MochiEvents_ALIGN_RIGHT = "ALIGN_R";
const char *MochiEvents_ALIGN_BOTTOM_LEFT = "ALIGN_BL";
const char *MochiEvents_ALIGN_BOTTOM = "ALIGN_B";
const char *MochiEvents_ALIGN_BOTTOM_RIGHT = "ALIGN_BR";
const char *MochiEvents_FORMAT_SHORT = "ShortForm";
const char *MochiEvents_FORMAT_LONG = "LongForm";
const char *MochiEvents_FORMAT_NONE = "NoForm";
Number MochiEvents_gameStart = NAN;
Number MochiEvents_levelStart = NAN;
MochiEventDispatcher *MochiEvents__dispatcher;

const As3Class MochiEvents_class = {
	"MochiEvents", NULL, (void *(*)(void))MochiEvents_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

MochiEvents *MochiEvents_new(void)
{
	if (!MochiEvents_inited)
		MochiEvents_static_init();
	MochiEvents *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiEvents_class;
	MochiEvents_ctor(self);
	return self;
}

void MochiEvents_ctor(MochiEvents *self)
{
}

const char *MochiEvents_getVersion(void)
{
	return ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_getVersion());
	return NULL;
}

/**
 * Method: getAchievements
 * Calls GAME_ACHIEVEMENTS event, passing an object with all achievements in system
 */
void MochiEvents_getAchievements(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_getAchievements", properties, any_obj(NULL), any_obj(NULL));
}

void MochiEvents_unlockAchievement(Any properties)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_unlockAchievement", properties, any_obj(NULL), any_obj(NULL));
}

/* --- Basic Event Tracking ----- */
void MochiEvents_startSession(const char *achievementID)
{
	/* TODO: THIS SHOULD BE CALLED FROM CONNECT! */
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_beginSession", any_obj(Dict_of(1, "achievementID", any_str(achievementID))), any_obj(NULL), any_obj(NULL));
}

/* --- UI Notification system --- */
void MochiEvents_showAwards(Any options)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_stayOnTop();
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_showAwards", options, any_obj(NULL), any_obj(NULL));
}

void MochiEvents_setNotifications(Any style)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_setContainer(any_obj(NULL), true);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_bringToTop(NULL);
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_setNotifications", style, any_obj(NULL), any_obj(NULL));
}

/* --- Callback system ---------- */
void MochiEvents_addEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_addEventListener((MochiEventDispatcher *)MochiEvents__dispatcher, eventType, delegate);
}

void MochiEvents_triggerEvent(const char *eventType, Any args)
{
	MochiEventDispatcher_triggerEvent((MochiEventDispatcher *)MochiEvents__dispatcher, eventType, args);
}

void MochiEvents_removeEventListener(const char *eventType, Any delegate)
{
	MochiEventDispatcher_removeEventListener((MochiEventDispatcher *)MochiEvents__dispatcher, eventType, delegate);
}

/* --- Tracking events ---------- */
void MochiEvents_startPlay(const char *tag)
{
	Any _t1;
	_t1 = any_obj(Dict_of(1, "tag", any_str(as3_String(tag)))), ((MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_setRoundID", _t1, any_obj(NULL), any_obj(NULL)));
}

void MochiEvents_endPlay(void)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_clearRoundID", any_obj(NULL), any_obj(NULL), any_obj(NULL));
}

void MochiEvents_trackEvent(const char *tag, Any value)
{
	(MochiServices_inited ? (void)0 : MochiServices_static_init()), MochiServices_send("events_trackEvent", any_obj(Dict_of(2, "tag", any_str(tag), "value", value)), any_obj(NULL), any_obj(NULL));
}

bool MochiEvents_inited;
void MochiEvents_static_init(void)
{
	if (MochiEvents_inited)
		return;
	MochiEvents_inited = true;
	MochiEvents__dispatcher = MochiEventDispatcher_new();
}
