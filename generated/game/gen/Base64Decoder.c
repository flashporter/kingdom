/* mochi/as3/Base64Decoder.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const Number _table2[256] = {
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 62, 64, 64, 64, 63,
	52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 64, 64, 64, 64, 64, 64,
	64, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14,
	15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 64, 64, 64, 64, 64,
	64, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
	41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
	64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64, 64,
};

Number Base64Decoder_ESCAPE_CHAR_CODE = 61;
As3List *Base64Decoder_inverse;

static const As3GcRef Base64Decoder_gcRefs[] = {
	{(uint16_t)offsetof(Base64Decoder, data), 0},
	{(uint16_t)offsetof(Base64Decoder, work), 0},
};
const As3Class Base64Decoder_class = {
	"Base64Decoder", NULL, (void *(*)(void))Base64Decoder_new,
	.gcRefs = Base64Decoder_gcRefs,
	.gcRefCount = 2,
};

Base64Decoder *Base64Decoder_new(void)
{
	if (!Base64Decoder_inited)
		Base64Decoder_static_init();
	Base64Decoder *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Base64Decoder_class;
	self->count = 0;
	self->filled = 0;
	Base64Decoder_ctor(self);
	return self;
}

/* -------------------------------------------------------------------------- */
/* Constructor */
/* -------------------------------------------------------------------------- */
/**
 * Constructor.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
void Base64Decoder_ctor(Base64Decoder *self)
{
	AS3_STORE_FIELD(As3List *, self, self->work, LIST(any_num(0), any_num(0), any_num(0), any_num(0)));
	/* super() */ (void)0;
	AS3_STORE_FIELD(As3Bytes *, self, self->data, As3Bytes_new());
}

/* -------------------------------------------------------------------------- */
/* Methods */
/* -------------------------------------------------------------------------- */
/**
 * Decodes a Base64 encoded String and adds the result to an internal
 * buffer. Subsequent calls to this method add on to the internal
 * buffer. After all data have been encoded, call <code>toByteArray()</code>
 * to obtain a decoded <code>flash.utils.ByteArray</code>.
 *
 * @param encoded The Base64 encoded String to decode.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
void Base64Decoder_decode(Base64Decoder *self, const char *encoded)
{
	uint32_t i = 0;
	Number c = NAN;
	As3List *_t1;
	int32_t _t2;
	int32_t _t3;
	As3List *_t4;
	int32_t _t5;
	Any _t6;
	AS3_SELF(self);
	for (i = 0; (int64_t)i < (int64_t)(as3_strlen(AS3_NN(const char *, encoded))); ++i) {
		c = as3_str_charCodeAt(AS3_NN(const char *, encoded), (Number)(i));
		if (c == Base64Decoder_ESCAPE_CHAR_CODE) {
			_t1 = self->work, _t2 = self->count++, _t3 = (-1), List_set(_t1, _t2, any_num(_t3));
		} else if (!any_eq(List_get(Base64Decoder_inverse, AS3_INT(c)), any_num(64))) {
			_t4 = self->work, _t5 = self->count++, _t6 = List_get(Base64Decoder_inverse, AS3_INT(c)), List_set(_t4, _t5, _t6);
		} else {
			continue;
		}
		if (self->count == 4) {
			self->count = 0;
			As3Bytes_writeByte(self->data, ((((int32_t)((uint32_t)(AS3_INT(any_to_num(List_get(self->work, 0)))) << (2 & 31)))) | (AS3_SAR(((AS3_INT(any_to_num(List_get(self->work, 1))) & 0xFF)), 4))));
			self->filled++;
			if (any_eq(List_get(self->work, 2), any_num((-1)))) {
				break;
			}
			As3Bytes_writeByte(self->data, ((((int32_t)((uint32_t)(AS3_INT(any_to_num(List_get(self->work, 1)))) << (4 & 31)))) | (AS3_SAR(((AS3_INT(any_to_num(List_get(self->work, 2))) & 0xFF)), 2))));
			self->filled++;
			if (any_eq(List_get(self->work, 3), any_num((-1)))) {
				break;
			}
			As3Bytes_writeByte(self->data, ((((int32_t)((uint32_t)(AS3_INT(any_to_num(List_get(self->work, 2)))) << (6 & 31)))) | AS3_INT(any_to_num(List_get(self->work, 3)))));
			self->filled++;
		}
	}
}

/**
 * @private
 */
As3Bytes *Base64Decoder_drain(Base64Decoder *self)
{
	As3Bytes *result = NULL;
	uint32_t oldPosition = 0;
	AS3_SELF(self);
	result = As3Bytes_new();
	oldPosition = AS3_NN(As3Bytes *, self->data)->position;
	AS3_NN(As3Bytes *, self->data)->position = 0;
	/* technically, shouldn't need to set this, but carrying over from previous implementation */
	As3Bytes_writeBytes(result, self->data, 0, AS3_NN(As3Bytes *, self->data)->length);
	AS3_NN(As3Bytes *, self->data)->position = oldPosition;
	AS3_NN(As3Bytes *, result)->position = 0;
	self->filled = 0;
	return result;
	return NULL;
}

/**
 * @private
 */
As3Bytes *Base64Decoder_flush(Base64Decoder *self)
{
	const char *message = NULL;
	AS3_SELF(self);
	if (self->count > 0) {
		message = AS3_CAT("partialBlockDropped [", as3_num_str(self->count), "]");
		as3_throw(any_obj(Error_new(message, 0)));
	}
	return Base64Decoder_drain((Base64Decoder *)self);
	return NULL;
}

/**
 * Clears all buffers and resets the decoder to its initial state.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
void Base64Decoder_reset(Base64Decoder *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3Bytes *, self, self->data, As3Bytes_new());
	self->count = 0;
	self->filled = 0;
}

/**
 * Returns the current buffer as a decoded <code>flash.utils.ByteArray</code>.
 * Note that calling this method also clears the buffer and resets the
 * decoder to its initial state.
 *
 * @return The decoded <code>flash.utils.ByteArray</code>.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
As3Bytes *Base64Decoder_toByteArray(Base64Decoder *self)
{
	As3Bytes *result = NULL;
	AS3_SELF(self);
	result = Base64Decoder_flush((Base64Decoder *)self);
	Base64Decoder_reset((Base64Decoder *)self);
	return result;
	return NULL;
}

bool Base64Decoder_inited;
void Base64Decoder_static_init(void)
{
	if (Base64Decoder_inited)
		return;
	Base64Decoder_inited = true;
	Base64Decoder_inverse = List_ofNums(_table2, 256);
}

