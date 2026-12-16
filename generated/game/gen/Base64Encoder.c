/* mochi/as3/Base64Encoder.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */

static const Number _table3[64] = {
	65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80,
	81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 97, 98, 99, 100, 101, 102,
	103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118,
	119, 120, 121, 122, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 43, 47,
};

const char *Base64Encoder_CHARSET_UTF_8 = "UTF-8";
int32_t Base64Encoder_newLine = 10;
uint32_t Base64Encoder_MAX_BUFFER_SIZE = 32767;
Number Base64Encoder_ESCAPE_CHAR_CODE = 61;
As3List *Base64Encoder_ALPHABET_CHAR_CODES;

static const As3GcRef Base64Encoder_gcRefs[] = {
	{(uint16_t)offsetof(Base64Encoder, _buffers), 0},
	{(uint16_t)offsetof(Base64Encoder, _work), 0},
};
const As3Class Base64Encoder_class = {
	"Base64Encoder", NULL, (void *(*)(void))Base64Encoder_new,
	.gcRefs = Base64Encoder_gcRefs,
	.gcRefCount = 2,
};

Base64Encoder *Base64Encoder_new(void)
{
	if (!Base64Encoder_inited)
		Base64Encoder_static_init();
	Base64Encoder *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Base64Encoder_class;
	self->insertNewLines = true;
	Base64Encoder_ctor(self);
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
void Base64Encoder_ctor(Base64Encoder *self)
{
	AS3_STORE_FIELD(As3List *, self, self->_work, LIST(any_num(0), any_num(0), any_num(0)));
	/* super() */ (void)0;
	Base64Encoder_reset((Base64Encoder *)self);
}

/* -------------------------------------------------------------------------- */
/* Public Methods */
/* -------------------------------------------------------------------------- */
/**
 * @private
 */
const char *Base64Encoder_drain(Base64Encoder *self)
{
	const char *result = NULL;
	uint32_t i = 0;
	As3List *buffer = NULL;
	AS3_SELF(self);
	result = "";
	for (i = 0; i < AS3_NN(As3List *, self->_buffers)->length; i++) {
		buffer = (As3List *)as3_as(any_to_inst(List_get(self->_buffers, (int32_t)(i))), &As3List_class);
		result = AS3_CAT(as3_str_add_any(result, dyn_callv_site(&_dx1, &Base64Encoder_class, as3_fromCharCode_value(), "apply", 2, (Any[]){any_obj(NULL), any_obj(buffer)})));
	}
	AS3_STORE_FIELD(As3List *, self, self->_buffers, List_new());
	List_push(AS3_NN(As3List *, self->_buffers), any_obj(List_new()));
	return result;
	return NULL;
}

/**
 * Encodes the characters of a String in Base64 and adds the result to
 * an internal buffer. Subsequent calls to this method add on to the
 * internal buffer. After all data have been encoded, call
 * <code>toString()</code> to obtain a Base64 encoded String.
 *
 * @param data The String to encode.
 * @param offset The character position from which to start encoding.
 * @param length The number of characters to encode from the offset.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
void Base64Encoder_encode(Base64Encoder *self, const char *data, uint32_t offset, uint32_t length)
{
	uint32_t currentIndex = 0;
	uint32_t endIndex = 0;
	As3List *_t1;
	uint32_t _t2;
	Number _t3;
	AS3_SELF(self);
	if ((int64_t)length == (int64_t)0) {
		length = AS3_UINT(as3_strlen(AS3_NN(const char *, data)));
	}
	currentIndex = offset;
	endIndex = (uint32_t)(((int64_t)offset + length));
	if ((int64_t)endIndex > (int64_t)(as3_strlen(AS3_NN(const char *, data)))) {
		endIndex = AS3_UINT(as3_strlen(AS3_NN(const char *, data)));
	}
	while (currentIndex < endIndex) {
		_t1 = self->_work, _t2 = self->_count, _t3 = as3_str_charCodeAt(AS3_NN(const char *, data), (Number)(currentIndex)), List_set(_t1, (int32_t)(_t2), any_num(_t3));
		self->_count++;
		if ((self->_count == AS3_NN(As3List *, self->_work)->length) || (((int64_t)endIndex - currentIndex) == 1)) {
			Base64Encoder_encodeBlock((Base64Encoder *)self);
			self->_count = 0;
			List_set(self->_work, 0, any_num(0));
			List_set(self->_work, 1, any_num(0));
			List_set(self->_work, 2, any_num(0));
		}
		currentIndex++;
	}
}

/**
 * Encodes the UTF-8 bytes of a String in Base64 and adds the result to an
 * internal buffer. The UTF-8 information does not contain a length prefix.
 * Subsequent calls to this method add on to the internal buffer. After all
 * data have been encoded, call <code>toString()</code> to obtain a Base64
 * encoded String.
 *
 * @param data The String to encode.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
void Base64Encoder_encodeUTFBytes(Base64Encoder *self, const char *data)
{
	As3Bytes *bytes = NULL;
	AS3_SELF(self);
	bytes = As3Bytes_new();
	As3Bytes_writeUTFBytes(bytes, data);
	AS3_NN(As3Bytes *, bytes)->position = 0;
	Base64Encoder_encodeBytes((Base64Encoder *)self, bytes, 0, 0);
}

/**
 * Encodes a ByteArray in Base64 and adds the result to an internal buffer.
 * Subsequent calls to this method add on to the internal buffer. After all
 * data have been encoded, call <code>toString()</code> to obtain a
 * Base64 encoded String.
 *
 * @param data The ByteArray to encode.
 * @param offset The index from which to start encoding.
 * @param length The number of bytes to encode from the offset.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
void Base64Encoder_encodeBytes(Base64Encoder *self, As3Bytes *data, uint32_t offset, uint32_t length)
{
	uint32_t oldPosition = 0;
	uint32_t currentIndex = 0;
	uint32_t endIndex = 0;
	AS3_SELF(self);
	if ((int64_t)length == (int64_t)0) {
		length = AS3_NN(As3Bytes *, data)->length;
	}
	oldPosition = AS3_NN(As3Bytes *, data)->position;
	AS3_NN(As3Bytes *, data)->position = offset;
	currentIndex = offset;
	endIndex = (uint32_t)(((int64_t)offset + length));
	if (endIndex > AS3_NN(As3Bytes *, data)->length) {
		endIndex = AS3_NN(As3Bytes *, data)->length;
	}
	while (currentIndex < endIndex) {
		List_set(self->_work, (int32_t)(self->_count), any_num(As3Bytes_get(data, (int32_t)(currentIndex))));
		self->_count++;
		if ((self->_count == AS3_NN(As3List *, self->_work)->length) || (((int64_t)endIndex - currentIndex) == 1)) {
			Base64Encoder_encodeBlock((Base64Encoder *)self);
			self->_count = 0;
			List_set(self->_work, 0, any_num(0));
			List_set(self->_work, 1, any_num(0));
			List_set(self->_work, 2, any_num(0));
		}
		currentIndex++;
	}
	AS3_NN(As3Bytes *, data)->position = oldPosition;
}

/**
 * @private
 */
const char *Base64Encoder_flush(Base64Encoder *self)
{
	const char *result = NULL;
	AS3_SELF(self);
	if ((int64_t)self->_count > (int64_t)0) {
		Base64Encoder_encodeBlock((Base64Encoder *)self);
	}
	result = Base64Encoder_drain((Base64Encoder *)self);
	Base64Encoder_reset((Base64Encoder *)self);
	return result;
	return NULL;
}

/**
 * Clears all buffers and resets the encoder to its initial state.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
void Base64Encoder_reset(Base64Encoder *self)
{
	AS3_SELF(self);
	AS3_STORE_FIELD(As3List *, self, self->_buffers, List_new());
	List_push(AS3_NN(As3List *, self->_buffers), any_obj(List_new()));
	self->_count = 0;
	self->_line = 0;
	List_set(self->_work, 0, any_num(0));
	List_set(self->_work, 1, any_num(0));
	List_set(self->_work, 2, any_num(0));
}

/**
 * Returns the current buffer as a Base64 encoded String. Note that
 * calling this method also clears the buffer and resets the
 * encoder to its initial state.
 *
 * @return The Base64 encoded String.
 *
 *  @langversion 3.0
 *  @playerversion Flash 9
 *  @playerversion AIR 1.1
 *  @productversion Flex 3
 */
const char *Base64Encoder_toString(Base64Encoder *self)
{
	AS3_SELF(self);
	return Base64Encoder_flush((Base64Encoder *)self);
	return NULL;
}

/* -------------------------------------------------------------------------- */
/* Private Methods */
/* -------------------------------------------------------------------------- */
/**
 * @private
 */
void Base64Encoder_encodeBlock(Base64Encoder *self)
{
	As3List *currentBuffer = NULL;
	Number _t1;
	AS3_SELF(self);
	currentBuffer = (As3List *)as3_as(any_to_inst(List_get(self->_buffers, (int32_t)(uint32_t)(((int64_t)(AS3_NN(As3List *, self->_buffers)->length) - 1)))), &As3List_class);
	if (AS3_NN(As3List *, currentBuffer)->length >= Base64Encoder_MAX_BUFFER_SIZE) {
		currentBuffer = List_new();
		List_push(AS3_NN(As3List *, self->_buffers), any_obj(currentBuffer));
	}
	List_push(AS3_NN(As3List *, currentBuffer), List_get(Base64Encoder_ALPHABET_CHAR_CODES, AS3_SAR(((AS3_INT(any_to_num(List_get(self->_work, 0))) & 0xFF)), 2)));
	List_push(AS3_NN(As3List *, currentBuffer), List_get(Base64Encoder_ALPHABET_CHAR_CODES, ((((int32_t)((uint32_t)((AS3_INT(any_to_num(List_get(self->_work, 0))) & 0x03)) << (4 & 31)))) | (AS3_SAR(((AS3_INT(any_to_num(List_get(self->_work, 1))) & 0xF0)), 4)))));
	if ((int64_t)self->_count > (int64_t)1) {
		List_push(AS3_NN(As3List *, currentBuffer), List_get(Base64Encoder_ALPHABET_CHAR_CODES, ((((int32_t)((uint32_t)((AS3_INT(any_to_num(List_get(self->_work, 1))) & 0x0F)) << (2 & 31)))) | (AS3_SAR(((AS3_INT(any_to_num(List_get(self->_work, 2))) & 0xC0)), 6)))));
	} else {
		List_push(AS3_NN(As3List *, currentBuffer), any_num(Base64Encoder_ESCAPE_CHAR_CODE));
	}
	if ((int64_t)self->_count > (int64_t)2) {
		List_push(AS3_NN(As3List *, currentBuffer), List_get(Base64Encoder_ALPHABET_CHAR_CODES, (AS3_INT(any_to_num(List_get(self->_work, 2))) & 0x3F)));
	} else {
		List_push(AS3_NN(As3List *, currentBuffer), any_num(Base64Encoder_ESCAPE_CHAR_CODE));
	}
	if (self->insertNewLines) {
		if (((_t1 = ((int64_t)self->_line + 4), self->_line = AS3_UINT(_t1), _t1)) == 76) {
			List_push(AS3_NN(As3List *, currentBuffer), any_num(Base64Encoder_newLine));
			self->_line = 0;
		}
	}
}

bool Base64Encoder_inited;
void Base64Encoder_static_init(void)
{
	if (Base64Encoder_inited)
		return;
	Base64Encoder_inited = true;
	Base64Encoder_ALPHABET_CHAR_CODES = List_ofNums(_table3, 64);
}

