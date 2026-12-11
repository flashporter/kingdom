/* flash/display/Shape.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT Shape_gvt = {
	.DisplayObject_contentRect = (void *)Shape_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Shape_renderContent,
	.DisplayObject_sigOf = (void *)DisplayObject_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObject_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_hitTestPoint = (void *)DisplayObject_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObject_renderTree,
	.DisplayObject_contentCacheKey = (void *)Shape_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Shape_pixelContent,
	.DisplayObject_contentRecordable = (void *)Shape_contentRecordable,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
const As3Class Shape_class = {
	"Shape", &DisplayObject_class, (void *(*)(void))Shape_new,
	.gvt = &Shape_gvt,
};

Shape *Shape_new(void)
{
	if (!Shape_inited)
		Shape_static_init();
	Shape *self = as3_alloc_obj(sizeof *self);
	self->klass = &Shape_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	Shape_fields((Shape *)self);
	Shape_ctor(self);
	return self;
}

void Shape_ctor(Shape *self)
{
	SUPER(DisplayObject_ctor((DisplayObject *)self));
}

Graphics *Shape_get_graphics(Shape *self)
{
	AS3_SELF(self);
	return self->_graphics;
	return NULL;
}

As3List *Shape_contentRect(Shape *self)
{
	AS3_SELF(self);
	return Graphics_bounds((Graphics *)self->_graphics);
	return NULL;
}

void Shape_renderContent(Shape *self, BitmapData *target, As3List *m, As3List *ct)
{
	AS3_SELF(self);
	Graphics_render((Graphics *)self->_graphics, target, m, ct);
}

bool Shape_pixelContent(Shape *self)
{
	AS3_SELF(self);
	return ((self->_graphics != NULL) && Graphics_hasPaths((Graphics *)self->_graphics));
	return false;
}

bool Shape_contentRecordable(Shape *self, BitmapData *target, As3List *m, As3List *ct)
{
	AS3_SELF(self);
	return ((self->_graphics != NULL) && Graphics_recordableOn((Graphics *)self->_graphics, target, m, ct));
	return false;
}

int32_t Shape_contentCacheKey(Shape *self)
{
	AS3_SELF(self);
	return ((self->_graphics != NULL) ? Graphics_contentKey((Graphics *)self->_graphics) : (-1));
	return 0;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void Shape_fields(Shape *self)
{
	AS3_STORE_FIELD(Graphics *, self, self->_graphics, Graphics_new());
}

bool Shape_inited;
void Shape_static_init(void)
{
	if (Shape_inited)
		return;
	Shape_inited = true;
	DisplayObject_static_init();
}
