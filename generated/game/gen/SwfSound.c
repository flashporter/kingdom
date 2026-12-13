/* flash/media/SwfSound.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class SwfSound_class = {
	"SwfSound", NULL, NULL,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

SwfSound *SwfSound_new(int32_t id, int32_t loops)
{
	SwfSound *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SwfSound_class;
	SwfSound_fields((SwfSound *)self);
	SwfSound_ctor(self, id, loops);
	return self;
}

void SwfSound_ctor(SwfSound *self, int32_t id, int32_t loops)
{
	self->_id = id;
	self->_loops = loops;
}

void SwfSound_start(SwfSound *self)
{
	SoundTransform *t = NULL;
	int32_t voice = 0;
	AS3_SELF(self);
	t = SoundTransform_new(1, 0);
	voice = SoundBackend_play(self->_id, 0, self->_loops, AS3_NN(SoundTransform *, ((SoundMixer_inited ? (void)0 : SoundMixer_static_init()), SoundMixer_get_soundTransform()))->volume, 0);
	if (voice >= 0) {
		(SoundChannel_inited ? (void)0 : SoundChannel_static_init()), SoundChannel_start(voice, t);
	}
}

/* a module whose song port.py made ready (tools/as2c/players.py): played, true */
bool SwfSound_prepared(As3Bytes *b, bool again)
{
	int32_t id = 0;
	id = SoundBackend_prepared(b);
	if (id < 0) {
		return false;
	}
	SwfSound_start((SwfSound *)(SwfSound_new(id, (again ? 65534 : 0))));
	return true;
	return false;
}

const char *SwfSound_toString(SwfSound *self)
{
	AS3_SELF(self);
	return AS3_CAT("sound of ", as3_num_str(AS3_INT((SoundBackend_length(self->_id) + 0.5))), " ms, again ", as3_num_str(self->_loops));
	return NULL;
}

uint32_t SwfSound_u16(As3Bytes *b, uint32_t at)
{
	return AS3_UINT((As3Bytes_get(b, (int32_t)(at)) | (((int32_t)((uint32_t)(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)at + 1)))) << (8 & 31))))));
	return 0;
}

uint32_t SwfSound_u32(As3Bytes *b, uint32_t at)
{
	return AS3_UINT((((As3Bytes_get(b, (int32_t)(at)) | (((int32_t)((uint32_t)(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)at + 1)))) << (8 & 31))))) | (((int32_t)((uint32_t)(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)at + 2)))) << (16 & 31))))) | (((int32_t)((uint32_t)(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)at + 3)))) << (24 & 31))))));
	return 0;
}

/* the sounds to start (empty: none), their samples copied. Read by place: the array's position stays */
As3List *SwfSound_read(As3Bytes *volatile b)
{
	As3List *volatile found = NULL;
	As3Bytes *volatile body = NULL;
	found = List_new();
	if (((((b == NULL) || ((int64_t)(AS3_NN(As3Bytes *, b)->length) < (int64_t)21)) || (As3Bytes_get(b, 1) != 0x57)) || (As3Bytes_get(b, 2) != 0x53)) || (((As3Bytes_get(b, 0) != 0x46) && (As3Bytes_get(b, 0) != 0x43)))) {
		return found;
	}
	/* not FWS, CWS */
	if (As3Bytes_get(b, 0) == 0x43) {
		body = As3Bytes_new();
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
				return found;
			}
			else
				_try1_pass = true; /* no catch for this error: on to the next try, after finally */
			if (_try1_pass)
				as3_throw(_try1.error);
		}
		return SwfSound_tags(body, 0, found);
	}
	return SwfSound_tags(b, 8, found);
	return NULL;
}

As3List *SwfSound_tags(As3Bytes *b, uint32_t at, As3List *found)
{
	Any defined = ANY_NULL;
	uint32_t head = 0;
	uint32_t tag = 0;
	uint32_t size = 0;
	uint32_t info = 0;
	uint32_t loops = 0;
	uint32_t p = 0;
	As3List *where = NULL;
	int32_t id = 0;
	uint32_t _t1;
	Number _t2;
	Number _t3;
	Number _t4;
	Any _t5;
	uint32_t _t6;
	As3List *_t7;
	Any _t8;
	uint32_t _t9;
	Number _t10;
	Any _t11;
	uint32_t _t12;
	Number _t13;
	if ((int64_t)(AS3_NN(As3Bytes *, b)->length) < (int64_t)((int64_t)at + 9)) {
		return found;
	}
	_t2 = (_t1 = at, ((int64_t)_t1 + ((int64_t)(AS3_UINT(((Number)(((5 + ((Number)4 * (AS3_SAR(As3Bytes_get(b, (int32_t)(at)), 3)))) + 7)) / 8))) + 4))), at = AS3_UINT(_t2), _t2;
	/* the size (RECT), the frame rate and count */
	defined = any_obj(Dict_new());
	/* the sound's number -> where its tag is */
	while ((int64_t)((int64_t)at + 2) <= (int64_t)(AS3_NN(As3Bytes *, b)->length)) {
		head = SwfSound_u16(b, at);
		tag = AS3_UINT(AS3_SAR((int32_t)(head), 6));
		size = AS3_UINT(((int32_t)(head) & 63));
		_t3 = ((int64_t)at + 2), at = AS3_UINT(_t3), _t3;
		if ((int64_t)size == (int64_t)63) {
			if ((int64_t)((int64_t)at + 4) > (int64_t)(AS3_NN(As3Bytes *, b)->length)) {
				break;
			}
			size = SwfSound_u32(b, at);
			_t4 = ((int64_t)at + 4), at = AS3_UINT(_t4), _t4;
		}
		if ((((int64_t)tag == (int64_t)0) || ((int64_t)tag == (int64_t)1)) || ((int64_t)size > (int64_t)((int64_t)(AS3_NN(As3Bytes *, b)->length) - at))) {
			break;
		}
		/* End, ShowFrame, or not a SWF's tag */
		if (((int64_t)tag == (int64_t)14) && ((int64_t)size >= (int64_t)7)) {
			_t5 = defined, _t6 = SwfSound_u16(b, at), _t7 = LIST(any_num(at), any_num(size)), dyn_index_set_in(&SwfSound_class, _t5, any_num(_t6), any_obj(_t7));
		}
		if ((((int64_t)tag == (int64_t)15) && ((int64_t)size >= (int64_t)3)) && !any_eq((_t8 = defined, _t9 = SwfSound_u16(b, at), dyn_index_in(&SwfSound_class, _t8, any_num(_t9))), ANY_UNDEF)) {
			info = AS3_UINT(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)at + 2))));
			loops = 1;
			p = (uint32_t)(((int64_t)at + 3));
			_t10 = ((int64_t)p + ((int64_t)(((((int32_t)(info) & 1) != 0) ? 4 : 0)) + (((((int32_t)(info) & 2) != 0) ? 4 : 0)))), p = AS3_UINT(_t10), _t10;
			if (((((int32_t)(info) & 4)) != 0) && (((int64_t)p + 2) <= ((int64_t)at + size))) {
				loops = SwfSound_u16(b, p);
			}
			where = ((As3List *)any_to_obj((_t11 = defined, _t12 = SwfSound_u16(b, at), dyn_index_in(&SwfSound_class, _t11, any_num(_t12)))));
			id = (((((int32_t)(info) & 32)) != 0) ? (-1) : SwfSound_make(b, AS3_UINT(any_to_num(List_get(where, 0))), AS3_UINT(any_to_num(List_get(where, 1)))));
			/* 32: it stops the sound */
			if (id >= 0) {
				List_push(AS3_NN(As3List *, found), any_obj(SwfSound_new(id, AS3_INT((((int64_t)loops > (int64_t)1) ? (Number)(((int64_t)loops - 1)) : 0)))));
			}
		}
		_t13 = ((int64_t)at + size), at = AS3_UINT(_t13), _t13;
	}
	return found;
	return NULL;
}

/* DefineSound: number (2), format (4 bits) rate (2) 16 bit (1) stereo (1), samples (4), the data */
int32_t SwfSound_make(As3Bytes *b, uint32_t at, uint32_t size)
{
	uint32_t how = 0;
	uint32_t format = 0;
	int32_t bits = 0;
	int32_t channels = 0;
	int32_t rate = 0;
	Number bytes = NAN;
	As3Bytes *_t1;
	uint32_t _t2;
	uint32_t _t3;
	how = AS3_UINT(As3Bytes_get(b, (int32_t)(uint32_t)(((int64_t)at + 2))));
	format = AS3_UINT(AS3_SAR((int32_t)(how), 4));
	if (((int64_t)format != (int64_t)0) && ((int64_t)format != (int64_t)3)) {
		return (-1);
	}
	bits = (((((int32_t)(how) & 2)) != 0) ? 16 : 8);
	channels = (int32_t)(uint32_t)(((int64_t)(((int32_t)(how) & 1)) + 1));
	rate = AS3_INT(any_to_num(List_get(LIST(any_num(5512), any_num(11025), any_num(22050), any_num(44100)), ((AS3_SAR((int32_t)(how), 2)) & 3))));
	bytes = Math_min((Number)(((int64_t)size - 7)), ((Number)(((Number)(SwfSound_u32(b, (uint32_t)(((int64_t)at + 3)))) * channels) * bits) / 8));
	return (_t1 = b, _t2 = (uint32_t)(((int64_t)at + 7)), _t3 = AS3_UINT(bytes), SoundBackend_fromBytes(_t1, _t2, _t3, bits, channels, rate));
	return 0;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void SwfSound_fields(SwfSound *self)
{
}

void SwfSound_static_init(void)
{
}
