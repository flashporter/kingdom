/* flash/net/URLLoader.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

typedef struct URLLoader_load_env URLLoader_load_env;
struct URLLoader_load_env {
	void *up;
	URLLoader *self;
	const char *url;
	const char *text;
	URLLoader *self_;
	int32_t id;
};
static void URLLoader_fn1(URLLoader_load_env *_penv);
static Any URLLoader_fn1_thunk(void *_penv, int argc, const Any *argv);

const char *URLLoader_GAME_FOLDER = "file:///";

static const GameVT URLLoader_gvt = {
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
static const As3GcRef URLLoader_gcRefs[] = {
	{(uint16_t)offsetof(URLLoader, _listeners), 1},
	{(uint16_t)offsetof(URLLoader, _dispatchTarget), 1},
	{(uint16_t)offsetof(URLLoader, data), 1},
	{(uint16_t)offsetof(URLLoader, dataFormat), 0},
};
const As3Class URLLoader_class = {
	"URLLoader", &EventDispatcher_class, NULL,
	.gvt = &URLLoader_gvt,
	.gcRefs = URLLoader_gcRefs,
	.gcRefCount = 4,
};

URLLoader *URLLoader_new(URLRequest *request)
{
	if (!URLLoader_inited)
		URLLoader_static_init();
	URLLoader *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URLLoader_class;
	EventDispatcher_fields((EventDispatcher *)self);
	URLLoader_fields((URLLoader *)self);
	URLLoader_ctor(self, request);
	return self;
}

void URLLoader_ctor(URLLoader *self, URLRequest *request)
{
	SUPER(EventDispatcher_ctor((EventDispatcher *)self, NULL));
	if (request != NULL) {
		URLLoader_load((URLLoader *)self, request);
	}
}

bool URLLoader_isLocal(const char *url)
{
	url = URLLoader_gameFile(url);
	return (((url != NULL) && (as3_str_indexOf(AS3_NN(const char *, url), "://", 0) < 0)) && (as3_str_indexOf(AS3_NN(const char *, url), "mailto:", 0) != 0));
	return false;
}

/* the game's own folder as a URL: its loaderInfo.url is file:///game.swf (LoaderInfo.as), so a game that */
/* makes the URL of a file next to it from its own asks for file:///<name> (Microputt's MicroPuttContent.txt). */
/* Flash Player reads such a file from the SWF's folder too. -> the path in the game's files (else the URL) */
const char *URLLoader_gameFile(const char *url)
{
	if ((url != NULL) && (as3_str_indexOf(AS3_NN(const char *, url), URLLoader_GAME_FOLDER, 0) == 0)) {
		return as3_str_substr(AS3_NN(const char *, url), as3_strlen(AS3_NN(const char *, URLLoader_GAME_FOLDER)), 0x7fffffff);
	}
	return url;
	return NULL;
}

void URLLoader_load(URLLoader *self, URLRequest *request)
{
	AS3_SELF(self);
	URLLoader_load_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->url = NULL;
	_env->text = NULL;
	_env->self_ = NULL;
	_env->id = 0;
	AS3_STORE_WB(const char *, _env->url, AS3_NN(URLRequest *, request)->url);
	AS3_STORE_WB(const char *, _env->text, (URLLoader_isLocal(_env->url) ? NativeFile_read(URLLoader_gameFile(_env->url)) : NULL));
	AS3_STORE_WB(URLLoader *, _env->self_, self);
	_env->id = ++self->_loading;
	(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(any_fn4(_env, (void *)URLLoader_fn1, URLLoader_fn1_thunk, 0), 0, List_new(), false);
}

void URLLoader_close(URLLoader *self)
{
	AS3_SELF(self);
	self->_loading++;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URLLoader_fields(URLLoader *self)
{
	self->data = ANY_UNDEF;
	AS3_STORE_FIELD(const char *, self, self->dataFormat, "text");
	self->bytesLoaded = 0;
	self->bytesTotal = 0;
	self->_loading = 0;
}

bool URLLoader_inited;
void URLLoader_static_init(void)
{
	if (URLLoader_inited)
		return;
	URLLoader_inited = true;
	EventDispatcher_static_init();
}

static void URLLoader_fn1(URLLoader_load_env *_penv)
{
	(void)_penv;
	URLLoader *_t1;
	Number _t2;
	Number _t3;
	URLLoader *_t4;
	URLLoader *self = _penv->self;
	(void)self;
	if (_penv->id != AS3_NN(URLLoader *, _penv->self_)->_loading) {
		return;
	}
	/* stopped (close) or replaced (load again) */
	if (_penv->text == NULL) {
		EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, (Event *)HTTPStatusEvent_new(HTTPStatusEvent_HTTP_STATUS, false, false, 0, false));
		EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, (Event *)IOErrorEvent_new(IOErrorEvent_IO_ERROR, false, false, AS3_CAT("Error #2032: Stream Error. URL: ", _penv->url), 2032));
		return;
	}
	EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, Event_new(Event_OPEN, false, false));
	if (_penv->id != AS3_NN(URLLoader *, _penv->self_)->_loading) {
		return;
	}
	_t1 = _penv->self_, (_t3 = (_t2 = as3_strlen(AS3_NN(const char *, _penv->text)), AS3_NN(URLLoader *, _penv->self_)->bytesTotal = AS3_UINT(_t2), _t2), AS3_NN(URLLoader *, _t1)->bytesLoaded = AS3_UINT(_t3), _t3);
	EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, (Event *)ProgressEvent_new(ProgressEvent_PROGRESS, false, false, as3_strlen(AS3_NN(const char *, _penv->text)), as3_strlen(AS3_NN(const char *, _penv->text))));
	if (_penv->id != AS3_NN(URLLoader *, _penv->self_)->_loading) {
		return;
	}
	if (as3_streq(AS3_NN(URLLoader *, _penv->self_)->dataFormat, URLLoaderDataFormat_VARIABLES)) {
		_t4 = _penv->self_, AS3_STORE_WB_ANY(AS3_NN(URLLoader *, _t4)->data, any_obj(URLVariables_new(_penv->text)));
	} else {
		AS3_STORE_WB_ANY(AS3_NN(URLLoader *, _penv->self_)->data, any_str(_penv->text));
	}
	EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, (Event *)HTTPStatusEvent_new(HTTPStatusEvent_HTTP_STATUS, false, false, 200, false));
	if (_penv->id != AS3_NN(URLLoader *, _penv->self_)->_loading) {
		return;
	}
	EventDispatcher_dispatchEvent((EventDispatcher *)_penv->self_, Event_new(Event_COMPLETE, false, false));
}

static Any URLLoader_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	URLLoader_fn1(_penv);
	return ANY_UNDEF;
}

