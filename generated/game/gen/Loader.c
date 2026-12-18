/* flash/display/Loader.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

typedef struct Loader_failSoon_env Loader_failSoon_env;
struct Loader_failSoon_env {
	void *up;
	Loader *self;
	const char *url;
	Loader *self_;
};
static void Loader_fn1(Loader_failSoon_env *_penv);
static Any Loader_fn1_thunk(void *_penv, int argc, const Any *argv);
typedef struct Loader_finish_env Loader_finish_env;
struct Loader_finish_env {
	void *up;
	Loader *self;
	DisplayObject *c;
	As3List *sounds;
	const void *movie;
	Loader *self_;
	uint32_t gen;
};
static void Loader_fn2(Loader_finish_env *_penv);
static Any Loader_fn2_thunk(void *_penv, int argc, const Any *argv);

static const GameVT Loader_gvt = {
	.DisplayObject_contentRect = (void *)DisplayObject_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)DisplayObject_renderContent,
	.DisplayObject_sigOf = (void *)DisplayObjectContainer_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)DisplayObject_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)DisplayObject_contentCacheKey,
	.DisplayObject_pixelContent = (void *)DisplayObject_pixelContent,
	.DisplayObject_contentRecordable = (void *)DisplayObject_contentRecordable,
	.DisplayObject_drawContent = (void *)DisplayObject_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef Loader_gcRefs[] = {
	{(uint16_t)offsetof(Loader, _listeners), 1},
	{(uint16_t)offsetof(Loader, _dispatchTarget), 1},
	{(uint16_t)offsetof(Loader, name), 0},
	{(uint16_t)offsetof(Loader, _mask), 0},
	{(uint16_t)offsetof(Loader, _maskOwner), 0},
	{(uint16_t)offsetof(Loader, _parent), 0},
	{(uint16_t)offsetof(Loader, loadedBy), 0},
	{(uint16_t)offsetof(Loader, blendMode), 0},
	{(uint16_t)offsetof(Loader, filters), 0},
	{(uint16_t)offsetof(Loader, scrollRect), 0},
	{(uint16_t)offsetof(Loader, opaqueBackground), 1},
	{(uint16_t)offsetof(Loader, accessibilityProperties), 1},
	{(uint16_t)offsetof(Loader, scale9Grid), 0},
	{(uint16_t)offsetof(Loader, _clipBd), 0},
	{(uint16_t)offsetof(Loader, _filterBd), 0},
	{(uint16_t)offsetof(Loader, _cacheBd), 0},
	{(uint16_t)offsetof(Loader, _ct), 0},
	{(uint16_t)offsetof(Loader, focusRect), 1},
	{(uint16_t)offsetof(Loader, contextMenu), 1},
	{(uint16_t)offsetof(Loader, _children), 0},
	{(uint16_t)offsetof(Loader, _info), 0},
	{(uint16_t)offsetof(Loader, _content), 0},
	{(uint16_t)offsetof(Loader, uncaughtErrorEvents), 1},
};
const As3Class Loader_class = {
	"Loader", &DisplayObjectContainer_class, (void *(*)(void))Loader_new,
	.gvt = &Loader_gvt,
	.gcRefs = Loader_gcRefs,
	.gcRefCount = 23,
};

Loader *Loader_new(void)
{
	if (!Loader_inited)
		Loader_static_init();
	Loader *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Loader_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Loader_fields((Loader *)self);
	Loader_ctor(self);
	return self;
}

void Loader_cancel(Loader *self)
{
	AS3_SELF(self);
	self->_gen++;
	if ((int64_t)self->_pending != (int64_t)0) {
		(TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_remove(self->_pending);
		self->_pending = 0;
	}
}

void Loader_ctor(Loader *self)
{
	SUPER(DisplayObjectContainer_ctor((DisplayObjectContainer *)self));
	AS3_STORE_WB_ANY(AS3_NN(LoaderInfo *, self->_info)->loader, any_obj(self));
}

DisplayObject *Loader_get_content(Loader *self)
{
	AS3_SELF(self);
	return self->_content;
	return NULL;
}

LoaderInfo *Loader_get_contentLoaderInfo(Loader *self)
{
	AS3_SELF(self);
	return self->_info;
	return NULL;
}

bool Loader_isPicture(const char *url)
{
	const char *u = NULL;
	u = any_coerce_str(((url == NULL) ? any_str("") : List_get(as3_str_split(AS3_NN(const char *, as3_str_toLowerCase(AS3_NN(const char *, url))), "?", 0x7fffffff), 0)));
	return (((Loader_endsWith(u, ".png") || Loader_endsWith(u, ".jpg")) || Loader_endsWith(u, ".gif")) || Loader_endsWith(u, ".jpeg"));
	return false;
}

/* `u.lastIndexOf(x) == u.length - x.length` alone was true for a name one character shorter than x */
/* (-1 == -1): a 3-letter name without an extension ("abc", "swf") was loaded as a picture (2026-11-22) */
bool Loader_endsWith(const char *u, const char *x)
{
	return ((as3_strlen(AS3_NN(const char *, u)) >= as3_strlen(AS3_NN(const char *, x))) && (as3_str_lastIndexOf(AS3_NN(const char *, u), x, 0x7fffffff) == ((int64_t)(as3_strlen(AS3_NN(const char *, u))) - (as3_strlen(AS3_NN(const char *, x))))));
	return false;
}

/* the IOErrorEvent #2035 of a URL that cannot be loaded, once after the current frame */
void Loader_failSoon(Loader *self, const char *url)
{
	AS3_SELF(self);
	Loader_failSoon_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->url = url;
	_env->self_ = NULL;
	AS3_STORE_WB(Loader *, _env->self_, self);
	self->_pending = ((TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(any_fn4(_env, (void *)Loader_fn1, Loader_fn1_thunk, 0), 0, List_new(), false));
}

void Loader_load(Loader *self, URLRequest *request, Any context)
{
	const char *url = NULL;
	const char *path = NULL;
	const void *movie = NULL;
	AS3_SELF(self);
	url = ((request == NULL) ? NULL : AS3_NN(URLRequest *, request)->url);
	Loader_cancel((Loader *)self);
	AS3_STORE_WB(const char *, AS3_NN(LoaderInfo *, self->_info)->url, url);
	if ((KongregateOffline_inited ? (void)0 : KongregateOffline_static_init()), KongregateOffline_isApiUrl(url)) {
		Loader_finish((Loader *)self, (DisplayObject *)KongregateOffline_new(), NULL, NULL);
		/* ADAPTATION: KongregateOffline.as */
		return;
	}
	path = ((URLLoader_inited ? (void)0 : URLLoader_static_init()), URLLoader_gameFile(url));
	/* file:/// of the game's own folder: its own file (URLLoader.as) */
	if ((path != NULL) && (as3_str_indexOf(AS3_NN(const char *, path), "://", 0) > 0)) {
		Loader_failSoon((Loader *)self, url);
		return;
	}
	if (Loader_isPicture(path) && !(NativePicture_exists(path))) {
		/* a picture that is not in the game's files: Flash's IOErrorEvent #2035, as for a URL. It */
		/* completed with an empty Bitmap (code scan KS-68) */
		Loader_failSoon((Loader *)self, url);
		return;
	}
	if (Loader_isPicture(path)) {
		Loader_finish((Loader *)self, (DisplayObject *)Bitmap_new(NativePicture_load(path), "auto", false), NULL, NULL);
		return;
	}
	movie = Loader_translatedMovie(path);
	if (movie != NULL) {
		Loader_finish((Loader *)self, NULL, NULL, movie);
	} else {
		Loader_finish((Loader *)self, (DisplayObject *)MovieClip_new(), NULL, NULL);
	}
}

/* the class port.py made for a SWF that port.json "movies" names (null: the SWF was not translated) */
const char *Loader_movieClassName(const char *url)
{
	const char *u = NULL;
	const char *out = NULL;
	int32_t i = 0;
	const char *c = NULL;
	As3StrOwn out_own = {0};
	if (url == NULL) {
		return NULL;
	}
	u = url;
	while (as3_str_indexOf(AS3_NN(const char *, u), "./", 0) == 0) {
		u = as3_str_substr(AS3_NN(const char *, u), 2, 0x7fffffff);
	}
	out = "LoadedMovie_";
	for (i = 0; i < as3_strlen(AS3_NN(const char *, u)); i++) {
		c = as3_str_charAt(AS3_NN(const char *, u), i);
		out = AS3_CAT_OWN(&out_own, out, ((((((as3_str_compare(c, "a") >= 0) && (as3_str_compare(c, "z") <= 0))) || (((as3_str_compare(c, "A") >= 0) && (as3_str_compare(c, "Z") <= 0)))) || (((as3_str_compare(c, "0") >= 0) && (as3_str_compare(c, "9") <= 0)))) ? c : "_"));
	}
	return out;
	return NULL;
}

const void *Loader_translatedMovie(const char *volatile url)
{
	const char *volatile name = NULL;
	Any _t2;
	name = Loader_movieClassName(url);
	if (name == NULL) {
		return NULL;
	}
	{
		As3Try _try1;
		bool _try1_pass = false;
		as3_try_enter(&_try1);
		if (setjmp(_try1.jb) == 0) {
			{ const void *_ret = ((_t2 = any_classref(as3_getDefinitionByName(name))), _t2.tag == ANY_T_CLASS ? any_to_classref(_t2) : NULL);
			as3_try_leave();
			return _ret; }
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
			Error *e = AS3_ANY_TO(Error *, _try1.error, &Error_class);
			(void)e;
		}
		else
			_try1_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try1_pass)
			as3_throw(_try1.error);
	}
	return NULL;
	return NULL;
}

void Loader_loadBytes(Loader *self, Any bytes, Any context)
{
	BitmapData *picture = NULL;
	MovieClip *mc = NULL;
	DisplayObject *_t1;
	AS3_SELF(self);
	/* a PNG becomes a Bitmap, as in Flash (it was an empty MovieClip, 2026-11-22). JPEG and GIF */
	/* are not decoded here (ADAPTATION: an empty MovieClip, as before) */
	Loader_cancel((Loader *)self);
	picture = Loader_decodePng((As3Bytes *)as3_as(any_to_inst(bytes), &As3Bytes_class));
	if (picture != NULL) {
		Loader_finish((Loader *)self, (DisplayObject *)Bitmap_new(picture, "auto", false), NULL, NULL);
		return;
	}
	mc = MovieClip_new();
	MovieClip_setTimeline((MovieClip *)mc, Loader_swfFrames((As3Bytes *)as3_as(any_to_inst(bytes), &As3Bytes_class)));
	_t1 = (DisplayObject *)mc, Loader_finish((Loader *)self, _t1, SwfSound_read((As3Bytes *)as3_as(any_to_inst(bytes), &As3Bytes_class)), NULL);
}

/* A PNG file -> BitmapData (null: not a PNG, or one this cannot read): PngDecoder.as */
BitmapData *Loader_decodePng(As3Bytes *b)
{
	return PngDecoder_decode(b);
	return NULL;
}

/* the frame count in a SWF header (1 when there is none): SwfHeader.as */
int32_t Loader_swfFrames(As3Bytes *b)
{
	return SwfHeader_frames(b);
	return 0;
}

/* `movie`: a translated SWF's document class, made when the load completes (its constructor runs */
/* before INIT, off the display list, as a loaded SWF's does) */
void Loader_finish(Loader *self, DisplayObject *c, As3List *sounds, const void *movie)
{
	AS3_SELF(self);
	Loader_finish_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->c = c;
	_env->sounds = sounds;
	_env->movie = movie;
	_env->self_ = NULL;
	_env->gen = 0;
	AS3_STORE_WB(Loader *, _env->self_, self);
	_env->gen = self->_gen;
	self->_pending = ((TimerQueue_inited ? (void)0 : TimerQueue_static_init()), TimerQueue_add(any_fn4(_env, (void *)Loader_fn2, Loader_fn2_thunk, 0), 0, List_new(), false));
}

void Loader_unload(Loader *self)
{
	AS3_SELF(self);
	Loader_cancel((Loader *)self);
	DisplayObjectContainer_removeChildren((DisplayObjectContainer *)self, 0, 2147483647);
	AS3_STORE_FIELD(DisplayObject *, self, self->_content, NULL);
	AS3_STORE_WB(DisplayObject *, AS3_NN(LoaderInfo *, self->_info)->content, NULL);
	/* the old content is not held through contentLoaderInfo (OT-03) */
	EventDispatcher_dispatchEvent((EventDispatcher *)self->_info, Event_new(Event_UNLOAD, false, false));
}

void Loader_unloadAndStop(Loader *self, bool gc)
{
	AS3_SELF(self);
	Loader_unload((Loader *)self);
}

void Loader_close(Loader *self)
{
	AS3_SELF(self);
	Loader_cancel((Loader *)self);
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Loader_fields(Loader *self)
{
	AS3_STORE_FIELD(LoaderInfo *, self, self->_info, LoaderInfo_new());
	self->_pending = 0;
	self->_gen = 0;
	self->uncaughtErrorEvents = ANY_NULL;
}

bool Loader_inited;
void Loader_static_init(void)
{
	if (Loader_inited)
		return;
	Loader_inited = true;
	DisplayObjectContainer_static_init();
}

static void Loader_fn1(Loader_failSoon_env *_penv)
{
	(void)_penv;
	Loader *self = _penv->self;
	(void)self;
	AS3_NN(Loader *, _penv->self_)->_pending = 0;
	EventDispatcher_dispatchEvent((EventDispatcher *)(AS3_NN(Loader *, _penv->self_)->_info), (Event *)IOErrorEvent_new(IOErrorEvent_IO_ERROR, false, false, AS3_CAT("Error #2035: URL Not Found. URL: ", _penv->url), 2035));
}

static Any Loader_fn1_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	Loader_fn1(_penv);
	return ANY_UNDEF;
}

static void Loader_fn2(Loader_finish_env *_penv)
{
	(void)_penv;
	Bitmap *bm = NULL;
	SwfSound *s = NULL;
	uint32_t _i1;
	As3List *_l1;
	Loader *self = _penv->self;
	(void)self;
	AS3_NN(Loader *, _penv->self_)->_pending = 0;
	if (_penv->movie != NULL) {
		AS3_STORE_WB(DisplayObject *, _penv->c, AS3_AS(any_to_inst(as3_newv(_penv->movie, 0, NULL)), DisplayObject));
	}
	if (_penv->c == NULL) {
		AS3_STORE_WB(DisplayObject *, _penv->c, (DisplayObject *)MovieClip_new());
	}
	DisplayObjectContainer_removeChildren((DisplayObjectContainer *)_penv->self_, 0, 2147483647);
	AS3_STORE_WB(DisplayObject *, AS3_NN(Loader *, _penv->self_)->_content, _penv->c);
	AS3_STORE_WB(DisplayObject *, AS3_NN(LoaderInfo *, AS3_NN(Loader *, _penv->self_)->_info)->content, _penv->c);
	/* the size of what was loaded (a picture's; a movie's own, 0 here) (KS-69) */
	bm = AS3_AS((void *)_penv->c, Bitmap);
	AS3_NN(LoaderInfo *, AS3_NN(Loader *, _penv->self_)->_info)->width = (((bm != NULL) && (AS3_NN(Bitmap *, bm)->bitmapData != NULL)) ? (AS3_NN(Bitmap *, bm)->bitmapData)->width : 0);
	AS3_NN(LoaderInfo *, AS3_NN(Loader *, _penv->self_)->_info)->height = (((bm != NULL) && (AS3_NN(Bitmap *, bm)->bitmapData != NULL)) ? (AS3_NN(Bitmap *, bm)->bitmapData)->height : 0);
	AS3_STORE_WB(LoaderInfo *, AS3_NN(DisplayObject *, _penv->c)->loadedBy, AS3_NN(Loader *, _penv->self_)->_info);
	/* content.loaderInfo == contentLoaderInfo (OT-03) */
	DisplayObjectContainer_addChild((DisplayObjectContainer *)_penv->self_, _penv->c);
	for (_l1 = _penv->sounds, _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		if (!list_has_item(_l1, _i1))
			continue;
		s = AS3_ITEM_TO(SwfSound *, List_get(_l1, _i1), List_getObj(_l1, _i1), &SwfSound_class);
		SwfSound_start((SwfSound *)s);
	}
	EventDispatcher_dispatchEvent((EventDispatcher *)(AS3_NN(Loader *, _penv->self_)->_info), Event_new(Event_OPEN, false, false));
	if (AS3_NN(Loader *, _penv->self_)->_gen != _penv->gen) {
		return;
	}
	EventDispatcher_dispatchEvent((EventDispatcher *)(AS3_NN(Loader *, _penv->self_)->_info), (Event *)ProgressEvent_new(ProgressEvent_PROGRESS, false, false, 1, 1));
	if (AS3_NN(Loader *, _penv->self_)->_gen != _penv->gen) {
		return;
	}
	EventDispatcher_dispatchEvent((EventDispatcher *)(AS3_NN(Loader *, _penv->self_)->_info), Event_new(Event_INIT, false, false));
	if (AS3_NN(Loader *, _penv->self_)->_gen != _penv->gen) {
		return;
	}
	EventDispatcher_dispatchEvent((EventDispatcher *)(AS3_NN(Loader *, _penv->self_)->_info), Event_new(Event_COMPLETE, false, false));
}

static Any Loader_fn2_thunk(void *_penv, int argc, const Any *argv)
{
	(void)argc, (void)argv;
	Loader_fn2(_penv);
	return ANY_UNDEF;
}

