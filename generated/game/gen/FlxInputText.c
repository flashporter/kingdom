/* org/flixel/FlxInputText.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

uint32_t FlxInputText_NO_FILTER = 0;
uint32_t FlxInputText_ONLY_ALPHA = 1;
uint32_t FlxInputText_ONLY_NUMERIC = 2;
uint32_t FlxInputText_ONLY_ALPHANUMERIC = 3;
uint32_t FlxInputText_CUSTOM_FILTER = 4;

static const GameVT FlxInputText_gvt = {
	.FlxBasic_destroy = (void *)FlxInputText_destroy,
	.FlxBasic_preUpdate = (void *)FlxObject_preUpdate,
	.FlxBasic_update = (void *)FlxBasic_update,
	.FlxBasic_postUpdate = (void *)FlxSprite_postUpdate,
	.FlxBasic_draw = (void *)FlxInputText_draw,
	.FlxBasic_drawDebug = (void *)FlxObject_drawDebug,
	.FlxBasic_kill = (void *)FlxBasic_kill,
	.FlxObject_overlaps = (void *)FlxObject_overlaps,
	.FlxObject_overlapsAt = (void *)FlxObject_overlapsAt,
	.FlxObject_overlapsPoint = (void *)FlxObject_overlapsPoint,
	.FlxObject_onScreen = (void *)FlxSprite_onScreen,
	.FlxObject_reset = (void *)FlxObject_reset,
	.FlxObject_hurt = (void *)FlxObject_hurt,
	.FlxSprite_get_color = (void *)FlxText_get_color,
	.FlxSprite_set_color = (void *)FlxText_set_color,
	.FlxSprite_calcFrame = (void *)FlxText_calcFrame,
};
static const As3GcRef FlxInputText_gcRefs[] = {
	{(uint16_t)offsetof(FlxInputText, cameras), 0},
	{(uint16_t)offsetof(FlxInputText, velocity), 0},
	{(uint16_t)offsetof(FlxInputText, acceleration), 0},
	{(uint16_t)offsetof(FlxInputText, drag), 0},
	{(uint16_t)offsetof(FlxInputText, maxVelocity), 0},
	{(uint16_t)offsetof(FlxInputText, scrollFactor), 0},
	{(uint16_t)offsetof(FlxInputText, _point), 0},
	{(uint16_t)offsetof(FlxInputText, _rect), 0},
	{(uint16_t)offsetof(FlxInputText, last), 0},
	{(uint16_t)offsetof(FlxInputText, path), 0},
	{(uint16_t)offsetof(FlxInputText, origin), 0},
	{(uint16_t)offsetof(FlxInputText, offset), 0},
	{(uint16_t)offsetof(FlxInputText, scale), 0},
	{(uint16_t)offsetof(FlxInputText, blend), 0},
	{(uint16_t)offsetof(FlxInputText, framePixels), 0},
	{(uint16_t)offsetof(FlxInputText, _animations), 0},
	{(uint16_t)offsetof(FlxInputText, _curAnim), 0},
	{(uint16_t)offsetof(FlxInputText, _callback), 1},
	{(uint16_t)offsetof(FlxInputText, _pixels), 0},
	{(uint16_t)offsetof(FlxInputText, _flashPoint), 0},
	{(uint16_t)offsetof(FlxInputText, _flashRect), 0},
	{(uint16_t)offsetof(FlxInputText, _flashRect2), 0},
	{(uint16_t)offsetof(FlxInputText, _flashPointZero), 0},
	{(uint16_t)offsetof(FlxInputText, _colorTransform), 0},
	{(uint16_t)offsetof(FlxInputText, _matrix), 0},
	{(uint16_t)offsetof(FlxInputText, _textField), 0},
	{(uint16_t)offsetof(FlxInputText, customFilterPattern), 0},
};
const As3Class FlxInputText_class = {
	"FlxInputText", &FlxText_class, NULL,
	.gvt = &FlxInputText_gvt,
	.gcRefs = FlxInputText_gcRefs,
	.gcRefCount = 27,
};

FlxInputText *FlxInputText_new(Number X, Number Y, uint32_t Width, uint32_t Height, const char *Text, uint32_t Color, const char *Font, uint32_t Size, const char *Justification)
{
	if (!FlxInputText_inited)
		FlxInputText_static_init();
	FlxInputText *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &FlxInputText_class;
	self->x = NAN;
	self->y = NAN;
	self->width = NAN;
	self->height = NAN;
	self->mass = NAN;
	self->elasticity = NAN;
	self->angle = NAN;
	self->angularVelocity = NAN;
	self->angularAcceleration = NAN;
	self->angularDrag = NAN;
	self->maxAngular = NAN;
	self->_flickerTimer = NAN;
	self->health = NAN;
	self->pathSpeed = NAN;
	self->pathAngle = NAN;
	self->_frameTimer = NAN;
	AS3_STORE_WB_ANY(self->_callback, ANY_NULL);
	self->_alpha = NAN;
	self->_bakedRotation = NAN;
	self->forceUpperCase = false;
	FlxInputText_ctor(self, X, Y, Width, Height, Text, Color, Font, Size, Justification);
	return self;
}

/**
 * Input field class that "fits in" with Flixel's workflow
 *
 * @param	X				The X position of the text.
 * @param	Y				The Y position of the text.
 * @param	Width			The width of the text box.
 * @param	Text			The text to be displayed.
 * @param	Color			The text color.
 * @param	Font			The text font.
 * @param	Size			The width of the text box.
 * @param	Justification	How to center the text with with regards to the box.
 */
void FlxInputText_ctor(FlxInputText *self, Number X, Number Y, uint32_t Width, uint32_t Height, const char *Text, uint32_t Color, const char *Font, uint32_t Size, const char *Justification)
{
	self->filterMode = FlxInputText_NO_FILTER;
	AS3_STORE_FIELD(RegExp *, self, self->customFilterPattern, RegExp_new(any_str("[]*"), any_str("g")));
	/* super(X, Y, Width, Height, Text, Color, Font, Size, Justification, Angle); */
	SUPER(FlxText_ctor((FlxText *)self, X, Y, Width, Text, true));
	FlxText_setFormat((FlxText *)self, Font, (Number)(Size), AS3_UINT(0xffffff), NULL, 0);
	AS3_NN(TextField *, self->_textField)->selectable = true;
	AS3_STORE_WB(const char *, AS3_NN(TextField *, self->_textField)->type, TextFieldType_INPUT);
	AS3_NN(TextField *, self->_textField)->background = false;
	AS3_NN(TextField *, self->_textField)->backgroundColor = AS3_UINT((((~(int32_t)(Color))) & 0xffffff));
	TextField_set_textColor(self->_textField, Color);
	AS3_NN(TextField *, self->_textField)->border = true;
	AS3_NN(TextField *, self->_textField)->borderColor = Color;
	V_DisplayObject_set_height(self->_textField, (Number)(Height));
	self->height = (Number)(Height);
	AS3_NN(TextField *, self->_textField)->x = X;
	AS3_NN(TextField *, self->_textField)->y = Y;
	V_EventDispatcher_addEventListener(self->_textField, Event_CHANGE, any_fn(self, (void *)FlxInputText_onTextChange), false, 0, false);
	DisplayObjectContainer_addChild((DisplayObjectContainer *)(FlxG_get_stage()), (DisplayObject *)self->_textField);
}

/**
 * Override the draw function so that the flash object shows, not the FlxSprite
 */
void FlxInputText_draw(FlxInputText *self)
{
	AS3_SELF(self);
}

/**
 * Clean up after ourselves
 */
void FlxInputText_destroy(FlxInputText *self)
{
	AS3_SELF(self);
	V_EventDispatcher_removeEventListener(self->_textField, Event_CHANGE, any_fn(self, (void *)FlxInputText_onTextChange), false);
	DisplayObjectContainer_removeChild((DisplayObjectContainer *)(FlxG_get_stage()), (DisplayObject *)self->_textField);
	SUPER(FlxText_destroy((FlxText *)self));
}

/**
 * Handles the text of the object being changed,
 * checks it against the text field filters
 * @param	event
 */
void FlxInputText_onTextChange(FlxInputText *self, Event *event)
{
	RegExp *pattern = NULL;
	TextField *_t1;
	const char *_t2;
	int _s3;
	uint32_t _t4;
	TextField *_t5;
	const char *_t6;
	AS3_SELF(self);
	if (self->forceUpperCase) {
		_t1 = self->_textField, TextField_set_text(_t1, (_t2 = as3_str_toUpperCase(AS3_NN(const char *, TextField_get_text(self->_textField)))));
	}
	if (self->filterMode != FlxInputText_NO_FILTER) {
		_t4 = self->filterMode;
		_s3 = (_t4 == FlxInputText_ONLY_ALPHA) ? 0 : (_t4 == FlxInputText_ONLY_NUMERIC) ? 1 : (_t4 == FlxInputText_ONLY_ALPHANUMERIC) ? 2 : (_t4 == FlxInputText_CUSTOM_FILTER) ? 3 : 4;
		switch (_s3) {
		case 0:
			pattern = RegExp_new(any_str("[^a-zA-Z]*"), any_str("g"));
			break;
		case 1:
			pattern = RegExp_new(any_str("[^0-9]*"), any_str("g"));
			break;
		case 2:
			pattern = RegExp_new(any_str("[^a-zA-Z0-9]*"), any_str("g"));
			break;
		case 3:
			pattern = self->customFilterPattern;
			break;
		case 4:
			as3_throw(any_obj(Error_new(AS3_CAT("FlxInputText: Unknown filterMode (", as3_num_str(self->filterMode), ")"), 0)));
			;
		}
		_t5 = self->_textField, TextField_set_text(_t5, (_t6 = RegExp_stringReplace(TextField_get_text(self->_textField), pattern, any_str(""))));
	}
}

/**
 * The color of the background of the text box
 */
uint32_t FlxInputText_get_backgroundColor(FlxInputText *self)
{
	AS3_SELF(self);
	return AS3_NN(TextField *, self->_textField)->backgroundColor;
	return 0;
}

/**
 * @private
 */
void FlxInputText_set_backgroundColor(FlxInputText *self, uint32_t Color)
{
	AS3_SELF(self);
	AS3_NN(TextField *, self->_textField)->backgroundColor = Color;
}

/**
 * The color of the border around the text box.
 */
uint32_t FlxInputText_get_borderColor(FlxInputText *self)
{
	AS3_SELF(self);
	return AS3_NN(TextField *, self->_textField)->borderColor;
	return 0;
}

/**
 * @private
 */
void FlxInputText_set_borderColor(FlxInputText *self, uint32_t Color)
{
	AS3_SELF(self);
	AS3_NN(TextField *, self->_textField)->borderColor = Color;
}

/**
 * Whether the textbox has a background.
 */
bool FlxInputText_get_backgroundVisible(FlxInputText *self)
{
	AS3_SELF(self);
	return AS3_NN(TextField *, self->_textField)->background;
	return false;
}

/**
 * @private
 */
void FlxInputText_set_backgroundVisible(FlxInputText *self, bool Enabled)
{
	AS3_SELF(self);
	AS3_NN(TextField *, self->_textField)->background = Enabled;
}

/**
 * Whether the textbox has a border.
 */
bool FlxInputText_get_borderVisible(FlxInputText *self)
{
	AS3_SELF(self);
	return AS3_NN(TextField *, self->_textField)->border;
	return false;
}

/**
 * @private
 */
void FlxInputText_set_borderVisible(FlxInputText *self, bool Enabled)
{
	AS3_SELF(self);
	AS3_NN(TextField *, self->_textField)->border = Enabled;
}

/**
 * The read-only flash object text field, compare this to
 * stage.focus to see if this text box is selected.
 */
TextField *FlxInputText_get_textField(FlxInputText *self)
{
	AS3_SELF(self);
	return self->_textField;
	return NULL;
}

/**
 * Set the maximum length for the field (e.g. "3"
 * for Arcade type hi-score initials)
 * @param	Length		The maximum length. 0 means unlimited.
 */
void FlxInputText_setMaxLength(FlxInputText *self, uint32_t Length)
{
	AS3_SELF(self);
	AS3_NN(TextField *, self->_textField)->maxChars = (int32_t)(Length);
}

bool FlxInputText_inited;
void FlxInputText_static_init(void)
{
	if (FlxInputText_inited)
		return;
	FlxInputText_inited = true;
	FlxText_static_init();
}
