/* flash/display/PngDecoder.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const As3Class PngDecoder_class = {
	"PngDecoder", NULL, (void *(*)(void))PngDecoder_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

PngDecoder *PngDecoder_new(void)
{
	PngDecoder *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PngDecoder_class;
	PngDecoder_fields((PngDecoder *)self);
	PngDecoder_ctor(self);
	return self;
}

void PngDecoder_ctor(PngDecoder *self)
{
}

/* A PNG file -> BitmapData (null: not a PNG, or one this cannot read). Bit depths 1, 2, 4, 8, 16; */
/* grey, RGB, palette (with tRNS), grey + alpha, RGBA; the five row filters; not interlaced (Adam7). */
BitmapData *PngDecoder_decode(As3Bytes *volatile b)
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
			if ((int64_t)len > (int64_t)0) {
				As3Bytes_writeBytes(data, b, start, len);
			}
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
			_t7 = x, _t8 = y, BitmapData_setPixel32((BitmapData *)bd, _t7, _t8, PngDecoder_pngPixel(row, x, ctype, depth, palette, alphas, trnsGrey));
		}
		swap = prev;
		prev = row;
		row = swap;
	}
	return bd;
	return NULL;
}

/* sample number n of a row (depth bits each; 16 bits: the high byte) */
int32_t PngDecoder_pngSample(As3List *row, int32_t n, int32_t depth)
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
	return PngDecoder_ctypeScale(v, depth);
	return 0;
}

int32_t PngDecoder_ctypeScale(int32_t v, int32_t depth)
{
	return AS3_INT(((depth == 1) ? ((Number)v * 255) : ((depth == 2) ? ((Number)v * 85) : ((depth == 4) ? ((Number)v * 17) : v))));
	return 0;
}

uint32_t PngDecoder_pngPixel(As3List *row, int32_t x, int32_t ctype, int32_t depth, As3List *palette, As3List *alphas, int32_t trnsGrey)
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
		g = AS3_INT(any_to_num(((depth == 16) ? List_get(row, AS3_INT(((Number)x * 2))) : any_num(((depth == 8) ? raw : PngDecoder_ctypeScale(raw, depth))))));
		ga = AS3_UINT(((((trnsGrey >= 0) && (raw == trnsGrey))) ? 0 : 255));
		return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(ga) << (24 & 31)))) | (((int32_t)((uint32_t)g << (16 & 31))))) | (((int32_t)((uint32_t)g << (8 & 31))))) | g));
	}
	n = ((ctype == 2) ? 3 : ((ctype == 4) ? 2 : 4));
	s0 = PngDecoder_pngSample(row, AS3_INT(((Number)x * n)), depth);
	s1 = PngDecoder_pngSample(row, AS3_INT((((Number)x * n) + 1)), depth);
	if (ctype == 4) {
		return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(s1)) << (24 & 31)))) | (((int32_t)((uint32_t)s0 << (16 & 31))))) | (((int32_t)((uint32_t)s0 << (8 & 31))))) | s0));
	}
	s2 = PngDecoder_pngSample(row, AS3_INT((((Number)x * n) + 2)), depth);
	s3 = ((ctype == 6) ? PngDecoder_pngSample(row, AS3_INT((((Number)x * n) + 3)), depth) : 255);
	return AS3_UINT(((((((int32_t)((uint32_t)(int32_t)(AS3_UINT(s3)) << (24 & 31)))) | (((int32_t)((uint32_t)s0 << (16 & 31))))) | (((int32_t)((uint32_t)s1 << (8 & 31))))) | s2));
	return 0;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void PngDecoder_fields(PngDecoder *self)
{
}

void PngDecoder_static_init(void)
{
}
