/* Kingdom's lower screen, as the hand port drew it (kingdom-3ds platform/3ds/gpu.c draw_deep and main.c
   draw_hud): in PlayState the water goes on below the top screen, deeper, at the top screen's scale, so the
   two screens read as one picture; over it the coin pouch, big, and what the next coin would go to.
   Elsewhere (title, game over) the stage as usual.
   ADAPTATION: Flash has no second screen. The original water band is 44 rows; below it the water keeps
   the band's last shade (0x66 black over the base colour) and the reflection goes on up through the
   scene, then the sky (its top row, repeated). */
#include "platform/flash/port_hooks.h"
#include "platform/flash/flash_port.h"

static PlayState *KG_play(void)
{
	FlxState *s = FlxG__game != NULL ? FlxG__game->_state : NULL;
	return s != NULL && as3_is(s, &PlayState_class) ? (PlayState *)s : NULL;
}

/* the deep water (made by port/common/FlxSprite.c when the water was drawn: KG_deep, water rows) */
extern BitmapData *KG_deep;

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

/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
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
