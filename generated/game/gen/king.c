/* king.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char *king_VERSION = "v1.1.3";

static const GameVT king_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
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
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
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
static const As3GcRef king_gcRefs[] = {
	{(uint16_t)offsetof(king, _listeners), 1},
	{(uint16_t)offsetof(king, _dispatchTarget), 1},
	{(uint16_t)offsetof(king, name), 0},
	{(uint16_t)offsetof(king, _mask), 0},
	{(uint16_t)offsetof(king, _maskOwner), 0},
	{(uint16_t)offsetof(king, _parent), 0},
	{(uint16_t)offsetof(king, loadedBy), 0},
	{(uint16_t)offsetof(king, blendMode), 0},
	{(uint16_t)offsetof(king, filters), 0},
	{(uint16_t)offsetof(king, scrollRect), 0},
	{(uint16_t)offsetof(king, opaqueBackground), 1},
	{(uint16_t)offsetof(king, accessibilityProperties), 1},
	{(uint16_t)offsetof(king, scale9Grid), 0},
	{(uint16_t)offsetof(king, _clipBd), 0},
	{(uint16_t)offsetof(king, _filterBd), 0},
	{(uint16_t)offsetof(king, _cacheBd), 0},
	{(uint16_t)offsetof(king, _ct), 0},
	{(uint16_t)offsetof(king, focusRect), 1},
	{(uint16_t)offsetof(king, contextMenu), 1},
	{(uint16_t)offsetof(king, _children), 0},
	{(uint16_t)offsetof(king, hitArea), 0},
	{(uint16_t)offsetof(king, soundTransform), 1},
	{(uint16_t)offsetof(king, _graphics), 0},
	{(uint16_t)offsetof(king, _state), 0},
	{(uint16_t)offsetof(king, _mouse), 0},
	{(uint16_t)offsetof(king, _iState), 0},
	{(uint16_t)offsetof(king, _requestedState), 0},
	{(uint16_t)offsetof(king, _focus), 0},
	{(uint16_t)offsetof(king, _soundTray), 0},
	{(uint16_t)offsetof(king, _soundTrayBars), 0},
	{(uint16_t)offsetof(king, _debugger), 0},
	{(uint16_t)offsetof(king, _replay), 0},
	{(uint16_t)offsetof(king, _replayCancelKeys), 0},
	{(uint16_t)offsetof(king, _replayCallback), 1},
};
const As3Class king_class = {
	"king", &FlxGame_class, (void *(*)(void))king_new,
	.gvt = &king_gvt,
	.gcRefs = king_gcRefs,
	.gcRefCount = 34,
};

king *king_new(void)
{
	if (!king_inited)
		king_static_init();
	king *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &king_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	king_ctor(self);
	return self;
}

void king_ctor(king *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 288, 160, &MenuState_class, 3, 60, 60, false));
	FlxG_debug = true;
}

bool king_inited;
void king_static_init(void)
{
	if (king_inited)
		return;
	king_inited = true;
	FlxGame_static_init();
}
