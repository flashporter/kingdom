/* WeatherPresets.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

Any WeatherPresets_NIGHTGREEN = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTFOGGY = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTLONG = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYCLEARCOLD = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNBLEAK = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYORANGESKY = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYPASTEL = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKPINK = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNCLEARORANGE = {.tag = ANY_T_NULL};
Any WeatherPresets_EVENINGORANGE = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTSHINE = {.tag = ANY_T_NULL};
Any WeatherPresets_EVENINGFOGGY = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTPURPLE = {.tag = ANY_T_NULL};
Any WeatherPresets_EVENINGBLACK = {.tag = ANY_T_NULL};
Any WeatherPresets_EVENINGMONOTONE = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTCLEAR = {.tag = ANY_T_NULL};
Any WeatherPresets_SUNNY = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYBLEAK = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTREDMOON = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYTEMP = {.tag = ANY_T_NULL};
Any WeatherPresets_FOGGY = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNBROWN = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKFOGGY = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNLIGHTPINK = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTDARK = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKWARM = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNEARLY = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNBRIGHT = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNGREY = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTSUPERDARK = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKCLEAR = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHT = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNTEMP = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYWINDYCLEAR = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWN = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYSOFT = {.tag = ANY_T_NULL};
Any WeatherPresets_EVENING = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYMONOCHROME = {.tag = ANY_T_NULL};
Any WeatherPresets_DAWNREDMOON = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKTAN = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKTEMP = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKYELLOW = {.tag = ANY_T_NULL};
Any WeatherPresets_NIGHTTEMP = {.tag = ANY_T_NULL};
Any WeatherPresets_DAYDUSTY = {.tag = ANY_T_NULL};
Any WeatherPresets_DUSKRED = {.tag = ANY_T_NULL};

const As3Class WeatherPresets_class = {
	"WeatherPresets", NULL, (void *(*)(void))WeatherPresets_new,
	.gcRefs = as3_gc_no_refs,
	.gcRefCount = 0,
};

WeatherPresets *WeatherPresets_new(void)
{
	if (!WeatherPresets_inited)
		WeatherPresets_static_init();
	WeatherPresets *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &WeatherPresets_class;
	WeatherPresets_ctor(self);
	return self;
}

void WeatherPresets_ctor(WeatherPresets *self)
{
}

bool WeatherPresets_inited;
void WeatherPresets_static_init(void)
{
	if (WeatherPresets_inited)
		return;
	WeatherPresets_inited = true;
	WeatherPresets_NIGHTGREEN = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.45), "sky", any_num(0xFF005EA5u), "haze", any_num(0xFFB8F2BBu), "sunTint", any_num(0xDDDDFF), "fog", any_num(0.4), "contrast", any_num(0.0), "horizon", any_num(0xFF002E80u), "ambient", any_num(0x2254FFAF), "timeOfDay", any_num(0.85), "wind", any_num(0.1), "darknessColor", any_num(0x88263529u)));
	WeatherPresets_NIGHTFOGGY = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.7), "sky", any_num(0xFF25229du), "haze", any_num(0xFFd5d9ffu), "sunTint", any_num(0xffd9c8), "fog", any_num(1.0), "contrast", any_num((-0.1)), "horizon", any_num(0xFF6a6d55u), "ambient", any_num(0x7763709d), "timeOfDay", any_num(0.8), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTLONG = any_obj(Dict_of(12, "saturation", any_num(1.0), "darkness", any_num(0.4), "sky", any_num(0xFF7399c8u), "sunTint", any_num(0x162039), "haze", any_num(0xFF000000u), "fog", any_num(0.0), "wind", any_num(0.1), "horizon", any_num(0xFF7399c8u), "ambient", any_num(0x55acc857), "timeOfDay", any_num(0.9), "contrast", any_num(0.3), "darknessColor", any_num(0x88000000u)));
	WeatherPresets_DAYCLEARCOLD = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.0), "sky", any_num(0xFFC9E3EAu), "haze", any_num(0x33C9E3EA), "sunTint", any_num(0xF7E9AA), "fog", any_num(0.0), "contrast", any_num(0.2), "horizon", any_num(0xFFC9E3EAu), "ambient", any_num(0x33F7E0C3), "timeOfDay", any_num(0.45), "wind", any_num(0.5), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWNBLEAK = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.2), "sky", any_num(0xFFC4AD99u), "haze", any_num(0xAAf3f1e8u), "sunTint", any_num(0xF9B340), "fog", any_num(0.5), "contrast", any_num(0.5), "horizon", any_num(0xFFCECECEu), "ambient", any_num(0x22FF84DA), "timeOfDay", any_num(0.31), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAYORANGESKY = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.1), "sky", any_num(0xFFADA290u), "haze", any_num(0x445A432C), "sunTint", any_num(0xF9F8E6), "fog", any_num(0.3), "contrast", any_num(0.2), "horizon", any_num(0xFFDCAB4Fu), "ambient", any_num(0x110E0B22), "timeOfDay", any_num(0.4), "wind", any_num(0.7), "darknessColor", any_num(0x880E0B62u)));
	WeatherPresets_DAYPASTEL = any_obj(Dict_of(12, "saturation", any_num(1.0), "darkness", any_num(0.0), "sky", any_num(0xFF3090F6u), "sunTint", any_num(0xF9F8E6), "haze", any_num(0xDD657A8Fu), "fog", any_num(0.0), "wind", any_num(0.3), "horizon", any_num(0xFFEEEE88u), "ambient", any_num(0x44886A00), "timeOfDay", any_num(0.55), "contrast", any_num(1.0), "darknessColor", any_num(0x88000BBBu)));
	WeatherPresets_DUSKPINK = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.0), "sky", any_num(0xFF8C8CA6u), "haze", any_num(0xAAf3c1e8u), "sunTint", any_num(0xF9B340), "fog", any_num(0.0), "contrast", any_num(0.8), "horizon", any_num(0xFFEDC99Au), "ambient", any_num(0x44F79A42), "timeOfDay", any_num(0.651), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWNCLEARORANGE = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.2), "sky", any_num(0xFF97A7B4u), "haze", any_num(0x88FDB24Cu), "sunTint", any_num(0xFAFDC9), "fog", any_num(0.0), "contrast", any_num(0.5), "horizon", any_num(0xFFF9A04Fu), "ambient", any_num(0x11FF0000), "timeOfDay", any_num(0.28), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_EVENINGORANGE = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.1), "sky", any_num(0xFF8BB8E8u), "haze", any_num(0xFFFF9068u), "sunTint", any_num(0xFFFF7038u), "fog", any_num(0.0), "contrast", any_num(0.7), "horizon", any_num(0xFFEDC99Au), "ambient", any_num(0x33DE5E37), "timeOfDay", any_num(0.70), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTSHINE = any_obj(Dict_of(12, "saturation", any_num(0.5), "darkness", any_num(0.35), "sky", any_num(0xFF000000u), "sunTint", any_num(0xF9F8E6), "haze", any_num(0x00886AAA), "fog", any_num(0.0), "wind", any_num(0.2), "horizon", any_num(0xFFAAAAFFu), "ambient", any_num(0x00000000), "timeOfDay", any_num(0.9), "contrast", any_num(4.0), "darknessColor", any_num(0x88222255u)));
	WeatherPresets_EVENINGFOGGY = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.3), "sky", any_num(0xFFd56c47u), "haze", any_num(0xFFd5d9ffu), "sunTint", any_num(0xffd9c8), "fog", any_num(1.0), "contrast", any_num((-0.1)), "horizon", any_num(0xFF6a6d55u), "ambient", any_num(0x440000FF), "timeOfDay", any_num(0.7), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTPURPLE = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.3), "sky", any_num(0xFF57577Du), "sunTint", any_num(0xF9F8E6), "haze", any_num(0x88886AAAu), "fog", any_num(0.0), "wind", any_num(0.2), "horizon", any_num(0xFF4D4658u), "ambient", any_num(0x33886AAA), "timeOfDay", any_num(0.9), "contrast", any_num(1.4), "darknessColor", any_num(0x88990BBBu)));
	WeatherPresets_EVENINGBLACK = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.3), "sky", any_num(0xFF333333u), "haze", any_num(0xFFFF9090u), "sunTint", any_num(0xFFFF7038u), "fog", any_num(0.0), "contrast", any_num(0.0), "horizon", any_num(0xFFEDC99Au), "ambient", any_num(0x339f6b5c), "timeOfDay", any_num(0.70), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_EVENINGMONOTONE = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.3), "sky", any_num(0xFF333333u), "haze", any_num(0xFFFF9090u), "sunTint", any_num(0xAAAAAA), "fog", any_num(0.0), "contrast", any_num(0.0), "horizon", any_num(0xFFEDEDEDu), "ambient", any_num(0x33666666), "timeOfDay", any_num(0.70), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTCLEAR = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.4), "sky", any_num(0xFF005EA5u), "haze", any_num(0x44434e87), "sunTint", any_num(0xDDDDFF), "fog", any_num(0.1), "contrast", any_num((-0.1)), "horizon", any_num(0xFF002E80u), "ambient", any_num(0x110000FF), "timeOfDay", any_num(0.1), "wind", any_num(0.3), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_SUNNY = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.0), "sky", any_num(0xFF98BEECu), "haze", any_num(0xCCf3f1e8u), "sunTint", any_num(0xfff766), "fog", any_num(0.0), "contrast", any_num(0.8), "horizon", any_num(0xFFC4DAF1u), "ambient", any_num(0x44FFBB7F), "timeOfDay", any_num(0.6), "wind", any_num(1.0), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAYBLEAK = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.0), "sky", any_num(0xFFA0C2E8u), "haze", any_num(0xFFf3f1e8u), "sunTint", any_num(0xF7E9AA), "fog", any_num(1.0), "contrast", any_num(0.0), "horizon", any_num(0xFFA6C9EDu), "ambient", any_num(0x33F7E0C3), "timeOfDay", any_num(0.45), "wind", any_num(0.5), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTREDMOON = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.4), "sky", any_num(0xFF142744u), "haze", any_num(0x665C5D9E), "sunTint", any_num(0xC73800), "fog", any_num(0.1), "contrast", any_num(0.2), "horizon", any_num(0xFFAD2E21u), "ambient", any_num(0x220E0B62), "timeOfDay", any_num(0.1), "wind", any_num(0.1), "darknessColor", any_num(0x880E0B62u)));
	WeatherPresets_DAYTEMP = any_obj(Dict_of(12, "saturation", any_num(0.0), "darkness", any_num(0.2), "sky", any_num(0xFF6a6d55u), "haze", any_num(0xFF999d7cu), "sunTint", any_num(0xffffff), "fog", any_num(1.0), "contrast", any_num((-0.2)), "horizon", any_num(0xFF6a6d55u), "ambient", any_num(0xFFFF0000u), "timeOfDay", any_num(0.5), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_FOGGY = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.2), "sky", any_num(0xFF6a6d55u), "haze", any_num(0xFF999d7cu), "sunTint", any_num(0xffffff), "fog", any_num(1.0), "contrast", any_num((-0.2)), "horizon", any_num(0xFF6a6d55u), "ambient", any_num(0x330000FF), "timeOfDay", any_num(0.25), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWNBROWN = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.0), "sky", any_num(0xFFC0AFBDu), "sunTint", any_num(0xF9F8E6), "haze", any_num(0x99AAAAAAu), "fog", any_num(0.2), "wind", any_num(0.2), "horizon", any_num(0xFF94A9B6u), "ambient", any_num(0x55AD3200), "timeOfDay", any_num(0.28), "contrast", any_num(0.7), "darknessColor", any_num(0x88222255u)));
	WeatherPresets_DUSKFOGGY = any_obj(Dict_of(12, "saturation", any_num(0.6), "darkness", any_num(0.25), "sky", any_num(0xFFB29C8Fu), "sunTint", any_num(0xF9F8E6), "haze", any_num(0x00000000), "fog", any_num(0.8), "wind", any_num(0.4), "horizon", any_num(0xFF3D6BCDu), "ambient", any_num(0x330E0B22), "timeOfDay", any_num(0.75), "contrast", any_num(0.1), "darknessColor", any_num(0x880E0B62u)));
	WeatherPresets_DAWNLIGHTPINK = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.1), "sky", any_num(0xFF8C8CA6u), "haze", any_num(0xAAf3f1e8u), "sunTint", any_num(0xF9B340), "fog", any_num(0.5), "contrast", any_num(0.5), "horizon", any_num(0xFFCF7968u), "ambient", any_num(0x22FF84DA), "timeOfDay", any_num(0.28), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTDARK = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.75), "sky", any_num(0xFF002E33u), "haze", any_num(0xFF555555u), "sunTint", any_num(0x65a2cb), "fog", any_num(0.0), "contrast", any_num(0.4), "horizon", any_num(0xFF002E80u), "ambient", any_num(0x4454AACF), "timeOfDay", any_num(0.85), "wind", any_num(0.1), "darknessColor", any_num(0xFF263529u)));
	WeatherPresets_DUSKWARM = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.0), "sky", any_num(0xFF8BB8E8u), "haze", any_num(0x88f3f1e8u), "sunTint", any_num(0xF4EED0), "fog", any_num(0.0), "contrast", any_num(0.8), "horizon", any_num(0xFFEDC99Au), "ambient", any_num(0x44F79A42), "timeOfDay", any_num(0.651), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWNEARLY = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.2), "sky", any_num(0xFFC4AD99u), "haze", any_num(0xAAf3f1e8u), "sunTint", any_num(0xF9B340), "fog", any_num(0.5), "contrast", any_num(0.5), "horizon", any_num(0xFFCECECEu), "ambient", any_num(0x22FF84DA), "timeOfDay", any_num(0.19), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWNBRIGHT = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.15), "sky", any_num(0xFF57577Du), "sunTint", any_num(0xF9F8E6), "haze", any_num(0x00886AAA), "fog", any_num(0.0), "wind", any_num(0.2), "horizon", any_num(0xFFEEEE88u), "ambient", any_num(0xff886A00u), "timeOfDay", any_num(0.3), "contrast", any_num(1.4), "darknessColor", any_num(0x88000BBBu)));
	WeatherPresets_DAWNGREY = any_obj(Dict_of(12, "saturation", any_num(0.5), "darkness", any_num(0.2), "sky", any_num(0xFFC4AD99u), "haze", any_num(0xAAf3f1e8u), "sunTint", any_num(0xF9B340), "fog", any_num(0.5), "contrast", any_num(0.5), "horizon", any_num(0xFFCECECEu), "ambient", any_num(0x22FF84DA), "timeOfDay", any_num(0.31), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTSUPERDARK = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.7), "sky", any_num(0xFF000000u), "haze", any_num(0xFFFFFFFFu), "sunTint", any_num(0x65a2cb), "fog", any_num(0.0), "contrast", any_num(0.4), "horizon", any_num(0xFF002E80u), "ambient", any_num(0x4454AACF), "timeOfDay", any_num(0.85), "wind", any_num(0.1), "darknessColor", any_num(0xFF263529u)));
	WeatherPresets_DUSKCLEAR = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.2), "sky", any_num(0xFF513744u), "haze", any_num(0xAAC9976Du), "sunTint", any_num(0xF9B340), "fog", any_num(0.0), "contrast", any_num(0.45), "horizon", any_num(0xFFC69875u), "ambient", any_num(0x22360A00), "timeOfDay", any_num(0.651), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHT = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.4), "sky", any_num(0xFF005EA5u), "haze", any_num(0xFF333333u), "sunTint", any_num(0xDDDDFF), "fog", any_num(0.2), "contrast", any_num(0.5), "horizon", any_num(0xFF002E80u), "ambient", any_num(0x110000FF), "timeOfDay", any_num(0), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWNTEMP = any_obj(Dict_of(12, "saturation", any_num(0.0), "darkness", any_num(0.2), "sky", any_num(0xFF6a6d55u), "haze", any_num(0xFF999d7cu), "sunTint", any_num(0xffffff), "fog", any_num(1.0), "contrast", any_num((-0.2)), "horizon", any_num(0xFF6a6d55u), "ambient", any_num(0xFFFF0000u), "timeOfDay", any_num(0.25), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAYWINDYCLEAR = any_obj(Dict_of(12, "saturation", any_num(1.0), "darkness", any_num(0.0), "sky", any_num(0xFF64A3EAu), "haze", any_num(0x22f3f1e8), "sunTint", any_num(0xF7E9AA), "fog", any_num(0.0), "contrast", any_num(1.0), "horizon", any_num(0xFF86BAEFu), "ambient", any_num(0x33F99100), "timeOfDay", any_num(0.45), "wind", any_num(0.5), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWN = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.2), "sky", any_num(0xFF8C8CA6u), "haze", any_num(0x66f3f1e8), "sunTint", any_num(0xff6d40), "fog", any_num(0.0), "contrast", any_num(0.5), "horizon", any_num(0xFFCF7968u), "ambient", any_num(0x11FF0000), "timeOfDay", any_num(0.28), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAYSOFT = any_obj(Dict_of(12, "saturation", any_num(0.7), "darkness", any_num(0.0), "sky", any_num(0xFFA0C2E8u), "haze", any_num(0x22f3f1e8), "sunTint", any_num(0xF7E9AA), "fog", any_num(0.0), "contrast", any_num(0.0), "horizon", any_num(0xFFA6C9EDu), "ambient", any_num(0x33F7E0C3), "timeOfDay", any_num(0.45), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_EVENING = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.1), "sky", any_num(0xFFFF7F51u), "haze", any_num(0x99FF9068u), "sunTint", any_num(0xFFFF7038u), "fog", any_num(0.0), "contrast", any_num(0.7), "horizon", any_num(0xFFFFDF54u), "ambient", any_num(0x33DE5E37), "timeOfDay", any_num(0.70), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAYMONOCHROME = any_obj(Dict_of(12, "saturation", any_num(0.25), "darkness", any_num(0.0), "sky", any_num(0xFF80A2C8u), "haze", any_num(0xFFf3f1e8u), "sunTint", any_num(0xF7E9AA), "fog", any_num(1.0), "contrast", any_num(0.4), "horizon", any_num(0xFFA6C9EDu), "ambient", any_num(0x33F7E0C3), "timeOfDay", any_num(0.45), "wind", any_num(0.5), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAWNREDMOON = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.2), "sky", any_num(0xFF16549Fu), "haze", any_num(0xbb5C5D9Eu), "sunTint", any_num(0xE76833), "fog", any_num(0.1), "contrast", any_num(0.0), "horizon", any_num(0xFFFF9286u), "ambient", any_num(0x110E0B22), "timeOfDay", any_num(0.2), "wind", any_num(0.1), "darknessColor", any_num(0x880E0B62u)));
	WeatherPresets_DUSKTAN = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.1), "sky", any_num(0xFF52424Cu), "sunTint", any_num(0xF9F8E6), "haze", any_num(0x55C18F90), "fog", any_num(0.0), "wind", any_num(0.3), "horizon", any_num(0xFFFFBA3Bu), "ambient", any_num(0xFF886A00u), "timeOfDay", any_num(0.7), "contrast", any_num(0.5), "darknessColor", any_num(0x88330B33u)));
	WeatherPresets_DUSKTEMP = any_obj(Dict_of(12, "saturation", any_num(0.0), "darkness", any_num(0.2), "sky", any_num(0xFF6a6d55u), "haze", any_num(0xFF999d7cu), "sunTint", any_num(0xffffff), "fog", any_num(1.0), "contrast", any_num((-0.2)), "horizon", any_num(0xFF6a6d55u), "ambient", any_num(0xFFFF0000u), "timeOfDay", any_num(0.75), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DUSKYELLOW = any_obj(Dict_of(12, "saturation", any_num(0.9), "darkness", any_num(0.0), "sky", any_num(0xFF8BB8E8u), "haze", any_num(0x88f3f1e8u), "sunTint", any_num(0xF4EED0), "fog", any_num(0.0), "contrast", any_num(0.8), "horizon", any_num(0xFFEDC99Au), "ambient", any_num(0x44F79A42), "timeOfDay", any_num(0.651), "wind", any_num(0.1), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_NIGHTTEMP = any_obj(Dict_of(12, "saturation", any_num(0.0), "darkness", any_num(0.2), "sky", any_num(0xFF6a6d55u), "haze", any_num(0xFF999d7cu), "sunTint", any_num(0xffffff), "fog", any_num(1.0), "contrast", any_num((-0.2)), "horizon", any_num(0xFF6a6d55u), "ambient", any_num(0xFFFF0000u), "timeOfDay", any_num(0.0), "wind", any_num(0.2), "darknessColor", any_num(0x88111114u)));
	WeatherPresets_DAYDUSTY = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.0), "sky", any_num(0xFF5d9df5u), "sunTint", any_num(0xF9F8E6), "haze", any_num(0x99AAAAAAu), "fog", any_num(0.2), "wind", any_num(0.2), "horizon", any_num(0xFF94A9B6u), "ambient", any_num(0x55f5db04), "timeOfDay", any_num(0.4), "contrast", any_num(0.2), "darknessColor", any_num(0x88222255u)));
	WeatherPresets_DUSKRED = any_obj(Dict_of(12, "saturation", any_num(0.8), "darkness", any_num(0.2), "sky", any_num(0xFFd06219u), "sunTint", any_num(0xf27612), "haze", any_num(0x99AAAAAAu), "fog", any_num(0.2), "wind", any_num(0.2), "horizon", any_num(0xFFf2d407u), "ambient", any_num(0x55f5db04), "timeOfDay", any_num(0.651), "contrast", any_num(0.1), "darknessColor", any_num(0x88000000u)));
}
