/* Kingdom: the title goes on from the last save (PlayState.c writes it at every dawn).
   ADAPTATION: the original keeps its progress in memory only (PlayState.savedProgress): the next try after a game over
   goes on from the last dawn, and closing the page loses it. On the console the progress is a file beside the game's
   other data, and while there is one, the click of the title (A, a touch, the mouse) goes on from it and X
   (port.json: key N) or the button of the lower screen begins a new game. */
#include "platform/flash/port_hooks.h"

/* the day the save was made on, 0: none (PortHooks.c's title, PlayState.c's first day) */
int KG_saveDay;

/* the saved text when it is whole, as PlayState.setProgress reads it ("D3 A12 X1713 B2 P0 F2 H4 W010011 C1 S01 G3"),
   else NULL: a damaged file is no save, and never ends the game */
static const char *KG_readSave(int *day)
{
	const char *s = NativeFile_readData("kingdom");
	int d, phase, x, beggars, poor, farmers, hunters, castle, bows, scythes, gold, end = 0;
	char walls[8];
	*day = 0;
	if (s == NULL || sscanf(s, "D%d A%d X%d B%d P%d F%d H%d W%7[0-9] C%1d S%1d%1d G%d%n", &d, &phase, &x, &beggars, &poor,
			&farmers, &hunters, walls, &castle, &bows, &scythes, &gold, &end) != 12 || s[end] != 0) {
		return NULL;
	}
	if (d < 1 || phase < 1 || x < 0 || strlen(walls) != 6 || gold < 0 || beggars < 0 || beggars > 999 || poor < 0 ||
			poor > 999 || farmers < 0 || farmers > 999 || hunters < 0 || hunters > 999) {
		return NULL;
	}
	*day = d;
	return s;
}

/* as2c-base: b6a7ef48d55c */
void MenuState_create(MenuState *self)
{
	MenuState_create__base(self);
	KG_readSave(&KG_saveDay);
}

/* as2c-base: d33c6957e6fb */
void MenuState_update(MenuState *self)
{
	MenuState_update__base(self);
	FlxState *next = FlxG__game->_requestedState;
	if (KG_saveDay == 0) {
		return;
	}
	if (next != NULL && next != (FlxState *)self && as3_is(next, &PlayState_class)) {
		/* the click of the title: the state it made begins at the save */
		const char *s = KG_readSave(&KG_saveDay);
		PlayState *play = (PlayState *)next;
		AS3_STORE_FIELD(const char *, play, play->restoreProgress, s);
	} else if (next == (FlxState *)self && Input_justPressed((Input *)FlxG_keys, "N")) {
		Mouse_hide((Mouse *)FlxG_mouse);
		FlxG_switchState((FlxState *)PlayState_new(NULL));
	}
}
