/* Kingdom: walls get built. The source published on GitHub says `t < HURT_COOLDOWN` in Wall.needsWork; the game everybody
   played (the SWF, 626899_main.swf: kingdom-3ds tools/abc_dump.py) says `t > HURT_COOLDOWN`: no work in the second after a
   hit. With the source's sign the farmers worked at a wall only in its first second, no wall was ever finished and the kingdom
   never grew (seen on a New 3DS, 2026-12-04; the hand port has had it right since 2026-11-07). */
#include "platform/flash/port_hooks.h"

/* as2c-base: 8afc4f083b54 */
bool Wall_needsWork(Wall *self)
{
	return (self->building || self->health < any_to_num(List_get(self->HEALTH, self->stage))) && self->t > self->HURT_COOLDOWN;
}
