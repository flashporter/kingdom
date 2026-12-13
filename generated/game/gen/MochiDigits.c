/* mochi/as3/MochiDigits.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef MochiDigits_gcRefs[] = {
	{(uint16_t)offsetof(MochiDigits, Sibling), 0},
};
const As3Class MochiDigits_class = {
	"MochiDigits", NULL, NULL,
	.gcRefs = MochiDigits_gcRefs,
	.gcRefCount = 1,
};

MochiDigits *MochiDigits_new(Number digit, uint32_t index_)
{
	MochiDigits *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &MochiDigits_class;
	self->Fragment = NAN;
	self->Encoder = NAN;
	MochiDigits_ctor(self, digit, index_);
	return self;
}

/**
 * Method: MochiDigits
 * Construct and initialize the value of a MochiDigit
 * @param   digit: initialization value
 * @param   index: internal use only
 */
void MochiDigits_ctor(MochiDigits *self, Number digit, uint32_t index_)
{
	self->Encoder = 0;
	MochiDigits_setValue((MochiDigits *)self, digit, index_);
}

Number MochiDigits_get_value(MochiDigits *self)
{
	AS3_SELF(self);
	return as3_str_num(MochiDigits_toString((MochiDigits *)self));
	return NAN;
}

void MochiDigits_set_value(MochiDigits *self, Number v)
{
	AS3_SELF(self);
	MochiDigits_setValue((MochiDigits *)self, v, 0);
}

/**
 * Method: add
 * Increments the stored value by a specified amount
 * @param   inc: Value to add to the stored variable
 */
void MochiDigits_addValue(MochiDigits *self, Number inc)
{
	AS3_SELF(self);
	MochiDigits_set_value((MochiDigits *)self, (MochiDigits_get_value(self) + inc));
}

/**
 * Method: setValue
 * Resets the stored value
 * @param   digit: initialization value
 * @param   index: internal use only
 */
void MochiDigits_setValue(MochiDigits *self, Number digit, uint32_t index_)
{
	const char *s = NULL;
	AS3_SELF(self);
	s = as3_num_toString(digit, 10);
	self->Fragment = (AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, s), (Number)(index_++))) ^ AS3_INT(self->Encoder));
	if ((int64_t)index_ < (int64_t)(as3_strlen(AS3_NN(const char *, s)))) {
		AS3_STORE_FIELD(MochiDigits *, self, self->Sibling, MochiDigits_new(digit, index_));
	} else {
		AS3_STORE_FIELD(MochiDigits *, self, self->Sibling, NULL);
	}
	MochiDigits_reencode((MochiDigits *)self);
}

/**
 * Method: reencode
 * Reencodes the stored number without changing its value
 */
void MochiDigits_reencode(MochiDigits *self)
{
	uint32_t newEncode = 0;
	AS3_SELF(self);
	newEncode = AS3_UINT(AS3_INT((0x7FFFFFFF * Math_random())));
	self->Fragment = (AS3_INT(self->Fragment) ^ ((int32_t)(newEncode) ^ AS3_INT(self->Encoder)));
	self->Encoder = (Number)(newEncode);
}

/**
 * Method: toString
 * Returns the stored number as a formatted string
 */
const char *MochiDigits_toString(MochiDigits *self)
{
	const char *s = NULL;
	As3StrOwn s_own = {0};
	AS3_SELF(self);
	s = as3_fromCharCode((AS3_INT(self->Fragment) ^ AS3_INT(self->Encoder)));
	if (self->Sibling != NULL) {
		s = AS3_CAT_OWN(&s_own, s, MochiDigits_toString((MochiDigits *)self->Sibling));
	}
	return s;
	return NULL;
}

void MochiDigits_static_init(void)
{
}
