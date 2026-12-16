/* flash/display/SwfHeader.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class SwfHeader_class = {
	"SwfHeader", NULL, (void *(*)(void))SwfHeader_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

SwfHeader *SwfHeader_new(void)
{
	SwfHeader *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SwfHeader_class;
	SwfHeader_fields((SwfHeader *)self);
	SwfHeader_ctor(self);
	return self;
}

void SwfHeader_ctor(SwfHeader *self)
{
}

/* the frame count in a SWF header: "FWS" (plain) or "CWS" (zlib after the 8 header bytes), then a */
/* RECT (5 bits of size, 4 values), frame rate (2 bytes), frame count (2 bytes, little endian). */
/* "ZWS" (LZMA) or anything else: 1. */
int32_t SwfHeader_frames(As3Bytes *volatile b)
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

/* the field initialisers of a library class: run by every X_new before the constructors */
void SwfHeader_fields(SwfHeader *self)
{
}

void SwfHeader_static_init(void)
{
}
