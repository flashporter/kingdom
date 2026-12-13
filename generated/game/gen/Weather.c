/* Weather.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const As3GcRef Weather_gcRefs[] = {
	{(uint16_t)offsetof(Weather, ambientTransform), 0},
	{(uint16_t)offsetof(Weather, previousState), 1},
	{(uint16_t)offsetof(Weather, targetState), 1},
};
const As3Class Weather_class = {
	"Weather", NULL, (void *(*)(void))Weather_new,
	.gcRefs = Weather_gcRefs,
	.gcRefCount = 3,
};

Weather *Weather_new(void)
{
	Weather *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &Weather_class;
	self->sky = 0xFF8C8CA6u;
	self->horizon = 0xFFCF7968u;
	self->haze = 0xAAf3f1e8u;
	self->darknessColor = 0x88111114u;
	self->darkness = 1.0;
	self->contrast = 0.3;
	self->saturation = 1.0;
	self->ambient = AS3_UINT(0x11FF0000);
	self->wind = 0.0;
	self->fog = 0.5;
	self->rain = 0.5;
	self->timeOfDay = 0.5;
	self->sunTint = AS3_UINT(0xFFFFFF);
	self->t = 0;
	self->changed = 0;
	self->progress = 0;
	self->ambientAmount = 0;
	self->tweenStart = 0;
	self->tweenDuration = 0.0;
	Weather_ctor(self);
	return self;
}

void Weather_ctor(Weather *self)
{
	AS3_STORE_FIELD(ColorMatrix *, self, self->ambientTransform, ColorMatrix_new(any_obj(NULL)));
	AS3_STORE_WB_ANY(self->previousState, (*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_SUNNY)));
	AS3_STORE_WB_ANY(self->targetState, (*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_SUNNY)));
	Weather_setVariables((Weather *)self, (*((WeatherPresets_inited ? (void)0 : WeatherPresets_static_init()), &WeatherPresets_SUNNY)), any_obj(NULL), 1);
}

void Weather_update(Weather *self)
{
	AS3_SELF(self);
	self->t += FlxG_elapsed;
	if ((self->t - self->changed) > ((Number)1 / 30)) {
		Weather_updateTween((Weather *)self);
		self->changed = self->t;
	}
}

void Weather_tweenTo(Weather *self, Any state, Number d)
{
	AS3_SELF(self);
	AS3_STORE_WB_ANY(self->targetState, state);
	if (d == 0) {
		Weather_setVariables((Weather *)self, state, any_obj(NULL), 1);
		AS3_STORE_WB_ANY(self->previousState, state);
	} else {
		self->tweenDuration = d;
		self->tweenStart = self->t;
	}
}

void Weather_updateTween(Weather *self)
{
	AS3_SELF(self);
	if (any_strict_eq(self->targetState, self->previousState)) {
		return;
	}
	/* Compute the tween factor */
	self->progress = ((Number)((self->t - self->tweenStart)) / self->tweenDuration);
	if ((self->tweenDuration == 0) || (self->progress >= 1)) {
		AS3_STORE_WB_ANY(self->previousState, self->targetState);
		self->progress = 1;
	}
	Weather_setVariables((Weather *)self, self->targetState, self->previousState, self->progress);
}

void Weather_setVariables(Weather *self, Any target, Any previous, Number f)
{
	Number fi = NAN;
	const char *v = NULL;
	uint32_t _i1;
	As3List *_l1;
	const char *_t2;
	uint32_t _t3;
	int32_t _t4;
	AS3_SELF(self);
	/* Very ugly */
	if (!(dyn_has_in(AS3_SCOPE_PUBLIC, target, any_str("ambientAmount")))) {
		dyn_index_set_in(&Weather_class, target, any_str("ambientAmount"), any_num((((Number)(AS3_SAR(AS3_INT(any_to_num(dyn_index_in(&Weather_class, target, any_str("ambient")))), 24)) / 0xFF))));
	}
	if (any_strict_eq(previous, any_obj(NULL))) {
		previous = target;
	}
	fi = (1 - f);
	/* Loop through the variables and tween them */
	for (_l1 = any_keys(target), _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
		v = any_coerce_str(List_get(_l1, _i1));
		/* List non-color props here. */
		if ((((((as3_streq(v, "darkness") || as3_streq(v, "contrast")) || as3_streq(v, "saturation")) || as3_streq(v, "fog")) || as3_streq(v, "rain")) || as3_streq(v, "wind")) || as3_streq(v, "ambientAmount")) {
			dyn_index_set_in(&Weather_class, any_obj(self), any_str(v), any_num((((fi * any_to_num(dyn_index_in(&Weather_class, previous, any_str(v))))) + ((f * any_to_num(dyn_index_in(&Weather_class, target, any_str(v))))))));
			/* timeOfDay is weird and circular. */
		} else if (as3_streq(v, "timeOfDay")) {
			if (any_to_num(dyn_index_in(&Weather_class, target, any_str(v))) > any_to_num(dyn_index_in(&Weather_class, previous, any_str(v)))) {
				dyn_index_set_in(&Weather_class, any_obj(self), any_str(v), any_num(as3_mod(any_to_num((any_add(dyn_index_in(&Weather_class, previous, any_str(v)), any_num((((any_to_num(dyn_index_in(&Weather_class, target, any_str(v))) - any_to_num(dyn_index_in(&Weather_class, previous, any_str(v))))) * f))))), 1)));
			} else {
				dyn_index_set_in(&Weather_class, any_obj(self), any_str(v), any_num(as3_mod(any_to_num((any_add(dyn_index_in(&Weather_class, previous, any_str(v)), any_num((((any_to_num(any_add(dyn_index_in(&Weather_class, target, any_str(v)), any_num(1))) - any_to_num(dyn_index_in(&Weather_class, previous, any_str(v))))) * f))))), 1)));
			}
		} else {
			/* Interpolate a color. */
			_t2 = v, _t3 = ((Utils_inited ? (void)0 : Utils_static_init()), Utils_interpolateColor(AS3_UINT(any_to_num(dyn_index_in(&Weather_class, previous, any_str(v)))), AS3_UINT(any_to_num(dyn_index_in(&Weather_class, target, any_str(v)))), f)), dyn_index_set_in(&Weather_class, any_obj(self), any_str(_t2), any_num(_t3));
		}
	}
	/* Set the other vars */
	ColorMatrix_reset((ColorMatrix *)self->ambientTransform);
	ColorMatrix_colorize((ColorMatrix *)self->ambientTransform, self->ambient, self->ambientAmount);
	ColorMatrix_adjustContrast((ColorMatrix *)self->ambientTransform, self->contrast, NAN, NAN);
	ColorMatrix_adjustSaturation((ColorMatrix *)self->ambientTransform, self->saturation);
	/* Set opacity of the darknessColor to darkness. */
	self->darknessColor = AS3_UINT((_t4 = (((int32_t)(self->darknessColor) & 0x00FFFFFF)), (_t4 | (((int32_t)((uint32_t)(int32_t)(AS3_UINT((0xFF * self->darkness))) << (24 & 31)))))));
}

void Weather_static_init(void)
{
}
