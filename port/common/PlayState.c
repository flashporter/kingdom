/* Kingdom: trolls come in pairs; the SWF's loop is `while (amount > 0)`, the published source's `while (amount)`, which never
   ends with an odd number (see Wall.c). And the progress is kept on the card (MenuState.c goes on from it). */
#include "platform/flash/port_hooks.h"

extern int KG_saveDay;

/* setProgress runs the dawn's own save before the coins are right */
static bool KG_restoring;

/* as2c-base: 15755805a609 */
void PlayState_spawnTrolls(PlayState *self, int32_t amount)
{
	if (amount > 0) {
		PlayState_spawnTrolls__base(self, amount + (amount & 1));
	}
}

/* The progress, as the original makes it at every dawn. ADAPTATION: the original keeps it in memory only. The first dawn
   comes ten seconds into a game: it does not write over the save of a longer game, the second one does. */
/* as2c-base: 3eef5f4d5298 */
void PlayState_saveProgress(PlayState *self)
{
	PlayState_saveProgress__base(self);
	int day = (int)MochiDigits_get_value(self->day);
	if (!KG_restoring && (day > 1 || KG_saveDay <= 1) && NativeFile_writeData("kingdom", self->savedProgress)) {
		KG_saveDay = day;
	}
}

/* ADAPTATION: the original reads only the first digit of the coins (12 came back as 1), and the shops' supplies one place
   off (String.match gives the whole match first: no bows, and the bows' number as the scythes'). They come back as they
   were saved. */
/* as2c-base: 279a606ed93a */
void PlayState_setProgress(PlayState *self, const char *s)
{
	KG_restoring = true;
	PlayState_setProgress__base(self, s);
	KG_restoring = false;
	const char *supply = strstr(s, " S"), *gold = strstr(s, " G");
	if (supply != NULL && supply[2] >= '0' && supply[2] <= '9' && supply[3] >= '0' && supply[3] <= '9') {
		Shop_setSupply((Shop *)List_getObj(self->shops->members, 0), supply[2] - '0');
		Shop_setSupply((Shop *)List_getObj(self->shops->members, 1), supply[3] - '0');
	}
	if (gold != NULL) {
		Player *player = (Player *)self->player;
		Player_changeCoins(player, atoi(gold + 2) - player->coins);
	}
	PlayState_saveProgress(self);
}
