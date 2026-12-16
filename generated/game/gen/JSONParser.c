/* JSONParser.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef JSONParser_gcRefs[] = {
	{(uint16_t)offsetof(JSONParser, text), 0},
};
const As3Class JSONParser_class = {
	"JSONParser", NULL, NULL,
	.gcRefs = JSONParser_gcRefs,
	.gcRefCount = 1,
};

JSONParser *JSONParser_new(const char *text)
{
	JSONParser *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &JSONParser_class;
	JSONParser_fields((JSONParser *)self);
	JSONParser_ctor(self, text);
	return self;
}

void JSONParser_ctor(JSONParser *self, const char *text)
{
	AS3_STORE_FIELD(const char *, self, self->text, ((text == NULL) ? "null" : text));
}

void JSONParser_fail(JSONParser *self)
{
	AS3_SELF(self);
	as3_throw(any_obj(SyntaxError_new("Error #1132: Invalid JSON parse input.", 1132)));
}

void JSONParser_space(JSONParser *self)
{
	const char *c = NULL;
	AS3_SELF(self);
	while (self->at < as3_strlen(AS3_NN(const char *, self->text))) {
		c = as3_str_charAt(AS3_NN(const char *, self->text), self->at);
		if (((!as3_streq(c, " ") && !as3_streq(c, "\t")) && !as3_streq(c, "\n")) && !as3_streq(c, "\r")) {
			return;
		}
		self->at++;
	}
}

Any JSONParser_value(JSONParser *self)
{
	const char *c = NULL;
	AS3_SELF(self);
	JSONParser_space((JSONParser *)self);
	c = as3_str_charAt(AS3_NN(const char *, self->text), self->at);
	if (as3_streq(c, "{")) {
		return JSONParser_object((JSONParser *)self);
	}
	if (as3_streq(c, "[")) {
		return any_obj(JSONParser_array((JSONParser *)self));
	}
	if (as3_streq(c, "\"")) {
		return any_str(JSONParser_string((JSONParser *)self));
	}
	if (as3_streq(c, "-") || (((as3_str_compare(c, "0") >= 0) && (as3_str_compare(c, "9") <= 0)))) {
		return any_num(JSONParser_number((JSONParser *)self));
	}
	if (as3_streq(as3_str_substr(AS3_NN(const char *, self->text), self->at, 4), "true")) {
		self->at += 4;
		return any_bool(true);
	}
	if (as3_streq(as3_str_substr(AS3_NN(const char *, self->text), self->at, 5), "false")) {
		self->at += 5;
		return any_bool(false);
	}
	if (as3_streq(as3_str_substr(AS3_NN(const char *, self->text), self->at, 4), "null")) {
		self->at += 4;
		return any_obj(NULL);
	}
	JSONParser_fail((JSONParser *)self);
	return any_obj(NULL);
	return ANY_UNDEF;
}

Any JSONParser_object(JSONParser *self)
{
	Any o = ANY_NULL;
	const char *k = NULL;
	const char *c = NULL;
	Any _t1;
	const char *_t2;
	Any _t3;
	AS3_SELF(self);
	o = any_obj(Dict_new());
	self->at++;
	JSONParser_space((JSONParser *)self);
	if (as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "}")) {
		self->at++;
		return o;
	}
	while (true) {
		JSONParser_space((JSONParser *)self);
		if (!as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "\"")) {
			JSONParser_fail((JSONParser *)self);
		}
		k = JSONParser_string((JSONParser *)self);
		JSONParser_space((JSONParser *)self);
		if (!as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), ":")) {
			JSONParser_fail((JSONParser *)self);
		}
		self->at++;
		_t1 = o, _t2 = k, _t3 = JSONParser_value((JSONParser *)self), dyn_index_set_in(&JSONParser_class, _t1, any_str(_t2), _t3);
		JSONParser_space((JSONParser *)self);
		c = as3_str_charAt(AS3_NN(const char *, self->text), self->at++);
		if (as3_streq(c, "}")) {
			return o;
		}
		if (!as3_streq(c, ",")) {
			JSONParser_fail((JSONParser *)self);
		}
	}
	return o;
	return ANY_NULL;
}

As3List *JSONParser_array(JSONParser *self)
{
	As3List *a = NULL;
	const char *c = NULL;
	AS3_SELF(self);
	a = List_new();
	self->at++;
	JSONParser_space((JSONParser *)self);
	if (as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "]")) {
		self->at++;
		return a;
	}
	while (true) {
		List_push(AS3_NN(As3List *, a), JSONParser_value((JSONParser *)self));
		JSONParser_space((JSONParser *)self);
		c = as3_str_charAt(AS3_NN(const char *, self->text), self->at++);
		if (as3_streq(c, "]")) {
			return a;
		}
		if (!as3_streq(c, ",")) {
			JSONParser_fail((JSONParser *)self);
		}
	}
	return a;
	return NULL;
}

const char *JSONParser_string(JSONParser *self)
{
	const char *out = NULL;
	const char *c = NULL;
	const char *hex = NULL;
	int32_t h = 0;
	As3StrOwn out_own = {0};
	AS3_SELF(self);
	out = "";
	self->at++;
	while (self->at < as3_strlen(AS3_NN(const char *, self->text))) {
		c = as3_str_charAt(AS3_NN(const char *, self->text), self->at++);
		if (as3_streq(c, "\"")) {
			return out;
		}
		if (!as3_streq(c, "\\")) {
			out = AS3_CAT_OWN(&out_own, out, c);
			continue;
		}
		c = as3_str_charAt(AS3_NN(const char *, self->text), self->at++);
		if (as3_streq(c, "n")) {
			out = AS3_CAT_OWN(&out_own, out, "\n");
		} else if (as3_streq(c, "r")) {
			out = AS3_CAT_OWN(&out_own, out, "\r");
		} else if (as3_streq(c, "t")) {
			out = AS3_CAT_OWN(&out_own, out, "\t");
		} else if (as3_streq(c, "b")) {
			out = AS3_CAT_OWN(&out_own, out, "\010");
		} else if (as3_streq(c, "f")) {
			out = AS3_CAT_OWN(&out_own, out, "\014");
		} else if (as3_streq(c, "u")) {
			hex = as3_str_substr(AS3_NN(const char *, self->text), self->at, 4);
			if (as3_strlen(AS3_NN(const char *, hex)) != 4) {
				JSONParser_fail((JSONParser *)self);
			}
			for (h = 0; h < 4; h++) {
				if (as3_str_indexOf("0123456789abcdefABCDEF", as3_str_charAt(AS3_NN(const char *, hex), h), 0) < 0) {
					JSONParser_fail((JSONParser *)self);
				}
			}
			out = AS3_CAT_OWN(&out_own, out, as3_fromCharCode(AS3_INT(parseIntRadix(hex, 16))));
			self->at += 4;
		} else if ((as3_streq(c, "\"") || as3_streq(c, "\\")) || as3_streq(c, "/")) {
			out = AS3_CAT_OWN(&out_own, out, c);
		} else {
			JSONParser_fail((JSONParser *)self);
		}
		/* only these escapes: "\q" is a SyntaxError (it was read as "q": audit, T_AuditLib) */
	}
	JSONParser_fail((JSONParser *)self);
	return out;
	return NULL;
}

int32_t JSONParser_digits(JSONParser *self)
{
	int32_t from = 0;
	AS3_SELF(self);
	from = self->at;
	while (((self->at < as3_strlen(AS3_NN(const char *, self->text))) && (as3_str_compare(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "0") >= 0)) && (as3_str_compare(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "9") <= 0)) {
		self->at++;
	}
	return (int32_t)(uint32_t)(((int64_t)self->at - from));
	return 0;
}

Number JSONParser_number(JSONParser *self)
{
	int32_t start = 0;
	Number n = NAN;
	AS3_SELF(self);
	/* JSON's grammar: -? (0 | [1-9][0-9]*) (. [0-9]+)? ([eE] [+-]? [0-9]+)?; "01", "1." and "1e" are */
	/* SyntaxErrors (they were read as numbers: audit, T_AuditLib) */
	start = self->at;
	if (as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "-")) {
		self->at++;
	}
	if (as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "0")) {
		self->at++;
	} else if (JSONParser_digits((JSONParser *)self) == 0) {
		JSONParser_fail((JSONParser *)self);
	}
	if (as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), ".")) {
		self->at++;
		if (JSONParser_digits((JSONParser *)self) == 0) {
			JSONParser_fail((JSONParser *)self);
		}
	}
	if (as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "e") || as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "E")) {
		self->at++;
		if (as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "+") || as3_streq(as3_str_charAt(AS3_NN(const char *, self->text), self->at), "-")) {
			self->at++;
		}
		if (JSONParser_digits((JSONParser *)self) == 0) {
			JSONParser_fail((JSONParser *)self);
		}
	}
	n = as3_str_num(as3_str_substring(AS3_NN(const char *, self->text), start, self->at));
	if (isnan((Number)n)) {
		JSONParser_fail((JSONParser *)self);
	}
	return n;
	return NAN;
}

/* the field initialisers of a library class: run by every X_new before the constructors */
void JSONParser_fields(JSONParser *self)
{
	self->at = 0;
}

void JSONParser_static_init(void)
{
}
