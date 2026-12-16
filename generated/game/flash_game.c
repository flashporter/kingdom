/* written by tools/port.py --mode translated from the [SWF] metadata and port.json: do not edit */
#include "platform/flash/flash_port.h"

static const FlashKey keys[] = {
	{PORT_BTN_A, 65536, "MenuState", NULL},
	{PORT_BTN_TOUCH, 65536, "MenuState", NULL},
	{PORT_BTN_X, 78, "MenuState", NULL},
	{PORT_BTN_LEFT, 37, NULL, NULL},
	{PORT_BTN_RIGHT, 39, NULL, NULL},
	{PORT_BTN_DOWN, 40, NULL, NULL},
	{PORT_BTN_A, 40, NULL, NULL},
	{PORT_BTN_A, 65536, "PlayState", NULL},
	{PORT_BTN_A, 65536, "GameOverState", NULL},
	{PORT_BTN_START, 32, NULL, NULL},
	{PORT_BTN_START, 13, NULL, NULL},
	{0, 0, NULL, NULL}};
static const char *const languages[] = {"en", "English", NULL};
const FlashGame Flash_game = {"Kingdom", "Preloader", 864, 480, 0x000000, 24.0, keys, {NULL, NULL, 0}, NULL, false, false, languages};
