/* JSON.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */

As3List *JSON_open;

const As3Class JSON_class = {
	"JSON", NULL, (void *(*)(void))JSON_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

JSON *JSON_new(void)
{
	if (!JSON_inited)
		JSON_static_init();
	JSON *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &JSON_class;
	JSON_fields((JSON *)self);
	JSON_ctor(self);
	return self;
}

void JSON_ctor(JSON *self)
{
}

Any JSON_parse(const char *text, Any reviver)
{
	JSONParser *p = NULL;
	Any value = ANY_UNDEF;
	p = JSONParser_new(text);
	value = JSONParser_value((JSONParser *)p);
	JSONParser_space((JSONParser *)p);
	if (AS3_NN(JSONParser *, p)->at < as3_strlen(AS3_NN(const char *, text))) {
		JSONParser_fail((JSONParser *)p);
	}
	if (!any_is_null(reviver)) {
		return JSON_walk(any_obj(Dict_of(1, "", value)), "", reviver);
	}
	return value;
	return ANY_NULL;
}

Any JSON_walk(Any holder, const char *key, Any reviver)
{
	Any value = ANY_UNDEF;
	const char *k = NULL;
	Any v = ANY_UNDEF;
	uint32_t _i1;
	As3List *_l1;
	value = dyn_index_in(&JSON_class, holder, any_str(key));
	if (!any_is_null(value) && as3_streq(any_typeof(value), "object")) {
		for (_l1 = any_keys(value), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
			k = any_coerce_str(List_get(_l1, _i1));
			v = JSON_walk(value, k, reviver);
			if (any_strict_eq(v, ANY_UNDEF)) {
				dyn_delete(value, any_str(k));
			} else {
				dyn_index_set_in(&JSON_class, value, any_str(k), v);
			}
		}
	}
	return dyn_callv_site(&_dx1, &JSON_class, reviver, "call", 3, (Any[]){holder, any_str(key), value});
	return ANY_UNDEF;
}

const char *JSON_stringify(Any value, Any replacer, Any space)
{
	const char *indent = NULL;
	int32_t i = 0;
	Any out = ANY_UNDEF;
	int32_t _t1;
	indent = "";
	if (any_is_num(space)) {
		for (i = 0; _t1 = i, (_t1 < Math_min(10, AS3_INT(any_to_num(space)))); i++) {
			indent = AS3_CAT(indent, " ");
		}
	} else if (any_is_str(space)) {
		indent = as3_str_substr(AS3_NN(const char *, any_String(space)), 0, 10);
	}
	JSON_open = List_new();
	/* (an error thrown inside the last call left its objects there) */
	out = JSON_write(value, (as3_is(any_to_inst(replacer), &As3Closure_class) ? replacer : any_obj(NULL)), ((As3List *)any_to_obj((as3_is(any_to_inst(replacer), &As3List_class) ? replacer : any_obj(NULL)))), indent, "", any_obj(Dict_of(1, "", value)), "");
	return any_coerce_str((any_strict_eq(out, ANY_UNDEF) ? any_obj(NULL) : out));
	return NULL;
}

const char *JSON_quote(const char *s)
{
	const char *out = NULL;
	int32_t i = 0;
	const char *c = NULL;
	int32_t n = 0;
	const char *h = NULL;
	out = "\"";
	for (i = 0; i < as3_strlen(AS3_NN(const char *, s)); i++) {
		c = as3_str_charAt(AS3_NN(const char *, s), i);
		n = AS3_INT(as3_str_charCodeAt(AS3_NN(const char *, s), i));
		if (as3_streq(c, "\"")) {
			out = AS3_CAT(out, "\\\"");
		} else if (as3_streq(c, "\\")) {
			out = AS3_CAT(out, "\\\\");
		} else if (as3_streq(c, "\n")) {
			out = AS3_CAT(out, "\\n");
		} else if (as3_streq(c, "\r")) {
			out = AS3_CAT(out, "\\r");
		} else if (as3_streq(c, "\t")) {
			out = AS3_CAT(out, "\\t");
		} else if (as3_streq(c, "\010")) {
			out = AS3_CAT(out, "\\b");
		} else if (as3_streq(c, "\014")) {
			out = AS3_CAT(out, "\\f");
		} else if (n < 0x20) {
			h = as3_num_toString(n, 16);
			while (as3_strlen(AS3_NN(const char *, h)) < 4) {
				h = AS3_CAT("0", h);
			}
			out = AS3_CAT(out, AS3_CAT("\\u", h));
		} else {
			out = AS3_CAT(out, c);
		}
	}
	return AS3_CAT(out, "\"");
	return NULL;
}

Any JSON_write(Any value, Any fn, As3List *keys, const char *indent, const char *gap, Any holder, const char *key)
{
	Any text = ANY_UNDEF;
	if (((!any_is_null(value) && as3_streq(any_typeof(value), "object")) && dyn_has_in(AS3_SCOPE_PUBLIC, value, any_str("toJSON"))) && as3_is(any_to_inst(dyn_get_site(&_dx2, &JSON_class, value, "toJSON")), &As3Closure_class)) {
		value = dyn_callv_site(&_dx3, &JSON_class, value, "toJSON", 1, (Any[]){any_str(key)});
	}
	if (!any_is_null(fn)) {
		value = dyn_callv_site(&_dx4, &JSON_class, fn, "call", 3, (Any[]){holder, any_str(key), value});
	}
	if (any_strict_eq(value, any_obj(NULL))) {
		return any_str("null");
	}
	if (any_strict_eq(value, ANY_UNDEF) || as3_is(any_to_inst(value), &As3Closure_class)) {
		return ANY_UNDEF;
	}
	if (any_is_bool(value)) {
		return any_str((any_to_bool(value) ? "true" : "false"));
	}
	if (any_is_num(value)) {
		return any_str((isfinite(any_to_num(value)) ? any_String(value) : "null"));
	}
	if (any_is_str(value)) {
		return any_str(JSON_quote(any_coerce_str(value)));
	}
	/* an object inside itself: TypeError #1129 (it recursed until the stack overflowed: audit, */
	/* T_AuditLib) */
	if (List_indexOf(AS3_NN(As3List *, JSON_open), value) >= 0) {
		as3_throw(any_obj(TypeError_new("Error #1129: Cyclic structure cannot be converted to JSON string.", 1129)));
	}
	List_push(AS3_NN(As3List *, JSON_open), value);
	text = JSON_writeObject(value, fn, keys, indent, gap);
	List_pop(AS3_NN(As3List *, JSON_open));
	return text;
	return ANY_UNDEF;
}

Any JSON_writeObject(Any value, Any fn, As3List *keys, const char *indent, const char *gap)
{
	const char *inner = NULL;
	As3List *parts = NULL;
	int32_t i = 0;
	Any item = ANY_UNDEF;
	As3List *names = NULL;
	const char *k = NULL;
	Any v = ANY_UNDEF;
	Any _t1;
	Any _t2;
	As3List *_t3;
	const char *_t4;
	const char *_t5;
	Any _t6;
	uint32_t _i7;
	As3List *_l7;
	inner = AS3_CAT(gap, indent);
	parts = List_new();
	if (as3_is(any_to_inst(value), &As3List_class)) {
		for (i = 0; i < any_to_num(dyn_get_site(&_dx5, &JSON_class, value, "length")); i++) {
			item = (_t1 = dyn_index_in(&JSON_class, value, any_num(i)), _t2 = fn, _t3 = keys, _t4 = indent, _t5 = inner, _t6 = value, JSON_write(_t1, _t2, _t3, _t4, _t5, _t6, as3_num_str(i)));
			List_push(AS3_NN(As3List *, parts), (any_strict_eq(item, ANY_UNDEF) ? any_str("null") : item));
		}
		if ((int64_t)(AS3_NN(As3List *, parts)->length) == (int64_t)0) {
			return any_str("[]");
		}
		if (as3_streq(indent, "")) {
			return any_str(AS3_CAT("[", List_join(AS3_NN(As3List *, parts), ","), "]"));
		}
		return any_str(AS3_CAT("[\n", inner, List_join(AS3_NN(As3List *, parts), AS3_CAT(",\n", inner)), "\n", gap, "]"));
	}
	names = keys;
	if (names == NULL) {
		names = List_new();
		for (_l7 = any_keys(value), _i7 = 0; _l7 != NULL && _i7 < _l7->length; _i7++) {
			k = any_coerce_str(List_get(_l7, _i7));
			List_push(AS3_NN(As3List *, names), any_str(k));
		}
	}
	for (i = 0; (int64_t)i < (int64_t)(AS3_NN(As3List *, names)->length); i++) {
		v = JSON_write(dyn_index_in(&JSON_class, value, List_get(names, i)), fn, keys, indent, inner, value, any_coerce_str(List_get(names, i)));
		if (!any_strict_eq(v, ANY_UNDEF)) {
			List_push(AS3_NN(As3List *, parts), any_str(AS3_CAT(JSON_quote(any_coerce_str(List_get(names, i))), ((as3_streq(indent, "") ? ":" : ": ")), any_to_str(v))));
		}
	}
	if ((int64_t)(AS3_NN(As3List *, parts)->length) == (int64_t)0) {
		return any_str("{}");
	}
	if (as3_streq(indent, "")) {
		return any_str(AS3_CAT("{", List_join(AS3_NN(As3List *, parts), ","), "}"));
	}
	return any_str(AS3_CAT("{\n", inner, List_join(AS3_NN(As3List *, parts), AS3_CAT(",\n", inner)), "\n", gap, "}"));
	return ANY_UNDEF;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void JSON_fields(JSON *self)
{
}

bool JSON_inited;
void JSON_static_init(void)
{
	if (JSON_inited)
		return;
	JSON_inited = true;
	JSON_open = List_new();
}
