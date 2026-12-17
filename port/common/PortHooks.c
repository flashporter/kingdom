/* Kingdom's lower screen: in PlayState the water goes on below the top screen, deeper, at the top
   screen's scale, so the two screens read as one picture; over it the coin pouch, big, and what the
   next coin would go to. On the title, a lower screen of its own (KG_title). Elsewhere (game over) the stage as usual.
   ADAPTATION: Flash has no second screen. The original water band is 44 rows; below it the water keeps
   the band's last shade (0x66 black over the base colour) and the reflection goes on up through the
   scene, then the sky (its top row, repeated). */
#include "platform/flash/port_hooks.h"
#include "platform/flash/flash_port.h"
#include "flash/text.h"

static PlayState *KG_play(void)
{
	FlxState *s = FlxG__game != NULL ? FlxG__game->_state : NULL;
	return s != NULL && as3_is(s, &PlayState_class) ? (PlayState *)s : NULL;
}

/* the deep water (made by port/common/FlxSprite.c when the water was drawn: KG_deep, water rows) */
extern BitmapData *KG_deep;
/* the glints on it: column and row in KG_deep, width, height, strength 0 .. 7 */
extern float KG_glint[110][5];
extern int KG_glintCount;
/* the day of the save, 0: none (port/common/MenuState.c) */
extern int KG_saveDay;

/* its rows below the top screen's last one, at the top screen's scale: the two screens read as one */
static bool KG_deepWater(BitmapData *dst, PlayState *ps)
{
	FlxObject *wo = (FlxObject *)ps->water;
	if (KG_deep == NULL) {
		return false;
	}
	/* the top screen shows the game at this scale, its middle 320 / s game pixels here */
	Number s = 240.0 / FlxG_height;
	Number left = (FlxG_width - 320.0 / s) / 2;
	Number x = wo->x - AS3_INT(FlxG_camera->scroll->x * wo->scrollFactor->x); /* water column u = screen u + x */
	Number top = wo->y - AS3_INT(FlxG_camera->scroll->y * wo->scrollFactor->y); /* the water's screen row */
	Number first = FlxG_camera->buffer->height - top; /* the water row after the top screen's last */
	Matrix m = {s, 0, 0, s, (x - left) * s, -first * s};
	BitmapData_draw(dst, KG_deep, &m, NULL, NULL, NULL, false);
	/* The glints last, over the ripples, in the colour that the weather's colour matrix makes of them: the matrix is a
	   straight sum, so mixed in after it they are what they would be mixed in before it */
	Number in[4] = {0xF4, 0xF2, 0xE8, 255}, rgb[3] = {0xF4, 0xF2, 0xE8};
	Water *w = (Water *)ps->water;
	ColorMatrix *cm = w->weather != NULL ? w->weather->ambientTransform : NULL;
	for (int i = 0; i < 3 && cm != NULL && cm->matrix != NULL && cm->matrix->length >= 20; i++) {
		Number v = any_to_num(List_get(cm->matrix, i * 5 + 4));
		for (int k = 0; k < 4; k++)
			v += any_to_num(List_get(cm->matrix, i * 5 + k)) * in[k];
		rgb[i] = v < 0 ? 0 : v;
	}
	Number most = fmax(255, fmax(rgb[0], fmax(rgb[1], rgb[2]))); /* brighter than white: that much more of it, in its own hue */
	/* their picture: a row of 3 lines for each of the 8 strengths, made again when the colour has changed. Copies of one
	   picture are one command for the GPU (a draw for each cost 0.6 ms a frame, Azahar, 2026-12-17) */
	enum { WIDE = 48, LEVELS = 8 };
	static BitmapData *sheet;
	static uint32_t made;
	uint32_t color = 0;
	for (int i = 0; i < 3; i++)
		color = color << 8 | ((uint32_t)(rgb[i] / most * 255) & 0xFC);
	uint32_t now = color << 8 | (uint32_t)(most / 8);
	if (sheet == NULL || made != now) {
		if (sheet == NULL) {
			sheet = BitmapData_new(WIDE, LEVELS * 3, true, 0);
		}
		made = now;
		for (int k = 0; k < LEVELS; k++)
			BitmapData_fillRect(sheet, Rectangle_new(0, k * 3, WIDE, 3), (uint32_t)fmin(255, (0x0C + k * 0x0B) * most / 255) << 24 | color);
	}
	for (int i = 0; i < KG_glintCount; i++) {
		const float *g = KG_glint[i];
		if (g[1] + g[3] <= first) {
			continue;
		}
		int at[4]; /* the pixels whose middle lies in it, as a drawn picture has them */
		const Number edge[4] = {g[0] + x - left, g[1] - first, g[0] + g[2] + x - left, g[1] + g[3] - first};
		for (int k = 0; k < 4; k++) {
			Number v = edge[k] * s - 0.5 + 1024;
			at[k] = (int)v + ((int)v < v) - 1024; /* rounded up */
		}
		if (at[2] <= 0 || at[0] >= 320 || at[1] >= 240) {
			continue;
		}
		int wide = at[2] - at[0], high = at[3] - at[1];
		BitmapData_copyPixels(dst, sheet, Rectangle_new(0, g[4] * 3, wide < WIDE ? wide : WIDE, high < 3 ? high : 3), Point_new(at[0], at[1]), true);
	}
	return true;
}

/* the pouch: the sack's frame (Coinsack.show) without its fading (it fades out 20 s after a change because it
   covers the game; here it covers nothing, and the number of coins can always be seen) */
static void KG_hud(BitmapData *dst, PlayState *ps)
{
	FlxSprite *sack = (FlxSprite *)ps->sack;
	if (sack != NULL && sack->_pixels != NULL) {
		static BitmapData *pouch;
		static uint32_t shown;
		if (pouch == NULL || shown != sack->_curIndex) {
			if (pouch == NULL) {
				pouch = BitmapData_new(16, 16, true, 0);
			}
			shown = sack->_curIndex;
			BitmapData_copyPixels(pouch, sack->_pixels, Rectangle_new(shown * 16, 0, 16, 16), Point_new(0, 0), false);
		}
		Matrix m = {5, 0, 0, 5, 320 - 16 * 5 - 10, 8};
		BitmapData_draw(dst, pouch, &m, NULL, NULL, NULL, false);
	}
	/* what the next coin would go to: the selected building, else the nearest beggar in reach */
	Player *pl = (Player *)ps->player;
	FlxSprite *target = pl != NULL ? pl->selectedBuilding : NULL;
	if (target == NULL && pl != NULL && ps->beggars != NULL) {
		Number best = 96, px = pl->x + pl->width / 2;
		for (uint32_t i = 0; i < ps->beggars->members->length; i++) {
			FlxSprite *c = List_getObj(ps->beggars->members, (int32_t)i);
			if (c == NULL || !c->alive || !c->exists) {
				continue;
			}
			Number d = fabs(c->x + c->width / 2 - px);
			if (d < best) {
				best = d, target = c;
			}
		}
	}
	if (target != NULL && target->framePixels != NULL && target->frameWidth > 0 && target->frameHeight > 0) {
		Number fw = target->frameWidth, fh = target->frameHeight;
		Number k = floor(fmin(100.0 / fw, 104.0 / fh) * 4) / 4;
		k = k < 0.5 ? 0.5 : (k > 6 ? 6 : k);
		Matrix m = {k, 0, 0, k, floor(258 - fw * k / 2), floor(174 - fh * k / 2)};
		BitmapData_draw(dst, target->framePixels, &m, NULL, NULL, NULL, false);
	}
}

/* a small arrow, 9 pixels, pointing left (-1, 0), right (1, 0) or down (0, 1) */
static void KG_arrow(BitmapData *dst, int x, int y, int dx, int dy, uint32_t color)
{
	for (int i = 0; i < 5; i++) {
		if (dy != 0) {
			PortHooks_rect(dst, x + i, y + i, 9 - 2 * i, 1, color);
		} else {
			int col = dx > 0 ? x + i : x + 4 - i;
			PortHooks_rect(dst, col, y + i, 1, 9 - 2 * i, color);
		}
	}
}

/* a console button's name in a round-cornered box */
static void KG_key(BitmapData *dst, int x, int y, const char *name, uint32_t color)
{
	PortHooks_rect(dst, x + 1, y, 13, 15, color);
	PortHooks_rect(dst, x, y + 1, 15, 13, color);
	PortHooks_text(dst, x, y + 3, 15, name, 8, 0xFF171717u, "center", NULL);
}

/* The title's lower screen. ADAPTATION: Flash has no second screen; the title (top screen) asks for a click. Below it,
   in the title's own night (its last rows are 0x171717): the game's campfire in its light, a coin turning on each side
   of the start text, and the console's buttons for what the title picture names with the PC's keys. A touch anywhere
   starts, as the click did (port.json: TOUCH in MenuState). With a save it goes on from it, and a button begins a new
   game (MenuState.c). */
static void KG_title(BitmapData *dst)
{
	BitmapData *fire = PortHooks_embedPicture(Campfire_CampfireImg), *coin = PortHooks_embedPicture(Coin_Img);
	BitmapData *glow = PortHooks_embedPicture("/assets/gfx/light_large.png");
	const uint32_t night = 0xFF171717u, gold = 0xFFF2C14Eu, stone = 0xFFB7AFA4u, dim = 0xFF7A746Cu;
	PortHooks_rect(dst, 0, 0, 320, 240, night);
	for (int i = 0; i < 6; i++) { /* darker toward the bottom, as the ground under the title */
		PortHooks_rect(dst, 0, 160 + i * 14, 320, 14, (uint32_t)(0x10 + i * 0x08) << 24);
	}
	uint32_t ms = (uint32_t)as3_getTimer();
	/* the fire's light, as the game tints it (Campfire: 0xFC8F53), flickering a little */
	Number flicker = 0.42 + 0.05 * sin(ms / 180.0) + 0.03 * sin(ms / 67.0);
	ColorTransform warm = {0.99, 0.56, 0.33, flicker, 0, 0, 0, 0};
	Matrix gm = {1.1, 0, 0, 0.7, 160 - 128 * 1.1, 92 - 128 * 0.7};
	BitmapData_draw(dst, glow, &gm, &warm, NULL, NULL, true);
	/* the campfire, 32 x 64, 8 frames at 10 a second (Campfire.as), three times as large; its stones on row 120 */
	PortHooks_pictureFrame(dst, fire, 32, 64, (int)(ms / 100 % 8), 160 - 48, -72, 3);
	/* the start, between two turning coins (10 x 10, 8 frames) */
	const char *start = KG_saveDay > 0 ? PORT_TEXT("go_on", "CONTINUE") : PORT_TEXT("start", "TOUCH TO START");
	PortHooks_text(dst, 0, 132, 320, start, 16, gold, "center", NULL);
	int tw = (int)TextRender_advanceText("system", 16, start);
	int frame = (int)(ms / 90 % 8);
	PortHooks_pictureFrame(dst, coin, 10, 10, frame, 160 - tw / 2 - 34, 131, 2);
	PortHooks_pictureFrame(dst, coin, 10, 10, (frame + 4) % 8, 160 + tw / 2 + 14, 131, 2);
	if (KG_saveDay > 0) {
		char line[96];
		snprintf(line, sizeof line, PORT_TEXT("go_on_a", "day %d: touch or press A"), KG_saveDay);
		PortHooks_text(dst, 0, 152, 320, line, 8, dim, "center", NULL);
		const int x = 110, y = 165, w = 100, h = 16;
		bool lit = PortHooks_touchArea(x, y, w, h, "new game");
		if (lit) {
			PortHooks_key(78); /* N: MenuState.c */
		}
		PortHooks_rect(dst, x, y, w, h, lit ? gold : stone);
		PortHooks_rect(dst, x + 1, y + 1, w - 2, h - 2, night);
		PortHooks_text(dst, x, y + 4, w, PORT_TEXT("new_game", "X: new game"), 8, lit ? gold : stone, "center", NULL);
	} else {
		PortHooks_text(dst, 0, 154, 320, PORT_TEXT("start_a", "or press A"), 8, dim, "center", NULL);
	}
	/* the controls: what the title picture says with the PC's keys */
	PortHooks_rect(dst, 40, 186, 240, 1, 0xFF2E2B28u);
	KG_arrow(dst, 52, 201, -1, 0, stone);
	KG_arrow(dst, 64, 201, 1, 0, stone);
	PortHooks_text(dst, 78, 201, 80, PORT_TEXT("ride", "ride"), 8, stone, "left", NULL);
	KG_arrow(dst, 168, 203, 0, 1, stone);
	PortHooks_text(dst, 180, 201, 20, "/", 8, dim, "left", NULL);
	KG_key(dst, 190, 198, "A", stone);
	PortHooks_text(dst, 211, 201, 90, PORT_TEXT("act", "action"), 8, stone, "left", NULL);
}

/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	if (PORT_STATE(MenuState) != NULL) {
		PortHooks_view(0, 0, 0, 0);
		KG_title(dst);
		return true;
	}
	PlayState *ps = KG_play();
	if (ps == NULL || ps->water == NULL || ps->player == NULL || FlxG_camera == NULL) {
		PortHooks_view(0, 0, 0, 0);
		return false;
	}
	/* The upper screen is full: the 288 x 160 game pixels were shown 400 x 222 with a black strip under the water, so the water
	   of the two screens did not meet (New 3DS, 2026-12-04). At 240 rows 267 of the 288 columns are seen, the middle ones */
	PortHooks_view(((Number)Flash_stageW - 800) / 2, 0, 800, Flash_stageH);
	if (ps->text != NULL) {
		((FlxObject *)ps->text)->x = 16; /* the tips begin at column 10 of 288, at the edge of what is seen */
	}
	if (!KG_deepWater(dst, ps)) {
		return false;
	}
	KG_hud(dst, ps);
	return true;
}
