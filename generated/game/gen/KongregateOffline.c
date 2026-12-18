/* flash/display/KongregateOffline.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT KongregateOffline_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)MovieClip_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)MovieClip_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef KongregateOffline_gcRefs[] = {
	{(uint16_t)offsetof(KongregateOffline, _dyn), 0},
	{(uint16_t)offsetof(KongregateOffline, _listeners), 1},
	{(uint16_t)offsetof(KongregateOffline, _dispatchTarget), 1},
	{(uint16_t)offsetof(KongregateOffline, name), 0},
	{(uint16_t)offsetof(KongregateOffline, _mask), 0},
	{(uint16_t)offsetof(KongregateOffline, _maskOwner), 0},
	{(uint16_t)offsetof(KongregateOffline, _parent), 0},
	{(uint16_t)offsetof(KongregateOffline, loadedBy), 0},
	{(uint16_t)offsetof(KongregateOffline, blendMode), 0},
	{(uint16_t)offsetof(KongregateOffline, filters), 0},
	{(uint16_t)offsetof(KongregateOffline, scrollRect), 0},
	{(uint16_t)offsetof(KongregateOffline, opaqueBackground), 1},
	{(uint16_t)offsetof(KongregateOffline, accessibilityProperties), 1},
	{(uint16_t)offsetof(KongregateOffline, scale9Grid), 0},
	{(uint16_t)offsetof(KongregateOffline, _clipBd), 0},
	{(uint16_t)offsetof(KongregateOffline, _filterBd), 0},
	{(uint16_t)offsetof(KongregateOffline, _cacheBd), 0},
	{(uint16_t)offsetof(KongregateOffline, _ct), 0},
	{(uint16_t)offsetof(KongregateOffline, focusRect), 1},
	{(uint16_t)offsetof(KongregateOffline, contextMenu), 1},
	{(uint16_t)offsetof(KongregateOffline, _children), 0},
	{(uint16_t)offsetof(KongregateOffline, hitArea), 0},
	{(uint16_t)offsetof(KongregateOffline, soundTransform), 1},
	{(uint16_t)offsetof(KongregateOffline, _graphics), 0},
	{(uint16_t)offsetof(KongregateOffline, _swfShow), 1},
	{(uint16_t)offsetof(KongregateOffline, _swfDraw), 1},
	{(uint16_t)offsetof(KongregateOffline, _labelNames), 0},
	{(uint16_t)offsetof(KongregateOffline, _labelFrames), 0},
	{(uint16_t)offsetof(KongregateOffline, _scripts), 1},
	{(uint16_t)offsetof(KongregateOffline, currentScene), 1},
	{(uint16_t)offsetof(KongregateOffline, scenes), 0},
	{(uint16_t)offsetof(KongregateOffline, services), 0},
	{(uint16_t)offsetof(KongregateOffline, user), 0},
	{(uint16_t)offsetof(KongregateOffline, scores), 0},
	{(uint16_t)offsetof(KongregateOffline, stats), 0},
	{(uint16_t)offsetof(KongregateOffline, mtx), 0},
	{(uint16_t)offsetof(KongregateOffline, sharedContent), 0},
	{(uint16_t)offsetof(KongregateOffline, images), 0},
};
const As3Class KongregateOffline_class = {
	"KongregateOffline", &MovieClip_class, (void *(*)(void))KongregateOffline_new,
	.gvt = &KongregateOffline_gvt,
	.gcRefs = KongregateOffline_gcRefs,
	.gcRefCount = 38,
};

KongregateOffline *KongregateOffline_new(void)
{
	if (!KongregateOffline_inited)
		KongregateOffline_static_init();
	KongregateOffline *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &KongregateOffline_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	MovieClip_fields((MovieClip *)self);
	KongregateOffline_fields((KongregateOffline *)self);
	KongregateOffline_ctor(self);
	return self;
}

void KongregateOffline_ctor(KongregateOffline *self)
{
	SUPER(MovieClip_ctor((MovieClip *)self));
}

bool KongregateOffline_isApiUrl(const char *url)
{
	return ((url != NULL) && (as3_str_indexOf(AS3_NN(const char *, as3_str_toLowerCase(AS3_NN(const char *, url))), "kongregate.com/flash/api", 0) >= 0));
	return false;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void KongregateOffline_fields(KongregateOffline *self)
{
	AS3_STORE_FIELD(KongregateOfflinePart *, self, self->services, KongregateOfflinePart_new());
	AS3_STORE_FIELD(KongregateOfflinePart *, self, self->user, KongregateOfflinePart_new());
	AS3_STORE_FIELD(KongregateOfflinePart *, self, self->scores, KongregateOfflinePart_new());
	AS3_STORE_FIELD(KongregateOfflinePart *, self, self->stats, KongregateOfflinePart_new());
	AS3_STORE_FIELD(KongregateOfflinePart *, self, self->mtx, KongregateOfflinePart_new());
	AS3_STORE_FIELD(KongregateOfflinePart *, self, self->sharedContent, KongregateOfflinePart_new());
	AS3_STORE_FIELD(KongregateOfflinePart *, self, self->images, KongregateOfflinePart_new());
}

bool KongregateOffline_inited;
void KongregateOffline_static_init(void)
{
	if (KongregateOffline_inited)
		return;
	KongregateOffline_inited = true;
	MovieClip_static_init();
}
