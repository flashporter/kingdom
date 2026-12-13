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
	.gcRefCount = 21,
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
	AS3_SELF(self);
	url = ((request == NULL) ? NULL : AS3_NN(URLRequest *, request)->url);
	Loader_cancel((Loader *)self);
	AS3_STORE_WB(const char *, AS3_NN(LoaderInfo *, self->_info)->url, url);
	if ((KongregateOffline_inited ? (void)0 : KongregateOffline_static_init()), KongregateOffline_isApiUrl(url)) {
		Loader_finish((Loader *)self, (DisplayObject *)KongregateOffline_new(), NULL);
		/* ADAPTATION: KongregateOffline.as */
		return;
	}
	if ((url != NULL) && (as3_str_indexOf(AS3_NN(const char *, url), "://", 0) > 0)) {
		Loader_failSoon((Loader *)self, url);
		return;
	}
	if (Loader_isPicture(url) && !(NativePicture_exists(url))) {
		/* a picture that is not in the game's files: Flash's IOErrorEvent #2035, as for a URL. It */
		/* completed with an empty Bitmap (code scan KS-68) */
		Loader_failSoon((Loader *)self, url);
		return;
	}
	if (Loader_isPicture(url)) {
		Loader_finish((Loader *)self, (DisplayObject *)Bitmap_new(NativePicture_load(url), "auto", false), NULL);
	} else {
		Loader_finish((Loader *)self, (DisplayObject *)MovieClip_new(), NULL);
	}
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
	picture = Loader_decodePng(((As3Bytes *)any_to_obj(bytes)));
	if (picture != NULL) {
		Loader_finish((Loader *)self, (DisplayObject *)Bitmap_new(picture, "auto", false), NULL);
		return;
	}
	mc = MovieClip_new();
	MovieClip_setTimeline((MovieClip *)mc, Loader_swfFrames(((As3Bytes *)any_to_obj(bytes))));
	_t1 = (DisplayObject *)mc, Loader_finish((Loader *)self, _t1, SwfSound_read(((As3Bytes *)any_to_obj(bytes))));
}

/* A PNG file -> BitmapData (null: not a PNG, or one this cannot read). Bit depths 1, 2, 4, 8, 16; */
/* grey, RGB, palette (with tRNS), grey + alpha, RGBA; the five row filters; not interlaced (Adam7). */
BitmapData *Loader_decodePng(As3Bytes *volatile b)
{
	const char *volatile keep = NULL;
	uint32_t volatile keepPos = 0;
	int32_t volatile w = 0;
	int32_t volatile h = 0;
	int32_t volatile depth = 0;
	int32_t volatile ctype = 0;
	int32_t volatile interlace = 0;
	As3List *volatile palette = NULL;
	As3List *volatile alphas = NULL;
	int32_t volatile trnsGrey = 0;
	As3Bytes *volatile data = NULL;
	uint32_t volatile len = 0;
	const char *volatile type = NULL;
	uint32_t volatile start = 0;
	uint32_t volatile p = 0;
	uint32_t volatile t = 0;
	int32_t volatile channels = 0;
	int32_t volatile bpp = 0;
	int32_t volatile stride = 0;
	BitmapData *volatile bd = NULL;
	As3List *volatile prev = NULL;
	As3List *volatile row = NULL;
	int32_t volatile i = 0;
	uint32_t volatile at = 0;
	int32_t volatile y = 0;
	int32_t volatile filter = 0;
	int32_t volatile x0 = 0;
	int32_t volatile a = 0;
	int32_t volatile up = 0;
	int32_t volatile c = 0;
	int32_t volatile pp = 0;
	int32_t volatile pa = 0;
	int32_t volatile pb = 0;
	int32_t volatile pc = 0;
	int32_t volatile x = 0;
	As3List *volatile swap = NULL;
	Number _t1;
	As3Bytes *_t3;
	uint32_t _t4;
	As3Bytes *_t5;
	uint32_t _t6;
	int32_t _t7;
	int32_t _t8;
	if ((((((b == NULL) || ((int64_t)(AS3_NN(As3Bytes *, b)->length) < (int64_t)33)) || (As3Bytes_get(b, 0) != 0x89)) || (As3Bytes_get(b, 1) != 0x50)) || (As3Bytes_get(b, 2) != 0x4E)) || (As3Bytes_get(b, 3) != 0x47)) {
		return NULL;
	}
	keep = AS3_NN(As3Bytes *, b)->endian;
	keepPos = AS3_NN(As3Bytes *, b)->position;
	AS3_STORE_WB(const char *, AS3_NN(As3Bytes *, b)->endian, "bigEndian");
	AS3_NN(As3Bytes *, b)->position = 8;
	w = 0;
	h = 0;
	depth = 0;
	ctype = 0;
	interlace = 0;
	palette = List_new();
	alphas = List_new();
	trnsGrey = (-1);
	data = As3Bytes_new();
	while ((int64_t)((int64_t)(AS3_NN(As3Bytes *, b)->position) + 8) <= (int64_t)(AS3_NN(As3Bytes *, b)->length)) {
		len = As3Bytes_readUnsignedInt(b);
		type = As3Bytes_readUTFBytes(b, 4);
		start = AS3_NN(As3Bytes *, b)->position;
		if ((int64_t)((int64_t)start + len) > (int64_t)(AS3_NN(As3Bytes *, b)->length)) {
			break;
		}
		if (as3_streq(type, "IHDR")) {
			w = As3Bytes_readInt(b);
			h = As3Bytes_readInt(b);
			depth = (int32_t)(As3Bytes_readUnsignedByte(b));
			ctype = (int32_t)(As3Bytes_readUnsignedByte(b));
			As3Bytes_readUnsignedByte(b);
			As3Bytes_readUnsignedByte(b);
			interlace = (int32_t)(As3Bytes_readUnsignedByte(b));
		} else if (as3_streq(type, "PLTE")) {
			for (p = 0; (int64_t)((int64_t)p + 3) <= (int64_t)len; _t1 = ((int64_t)p + 3), p = AS3_UINT(_t1), _t1) {
				List_push(AS3_NN(As3List *, palette), any_num((((((int32_t)((uint32_t)(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)start + p)))) << (16 & 31)))) | (((int32_t)((uint32_t)(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)((int64_t)start + p) + 1)))) << (8 & 31))))) | As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)((int64_t)start + p) + 2))))));
			}
		} else if (as3_streq(type, "tRNS")) {
			if (ctype == 3) {
				for (t = 0; t < len; t++) {
					List_push(AS3_NN(As3List *, alphas), any_num(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)start + t)))));
				}
			} else if ((ctype == 0) && ((int64_t)len >= (int64_t)2)) {
				trnsGrey = ((((int32_t)((uint32_t)(As3Bytes_get(b, (int32_t)(start))) << (8 & 31)))) | As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)start + 1))));
			}
		} else if (as3_streq(type, "IDAT")) {
			As3Bytes_writeBytes(data, b, start, len);
		} else if (as3_streq(type, "IEND")) {
			break;
		}
		AS3_NN(As3Bytes *, b)->position = (uint32_t)(((int64_t)((int64_t)start + len) + 4));
		/* the chunk's CRC is not checked */
	}
	AS3_STORE_WB(const char *, AS3_NN(As3Bytes *, b)->endian, keep);
	AS3_NN(As3Bytes *, b)->position = keepPos;
	if ((((w <= 0) || (h <= 0)) || (interlace != 0)) || ((int64_t)(AS3_NN(As3Bytes *, data)->length) == (int64_t)0)) {
		return NULL;
	}
	channels = ((ctype == 2) ? 3 : ((ctype == 4) ? 2 : ((ctype == 6) ? 4 : 1)));
	if (((((ctype != 0) && (ctype != 2)) && (ctype != 3)) && (ctype != 4)) && (ctype != 6)) {
		return NULL;
	}
	{
		As3Try _try2;
		bool _try2_pass = false;
		as3_try_enter(&_try2);
		if (setjmp(_try2.jb) == 0) {
			As3Bytes_uncompress(data, NULL);
			as3_try_leave();
		}
		else if (as3_is(any_to_inst(_try2.error), &Error_class)) {
			Error *e = AS3_ANY_TO(Error *, _try2.error, &Error_class);
			(void)e;
			return NULL;
		}
		else
			_try2_pass = true; /* no catch for this error: on to the next try, after finally */
		if (_try2_pass)
			as3_throw(_try2.error);
	}
	bpp = AS3_INT(Math_max(1, AS3_SAR(AS3_INT((((Number)channels * depth))), 3)));
	/* bytes per pixel for the filters */
	stride = AS3_SAR(AS3_INT((((((Number)w * channels) * depth) + 7))), 3);
	if (AS3_NN(As3Bytes *, data)->length < ((Number)(((int64_t)stride + 1)) * h)) {
		return NULL;
	}
	bd = BitmapData_new(w, h, true, 0);
	prev = List_newLength(stride);
	row = List_newLength(stride);
	for (i = 0; i < stride; i++) {
		List_set(prev, i, any_num(0));
	}
	at = 0;
	for (y = 0; y < h; y++) {
		filter = (_t3 = data, _t4 = at++, As3Bytes_get(_t3, (int32_t)(_t4)));
		for (i = 0; i < stride; i++) {
			x0 = (_t5 = data, _t6 = at++, As3Bytes_get(_t5, (int32_t)(_t6)));
			a = AS3_INT(any_to_num(((i >= bpp) ? List_get(row, (int32_t)(uint32_t)(((int64_t)i - bpp))) : any_num(0))));
			up = AS3_INT(any_to_num(List_get(prev, i)));
			c = AS3_INT(any_to_num(((i >= bpp) ? List_get(prev, (int32_t)(uint32_t)(((int64_t)i - bpp))) : any_num(0))));
			if (filter == 1) {
				x0 += a;
			} else if (filter == 2) {
				x0 += up;
			} else if (filter == 3) {
				x0 += AS3_SAR((int32_t)(uint32_t)((((int64_t)a + up))), 1);
			} else if (filter == 4) {
				pp = (int32_t)(uint32_t)(((int64_t)((int64_t)a + up) - c));
				pa = AS3_INT(Math_abs((Number)(((int64_t)pp - a))));
				pb = AS3_INT(Math_abs((Number)(((int64_t)pp - up))));
				pc = AS3_INT(Math_abs((Number)(((int64_t)pp - c))));
				x0 += ((((pa <= pb) && (pa <= pc))) ? a : (((pb <= pc) ? up : c)));
			}
			List_set(row, i, any_num((x0 & 255)));
		}
		for (x = 0; x < w; x++) {
			_t7 = x, _t8 = y, BitmapData_setPixel32((BitmapData *)bd, _t7, _t8, Loader_pngPixel(row, x, ctype, depth, palette, alphas, trnsGrey));
		}
		swap = prev;
		prev = row;
		row = swap;
	}
	return bd;
	return NULL;
}

/* sample number n of a row (depth bits each; 16 bits: the high byte) */
int32_t Loader_pngSample(As3List *row, int32_t n, int32_t depth)
{
	int32_t bit = 0;
	int32_t v = 0;
	if (depth == 8) {
		return AS3_INT(any_to_num(List_get(row, n)));
	}
	if (depth == 16) {
		return AS3_INT(any_to_num(List_get(row, AS3_INT(((Number)n * 2)))));
	}
	bit = AS3_INT(((Number)n * depth));
	v = ((AS3_SAR(AS3_INT(any_to_num(List_get(row, AS3_SAR(bit, 3)))), (int32_t)(uint32_t)((((int64_t)((int64_t)8 - depth) - ((bit & 7))))))) & (int32_t)(uint32_t)((((int64_t)(((int32_t)((uint32_t)1 << (depth & 31)))) - 1))));
	return Loader_ctypeScale(v, depth);
	return 0;
}

int32_t Loader_ctypeScale(int32_t v, int32_t depth)
{
	return AS3_INT(((depth == 1) ? ((Number)v * 255) : ((depth == 2) ? ((Number)v * 85) : ((depth == 4) ? ((Number)v * 17) : v))));
	return 0;
}

uint32_t Loader_pngPixel(As3List *row, int32_t x, int32_t ctype, int32_t depth, As3List *palette, As3List *alphas, int32_t trnsGrey)
{
	int32_t bit = 0;
	int32_t index_ = 0;
	uint32_t rgb = 0;
	uint32_t al = 0;
	int32_t gb = 0;
	int32_t raw = 0;
	int32_t g = 0;
	uint32_t ga = 0;
	int32_t n = 0;
	int32_t s0 = 0;
	int32_t s1 = 0;
	int32_t s2 = 0;
	int32_t s3 = 0;
	if (ctype == 3) {
		bit = AS3_INT(((Number)x * depth));
		index_ = AS3_INT(any_to_num(((depth == 8) ? List_get(row, x) : any_num(((AS3_SAR(AS3_INT(any_to_num(List_get(row, AS3_SAR(bit, 3)))), (int32_t)(uint32_t)((((int64_t)((int64_t)8 - depth) - ((bit & 7))))))) & (int32_t)(uint32_t)((((int64_t)(((int32_t)((uint32_t)1 << (depth & 31)))) - 1))))))));
		rgb = AS3_UINT(any_to_num((((int64_t)index_ < (int64_t)(AS3_NN(As3List *, palette)->length)) ? List_get(palette, index_) : any_num(0))));
		al = AS3_UINT(any_to_num((((int64_t)index_ < (int64_t)(AS3_NN(As3List *, alphas)->length)) ? List_get(alphas, index_) : any_num(255))));
		return AS3_UINT(((((int32_t)((uint32_t)(int32_t)(al) << (24 & 31)))) | (int32_t)(rgb)));
	}
	if (ctype == 0) {
		gb = AS3_INT(((Number)x * depth));
		raw = AS3_INT(any_to_num(((depth == 16) ? any_num(((((int32_t)((uint32_t)(AS3_INT(any_to_num(List_get(row, AS3_INT(((Number)x * 2)))))) << (8 & 31)))) | AS3_INT(any_to_num(List_get(row, AS3_INT((((Number)x * 2) + 1))))))) : ((depth == 8) ? List_get(row, x) : any_num(((AS3_SAR(AS3_INT(any_to_num(List_get(row, AS3_SAR(gb, 3)))), (int32_t)(uint32_t)((((int64_t)((int64_t)8 - depth) - ((gb & 7))))))) & (int32_t)(uint32_t)((((int64_t)(((int32_t)((uint32_t)1 << (depth & 31)))) - 1)))))))));
		g = AS3_INT(any_to_num(((depth == 16) ? List_get(row, AS3_INT(((Number)x * 2))) : any_num(((depth == 8) ? raw : Loader_ctypeScale(raw, depth))))));
		ga = AS3_UINT(((((trnsGrey >= 0) && (raw == trnsGrey))) ? 0 : 255));
		return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(ga) << (24 & 31)))) | (((int32_t)((uint32_t)g << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | g));
	}
	n = ((ctype == 2) ? 3 : ((ctype == 4) ? 2 : 4));
	s0 = Loader_pngSample(row, AS3_INT(((Number)x * n)), depth);
	s1 = Loader_pngSample(row, AS3_INT((((Number)x * n) + 1)), depth);
	if (ctype == 4) {
		return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(s1)) << (24 & 31)))) | (((int32_t)((uint32_t)s0 << (16 & 31))))) | (((int32_t)((uint32_t)s0 << (8 & 31))))) | s0));
	}
	s2 = Loader_pngSample(row, AS3_INT((((Number)x * n) + 2)), depth);
	s3 = ((ctype == 6) ? Loader_pngSample(row, AS3_INT((((Number)x * n) + 3)), depth) : 255);
	return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(s3)) << (24 & 31)))) | (((int32_t)((uint32_t)s0 << (16 & 31))))) | (((int32_t)((uint32_t)s1 << (8 & 31))))) | s2));
	return 0;
}

/* the frame count in a SWF header: "FWS" (plain) or "CWS" (zlib after the 8 header bytes), then a */
/* RECT (5 bits of size, 4 values), frame rate (2 bytes), frame count (2 bytes, little endian). */
/* "ZWS" (LZMA) or anything else: 1. */
int32_t Loader_swfFrames(As3Bytes *volatile b)
{
	const char *volatile sig = NULL;
	As3Bytes *volatile body = NULL;
	int32_t volatile nbits = 0;
	int32_t volatile at = 0;
	int32_t volatile n = 0;
	if ((b == NULL) || ((int64_t)(AS3_NN(As3Bytes *, b)->length) < (int64_t)9)) {
		return 1;
	}
	sig = AS3_CAT(as3_fromCharCode(As3Bytes_get(b, 0)), as3_fromCharCode(As3Bytes_get(b, 1)), as3_fromCharCode(As3Bytes_get(b, 2)));
	body = As3Bytes_new();
	if (as3_streq(sig, "CWS")) {
		As3Bytes_writeBytes(body, b, 8, 0);
		{
			As3Try _try1;
			bool _try1_pass = false;
			as3_try_enter(&_try1);
			if (setjmp(_try1.jb) == 0) {
				As3Bytes_uncompress(body, NULL);
				as3_try_leave();
			}
			else if (as3_is(any_to_inst(_try1.error), &Error_class)) {
				Error *e = AS3_ANY_TO(Error *, _try1.error, &Error_class);
				(void)e;
				return 1;
			}
			else
				_try1_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try1_pass)
				as3_throw(_try1.error);
		}
	} else if (as3_streq(sig, "FWS")) {
		As3Bytes_writeBytes(body, b, 8, AS3_UINT(Math_min(64, (Number)(((int64_t)(AS3_NN(As3Bytes *, b)->length) - 8)))));
		/* the header alone (a SWF around a song: 5 MB) */
	} else {
		return 1;
	}
	if ((int64_t)(AS3_NN(As3Bytes *, body)->length) < (int64_t)1) {
		return 1;
	}
	nbits = AS3_SAR(As3Bytes_get(body, 0), 3);
	at = (int32_t)(uint32_t)(((int64_t)(AS3_INT(((Number)(((5 + ((Number)4 * nbits)) + 7)) / 8))) + 2));
	if ((int64_t)(AS3_NN(As3Bytes *, body)->length) < (int64_t)((int64_t)at + 2)) {
		return 1;
	}
	n = (As3Bytes_get(body, at) | (((int32_t)((uint32_t)(As3Bytes_get(body, (int32_t)(uint32_t)(((int64_t)at + 1)))) << (8 & 31)))));
	return ((n > 0) ? n : 1);
	return 0;
}

void Loader_finish(Loader *self, DisplayObject *c, As3List *sounds)
{
	AS3_SELF(self);
	Loader_finish_env *_env = as3_alloc_obj(sizeof *_env);
	_env->up = NULL;
	_env->self = self;
	_env->c = c;
	_env->sounds = sounds;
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

