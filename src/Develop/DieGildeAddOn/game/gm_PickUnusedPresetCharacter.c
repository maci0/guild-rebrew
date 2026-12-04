


#include "Develop/DieGildeAddOn/game/g_68e020.h"

extern double dbl_0_001;

unsigned short __cdecl gm_RandomMod(unsigned short n);

/* ADDRESS: GOLDDE 0x004db340 */
char* __cdecl gm_PickUnusedPresetCharacter(void)
{
	unsigned int idx;
	int counter;
	unsigned int off;
	float* cursor;
	int n;

	idx = gm_RandomMod(0x20);
	counter = 0x20;
	while (counter != 0) {
		if (((char*) gm_PresetCharacterSlots)[0xf2 + idx * 244] == 0) {
			goto found;
		}
		counter--;
		idx = (idx + 1) & 0x1f;
	}
	return 0;
found:
	off = idx * 244;
	cursor = (float*) ((char*) gm_PresetCharacterSlots + 0x30 + off);
	n = 0xe;
	do {
		*cursor = (cursor[-1] * dbl_0_001);
		cursor += 3;
		n--;
	} while (n != 0);
	((char*) gm_PresetCharacterSlots)[0xf2 + off] = 1;
	return (char*) gm_PresetCharacterSlots + off;
}
