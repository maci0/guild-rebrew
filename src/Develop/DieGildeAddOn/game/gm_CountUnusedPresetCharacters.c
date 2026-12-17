/* clang-format off */
#include "Develop/DieGildeAddOn/game/gm_preset_character_slot.h"
/* clang-format on */

int gm_CountUnusedPresetCharacters(void)
{
	int n;
	unsigned int i;

	n = 0;
	for (i = 0; i < 32; i++) {
		if (gm_PresetCharacterSlots[i].state == 0) {
			n++;
		}
	}
	return n;
}
