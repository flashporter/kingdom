/* Kingdom: trolls come in pairs; the SWF's loop is `while (amount > 0)`, the published source's `while (amount)`, which never
   ends with an odd number (see Wall.c). */
#include "platform/flash/port_hooks.h"

/* as2c-base: 15755805a609 */
void PlayState_spawnTrolls(PlayState *self, int32_t amount)
{
	if (amount > 0) {
		PlayState_spawnTrolls__base(self, amount + (amount & 1));
	}
}
