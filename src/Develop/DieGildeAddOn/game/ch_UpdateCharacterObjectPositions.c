/* clang-format off */
#include "Develop/DieGildeAddOn/game/ch_motion.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00402520 */
/* ADDRESS: GOLDDE 0x004027b0 */
void ch_UpdateCharacterObjectPositions(void)
{
	void** p;
	void* e;

	p = ch_CharacterSlots;
	do {
		e = *p;
		if (e != 0 && (*(unsigned char*) ((char*) e + 0x8c) & 1) != 0 && *(int*) ((char*) e + 0x88) == d3_ActiveScene) {
			d3_SetObjectPosition(*(int*) ((char*) e + 0x34), (char*) e + 0x54);
		}
		p++;
	} while ((int) p < (int) (ch_CharacterSlots + 0x300));
}
