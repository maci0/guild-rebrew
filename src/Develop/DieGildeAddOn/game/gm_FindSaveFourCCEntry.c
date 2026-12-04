#include "Develop/DieGildeAddOn/game/g_68e020.h"


/* ADDRESS: GOLDTL 0x004ef000 */
int* __cdecl gm_FindSaveFourCCEntry(int id)
{
	unsigned int i;

	for (i = 0; i < 0x20; i++) {
		if (gm_PresetCharacterSlots[i].key == id)
			return (int*) &gm_PresetCharacterSlots[i];
	}
	return 0;
}
