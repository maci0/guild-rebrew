#include "Develop/DieGildeAddOn/game/gm_preset_character_slot.h"


/* ADDRESS: GOLDTL 0x004ef000 */
int* gm_FindSaveFourCCEntry(int id)
{
	unsigned int i;

	for (i = 0; i < 0x20; i++) {
		if (gm_PresetCharacterSlots[i].key == id)
			return (int*) &gm_PresetCharacterSlots[i];
	}
	return 0;
}
