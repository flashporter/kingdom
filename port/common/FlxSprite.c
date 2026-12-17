/* Kingdom: the 3D depth and the water, around Flixel's own FlxSprite.draw.
   ADAPTATION: Flash has no stereo picture; the left eye is the original frame, unchanged.

   Depth comes from the game's own parallax: scrollFactor 1 = the gameplay plane, 0.5 = tree lines, 0.15 =
   far hills, 0 = sky at infinity (Sky, SunMoon, Haze) or HUD on the screen plane (darkness, text, coin
   sack, water), above 1 = foreground fog in front of the screen. The water surface tilts towards the
   viewer: its top row on the screen plane, its bottom row up to 4 pixels in front. */
#include "platform/flash/port_hooks.h"
#include "flash/gpu.h" /* Gpu_rippleStrip */


/* the largest right-eye shift in game pixels: 5 at a full 3D slider (Stereo_maxShift is
   8); 0 while the 3D picture is off */
static int KG_shift(void)
{
	return Stereo_maxShift > 0 ? (Stereo_maxShift * 5 + 4) / 8 : 0;
}

static PlayState *KG_play(void)
{
	FlxState *s = FlxG__game != NULL ? FlxG__game->_state : NULL;
	return s != NULL && as3_is(s, &PlayState_class) ? (PlayState *)s : NULL;
}

/* where the water's top row is on the screen this frame (NAN without water) */
static Number KG_waterTop(void)
{
	PlayState *ps = KG_play();
	if (ps == NULL || ps->water == NULL || FlxG_camera == NULL) {
		return NAN;
	}
	FlxObject *w = (FlxObject *)ps->water;
	return w->y - AS3_INT(FlxG_camera->scroll->y * w->scrollFactor->y);
}

/* the water's right-eye shift at a screen row: 0 at its top row, -slope at the bottom of the picture */
static int KG_waterDxAt(Number screenY, int shift)
{
	Number top = KG_waterTop();
	if (shift <= 0 || isnan(top) || FlxG_camera == NULL) {
		return 0;
	}
	int slope = shift < 4 ? shift : 4;
	Number span = FlxG_camera->buffer->height - top;
	Number t = span > 0 ? (screenY - top) / span : 0;
	t = t < 0 ? 0 : (t > 1 ? 1 : t);
	return -(int)floor(slope * t + 0.5);
}

/* an object's right-eye shift in game pixels (stereo.c depth) */
static int KG_dx(FlxSprite *o, int shift)
{
	Number sf = o->scrollFactor->x;
	if (sf == 0) {
		bool far = as3_is(o, &Sky_class) || as3_is(o, &SunMoon_class) || as3_is(o, &Haze_class);
		return far ? shift : 0;
	}
	Number d = shift * (1 - sf);
	if (d > shift) {
		d = shift;
	}
	if (d < -shift) {
		d = -shift;
	}
	/* background layers round down so that neighbouring planes keep distinct depths (far hills 0.15 -> 4,
	   near hills 0.3 -> 3, tree lines 0.5 -> 2); the swaying reeds sit one plane further forward */
	int dx = d > 0 ? (int)floor(d + 1e-6) : (int)floor(d + 0.5);
	if (d > 0 && as3_is(o, &Reed_class) && dx > (int)floor(shift * 0.2 + 0.5)) {
		dx = (int)floor(shift * 0.2 + 0.5);
	}
	if (sf > 1 && FlxG_camera != NULL) {
		/* foreground fog floats above the water: at its height it stays at least one pixel in front of
		   the water surface (which comes towards the viewer), or it would sink behind the water */
		Number y = o->y - AS3_INT(FlxG_camera->scroll->y * o->scrollFactor->y) - o->offset->y + o->height * 0.5;
		int water = KG_waterDxAt(y, shift);
		if (dx > water - 1) {
			dx = water - 1;
		}
		if (dx < -shift) {
			dx = -shift;
		}
	}
	return dx;
}

/* the water: FlxSprite.draw's simple render, in bands of rows that share one right-eye shift (at most
   five: 0 .. -4), so the surface comes towards the viewer */
static void KG_drawWater(FlxSprite *self, int shift)
{
	FlxCamera *cam = FlxG_camera;
	if (cam == NULL) {
		return;
	}
	if (self->dirty) {
		V_FlxSprite_calcFrame(self);
	}
	Number px = self->x - AS3_INT(cam->scroll->x * self->scrollFactor->x) - self->offset->x;
	Number py = self->y - AS3_INT(cam->scroll->y * self->scrollFactor->y) - self->offset->y;
	px += px > 0 ? 0.0000001 : -0.0000001;
	py += py > 0 ? 0.0000001 : -0.0000001;
	int w = (int)self->frameWidth, h = (int)self->frameHeight;
	for (int r0 = 0; r0 < h;) {
		int dx = KG_waterDxAt(floor(py) + r0, shift), r1 = r0 + 1;
		while (r1 < h && KG_waterDxAt(floor(py) + r1, shift) == dx)
			r1++;
		int32_t was = Stereo_enter((float)dx / (float)Stereo_maxShift);
		BitmapData_copyPixels(cam->buffer, self->framePixels, Rectangle_new(0, r0, w, r1 - r0), Point_new(px, py + r0), true);
		if (dx < 0) {
			/* the surface is only 4 columns wider than the picture at each side, and they have no reflection: the shift
			   brought them in at the right, a dark wedge (2026-12-03). Columns from just inside the picture lie over
			   them, right of it, where only the right eye's shift brings them */
			int W = cam->buffer->width, n = -dx, from = W - n - 4 - (int)px;
			if (from >= 0 && from + n <= w) {
				BitmapData_copyPixels(cam->buffer, self->framePixels, Rectangle_new(from, r0, n, r1 - r0), Point_new(W, py + r0), true);
			}
		}
		Stereo_leave(was);
		r0 = r1;
	}
	FlxBasic__VISIBLECOUNT++;
}

/* Water's ripple map for the deep water: its 44 rows again and again (ADAPTATION: the original band), as far
   down as the reflected scene goes (rows); below it the water is one colour and nothing would move. Made again only when
   the game has made a new map (every 0.1 s) */
static BitmapData *KG_deepMap(const BitmapData *map, int rows)
{
	static BitmapData *deep;
	static uint32_t gen;
	if (deep == NULL || deep->width != map->width || deep->height != rows) {
		deep = BitmapData_new(map->width, rows, false, 0);
		gen = map->gen - 1;
	}
	if (gen != map->gen) {
		gen = map->gen;
		for (int y = 0; y < rows; y += map->height)
			BitmapData_copyPixels(deep, map, Rectangle_new(0, 0, map->width, map->height), Point_new(0, y), false);
	}
	return deep;
}

/* GLINTS: short bright dashes that light up on the waves and go out again, small at the shore, longer and faster past the
   eye the nearer the water is. The original's water is a still picture where nothing is reflected, and the lower screen is
   nearly all of it. ADAPTATION: drawn into the water of both screens (the rows go on from one to the other), with a random
   sequence of their own (the game's is not touched). Rows [from, to) of the water at dst's row y - from; dx: the right eye.
   dst NULL: kept in KG_glint, for the lower screen (PortHooks.c KG_deepWater), which draws them over the finished water:
   drawn into KG_deep they were rippled too */
enum { GLINT_W = 24, GLINT_LEVELS = 8, GLINTS = 110 };
static Number KG_clock;
enum { KG_DEEP = 256 }; /* the rows of the deep water */

static uint32_t KG_hash(uint32_t v)
{
	v ^= v >> 16, v *= 0x7FEB352Du, v ^= v >> 15, v *= 0x846CA68Bu;
	return v ^ v >> 16;
}

float KG_glint[110][5]; /* column and row in KG_deep, width, height, strength 0 .. 7 */
int KG_glintCount;
static void KG_glints(BitmapData *dst, Water *w, int from, int to, Number y, Number x, int shift)
{
	static BitmapData *sheet;
	if (sheet == NULL) {
		sheet = BitmapData_new(GLINT_W, GLINT_LEVELS * 2, true, 0);
		for (int k = 0; k < GLINT_LEVELS; k++)
			BitmapData_fillRect(sheet, Rectangle_new(0, k * 2, GLINT_W, 2), (uint32_t)(0x0C + k * 0x0B) << 24 | 0xF4F2E8u);
	}
	const FlxCamera *cam = FlxG_camera;
	if (cam == NULL || w->weather == NULL) {
		return;
	}
	const int DEEP = 200; /* glints lie in this many rows */
	Number wind = w->weather->wind * 4, light = 1 - 0.6 * w->weather->darkness;
	wind = wind < 0.35 ? 0.35 : wind > 1 ? 1 : wind;
	int span = cam->buffer->width + 2 * GLINT_W;
	for (uint32_t i = 0; i < GLINTS; i++) {
		uint32_t own = KG_hash(i * 2654435761u + 77u);
		Number length = 1.6 + (own & 255) / 255.0 * 2.4, at = KG_clock / length + (own >> 8 & 1023) / 1023.0;
		uint32_t turn = (uint32_t)at, h = KG_hash(own + turn * 40503u);
		Number phase = at - turn, depth = (h & 1023) / 1023.0;
		depth *= depth; /* more of them near the shore */
		int row = 3 + (int)(depth * DEEP);
		if (row < from || row >= to) {
			continue;
		}
		Number bright = phase * (1 - phase) * 4 * wind * light * (0.6 + (h >> 20 & 255) / 640.0);
		int level = (int)(bright * GLINT_LEVELS);
		if (level <= 0) {
			continue;
		}
		level = level >= GLINT_LEVELS ? GLINT_LEVELS - 1 : level;
		int width = 2 + (int)(depth * 12) + (int)(h >> 28 & 3);
		width = (int)(width * (0.5 + phase * (1 - phase) * 2));
		/* it stays where it is in the world; nearer water goes by faster */
		Number u = (h >> 10 & 1023) / 1023.0 * span - cam->scroll->x * (1 + depth * 0.6);
		u -= floor(u / span) * span;
		int32_t was = 0;
		if (shift > 0) {
			was = Stereo_enter((float)KG_waterDxAt(y + row - from, shift) / (float)Stereo_maxShift);
		}
		width = width < 1 ? 1 : width;
		int high = depth > 0.45 ? 2 : 1;
		if (dst == NULL) {
			float *g = KG_glint[KG_glintCount++];
			g[0] = (float)(floor(u) - GLINT_W + x), g[1] = (float)row, g[2] = (float)width, g[3] = (float)high;
			g[4] = (float)level;
			continue;
		}
		BitmapData_copyPixels(dst, sheet, Rectangle_new(0, level * 2, width, high),
			Point_new(floor(u) - GLINT_W + x, y + row - from), true);
		if (shift > 0) {
			Stereo_leave(was);
		}
	}
}

/* the deep water for the lower screen (port/common/PortHooks.c), made when the water is drawn: what
   Water.draw makes (base colour and its shade, the camera picture upside down at the water's reflectivity, the
   lights' reflections, the ripples), then PlayState.draw's weather colours, KG_DEEP rows instead of 44. Made at this moment: the camera picture holds the scene
   without what is drawn after the water (the HUD, the day's text). Water column u = screen column u + x. */
BitmapData *KG_deep;
static void KG_composeDeep(FlxSprite *water)
{
	Water *w = (Water *)water;
	FlxCamera *cam = FlxG_camera;
	int wd = (int)water->frameWidth;
	if (cam == NULL || wd <= 0) {
		return;
	}
	if (KG_deep == NULL || KG_deep->width != wd) {
		KG_deep = BitmapData_new(wd, KG_DEEP, false, 0xFF000000u);
	}
	/* below the original band its last shade: 0x66 black over the base colour */
	uint32_t base = w->currentBase, shaded = 0xFF000000u;
	for (int sh = 0; sh < 24; sh += 8)
		shaded |= (((base >> sh) & 255) * (255 - 0x66) / 255) << sh;
	BitmapData_fillRect(KG_deep, Rectangle_new(0, 0, wd, KG_DEEP), shaded);
	/* the band's own shade (Utils.gradientOverlay: 0 to 0x66 black in steps of 4 rows): the two screens meet in it */
	int band = (int)water->frameHeight, steps = band / 4;
	for (int k = 0; k < steps; k++) {
		uint32_t a = (uint32_t)(0x66 * (k + 0.5) / steps), row = 0xFF000000u;
		for (int sh = 0; sh < 24; sh += 8)
			row |= (((base >> sh) & 255) * (255 - a) / 255) << sh;
		BitmapData_fillRect(KG_deep, Rectangle_new(0, k * 4, wd, 4), row);
	}
	Number px = water->x - AS3_INT(cam->scroll->x * water->scrollFactor->x);
	Number py = water->y - AS3_INT(cam->scroll->y * water->scrollFactor->y);
	Matrix m = {1, 0, 0, -1, -px, py}; /* Water.draw: scale(1, -1), translate(-x, y) */
	BitmapData_draw(KG_deep, cam->buffer, &m, w->transform, NULL, NULL, false);
	if (py < KG_DEEP) {
		/* above the picture's top a real reflection goes on: the sky, the camera's top row stretched */
		Number from = py > 0 ? py : 0;
		Matrix sky = {1, 0, 0, KG_DEEP - from + 1, -px, from};
		Rectangle below = Rectangle_new(0, from, wd, KG_DEEP - from);
		BitmapData_draw(KG_deep, cam->buffer, &sky, w->transform, NULL, &below, false);
	}
	/* the lights: Water.draw has just stamped them into its 44 rows (their pictures are as it left them) */
	for (uint32_t i = 0; w->lights != NULL && i < w->lights->members->length; i++) {
		Light *l = List_getObj(w->lights->members, (int32_t)i);
		if (l == NULL || !l->visible || l->reflected == NULL || l->reflected->framePixels == NULL) {
			continue;
		}
		Number lx = l->x - AS3_INT(cam->scroll->x * l->scrollFactor->x);
		if (!(-64 < lx && lx < FlxG_width + 64)) {
			continue;
		}
		BitmapData *lp = l->reflected->framePixels;
		BitmapData_copyPixels(KG_deep, lp, Rectangle_new(0, 0, lp->width, lp->height),
			Point_new(AS3_INT(lx - l->reflected->width / 2 + 4), AS3_INT((water->y - l->y) * 0.3)), true);
	}
	DisplacementMapFilter *f = w->displacementFilter;
	if (f != NULL && w->displacementBitmap != NULL && w->weather != NULL && AS3_INT(w->weather->wind * Water_WIND_RIPPLE_MULTIPLIER) > 0) {
		int moving = (int)py + 18; /* + the largest move */
		moving = moving < 4 ? 4 : moving > KG_DEEP ? KG_DEEP : moving;
		Gpu_rippleStrip(KG_deep, 32, 3); /* many more rows than the band: coarser strips */
		FilterNative_displacement(KG_deep, KG_deep, Rectangle_new(0, 0, wd, KG_DEEP), Point_new(0, 0), KG_deepMap(w->displacementBitmap, moving),
			Point_new(0, 0), f->componentX, f->componentY, f->scaleX, f->scaleY, f->mode, f->color, f->alpha);
	}
	/* deeper water is darker: from the band's last row down, in steps of 4 rows, the band's own step height */
	static BitmapData *shade;
	if (shade == NULL || shade->width != wd) {
		shade = BitmapData_new(wd, KG_DEEP, true, 0);
		for (int y = band; y < KG_DEEP; y += 4)
			BitmapData_fillRect(shade, Rectangle_new(0, y, wd, 4), (uint32_t)(0x90 * (y - band) / (KG_DEEP - band)) << 24 | 0x060A10u);
	}
	BitmapData_copyPixels(KG_deep, shade, Rectangle_new(0, band, wd, KG_DEEP - band), Point_new(0, band), true);
	KG_glintCount = 0;
	KG_glints(NULL, w, 0, KG_DEEP, 0, -px, 0);
	/* PlayState.draw: weather.ambientTransform over the camera picture; the lower screen is the same picture */
	if (w->weather != NULL && w->weather->ambientTransform != NULL) {
		ColorMatrix_applyFilter(w->weather->ambientTransform, KG_deep);
	}
}

/* the title, and the trees at both ends of the land: a depth for each pixel (port/make_depth.py). The ground of the trees is the
   ground one walks on, their trunks and tops lie up to 3 pixels behind it, before the tree lines (KG_dx) */
static bool KG_relief(FlxSprite *self)
{
	const FlxState *s = FlxG__game != NULL ? FlxG__game->_state : NULL;
	if (Stereo_maxShift <= 0) {
		return false;
	}
	if (as3_is(self, &Treeline_class)) {
		return Relief_picture(self->_facing == FlxObject_LEFT ? "treelineLeft" : "treeline", 0, 96, 160, 3, 0);
	}
	if (s != NULL && as3_is(s, &MenuState_class) && self->frameWidth == 288 && self->frameHeight == 160) {
		return Relief_picture("title", 0, 288, 160, 7, 0);
	}
	return false;
}

/* as2c-base: f009aff710e7 */
void FlxSprite_draw(FlxSprite *self)
{
	if (as3_is(self, &Water_class)) {
		KG_composeDeep(self);
	}
	if (as3_is(self, &Coinsack_class) && KG_deep != NULL) {
		/* the coin pouch is on the lower screen (port/common/PortHooks.c KG_hud), not on both */
		if (self->dirty) {
			V_FlxSprite_calcFrame(self);
		}
		return;
	}
	int shift = KG_shift();
	if (as3_is(self, &Water_class) && self->_flickerTimer == 0 && self->visible) {
		KG_clock += FlxG_elapsed;
		if (shift > 0) {
			KG_drawWater(self, shift);
		} else {
			FlxSprite_draw__base(self);
		}
		Number top = floor(KG_waterTop());
		if (FlxG_camera != NULL && !isnan(top)) {
			KG_glints(FlxG_camera->buffer, (Water *)self, 0, (int)(FlxG_camera->buffer->height - top), top, 0, shift);
		}
		return;
	}
	bool relief = KG_relief(self);
	int dx = shift > 0 && !relief ? KG_dx(self, shift) : 0;
	int32_t was = Stereo_enter(shift > 0 ? (float)dx / (float)Stereo_maxShift : 0);
	FlxSprite_draw__base(self);
	Stereo_leave(was);
	if (relief) {
		Stereo_lie();
	}
}
