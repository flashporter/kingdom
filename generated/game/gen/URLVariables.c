/* flash/net/URLVariables.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef URLVariables_gcRefs[] = {
	{(uint16_t)offsetof(URLVariables, _dyn), 0},
};
const As3Class URLVariables_class = {
	"URLVariables", NULL, NULL,
	.gcRefs = URLVariables_gcRefs,
	.gcRefCount = 1,
};

URLVariables *URLVariables_new(const char *source)
{
	URLVariables *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &URLVariables_class;
	URLVariables_fields((URLVariables *)self);
	URLVariables_ctor(self, source);
	return self;
}

void URLVariables_ctor(URLVariables *self, const char *source)
{
	if (source != NULL) {
		URLVariables_decode((URLVariables *)self, source);
	}
}

void URLVariables_decode(URLVariables *self, const char *source)
{
	As3List *pairs = NULL;
	int32_t i = 0;
	const char *pair = NULL;
	int32_t eq = 0;
	const char *name = NULL;
	const char *value = NULL;
	Any old = ANY_UNDEF;
	AS3_SELF(self);
	pairs = as3_str_split(AS3_NN(const char *, source), "&", 0x7fffffff);
	for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, pairs))); i++) {
		pair = any_coerce_str(List_get(pairs, i));
		if (as3_strlen(AS3_NN(const char *, pair)) == 0) {
			continue;
		}
		eq = as3_str_indexOf(AS3_NN(const char *, pair), "=", 0);
		if (eq < 0) {
			as3_throw(any_obj(Error_new("Error #2101: The String passed to URLVariables.decode() must be a URL-encoded query string containing name/value pairs.", 2101)));
		}
		/* %XX as UTF-8 (unescape read each byte as a character: %C3%BC was "Ã¼"; audit, T_AuditLib) */
		name = pkgfn_decodeURIComponent_call(List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, as3_str_substring(AS3_NN(const char *, pair), 0, eq)), "+", 0x7fffffff)), " "));
		value = pkgfn_decodeURIComponent_call(List_join(AS3_NN(As3List *, as3_str_split(AS3_NN(const char *, as3_str_substring(AS3_NN(const char *, pair), (Number)(((int64_t)eq + 1)), 0x7fffffff)), "+", 0x7fffffff)), " "));
		old = dyn_index_in(NULL, any_obj(self), any_str(name));
		if (any_strict_eq(old, ANY_UNDEF)) {
			dyn_index_set_in(NULL, any_obj(self), any_str(name), any_str(value));
		} else if (as3_is(any_to_inst(old), &As3List_class)) {
			List_push(AS3_NN(As3List *, ((As3List *)as3_as(any_to_inst(old), &As3List_class))), any_str(value));
		} else {
			dyn_index_set_in(NULL, any_obj(self), any_str(name), any_obj(LIST(old, any_str(value))));
		}
	}
}

const char *URLVariables_toString(URLVariables *self)
{
	As3List *out = NULL;
	const char *k = NULL;
	Any v = ANY_UNDEF;
	int32_t i = 0;
	uint32_t _i1;
	As3List *_l1;
	AS3_SELF(self);
	out = List_new();
	for (_l1 = any_keys(any_obj(self)), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		k = any_coerce_str(List_get(_l1, _i1));
		v = dyn_index_in(NULL, any_obj(self), any_str(k));
		if (as3_is(any_to_inst(v), &As3List_class)) {
			for (i = 0; (int64_t)i < (int64_t)(List_length(AS3_NN(As3List *, ((As3List *)as3_as(any_to_inst(v), &As3List_class))))); i++) {
				List_push(AS3_NN(As3List *, out), any_str(AS3_CAT(pkgfn_encodeURIComponent_call(k), "=", pkgfn_encodeURIComponent_call(any_String(dyn_index_in(NULL, v, any_num(i)))))));
			}
		} else {
			List_push(AS3_NN(As3List *, out), any_str(AS3_CAT(pkgfn_encodeURIComponent_call(k), "=", pkgfn_encodeURIComponent_call(any_String(v)))));
		}
	}
	return List_join(AS3_NN(As3List *, out), "&");
	return NULL;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void URLVariables_fields(URLVariables *self)
{
}

void URLVariables_static_init(void)
{
}
