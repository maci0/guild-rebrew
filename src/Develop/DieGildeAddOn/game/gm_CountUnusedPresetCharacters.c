

#include "Develop/DieGildeAddOn/game/g_68e020.h"


int __cdecl gm_CountUnusedPresetCharacters(void)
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
