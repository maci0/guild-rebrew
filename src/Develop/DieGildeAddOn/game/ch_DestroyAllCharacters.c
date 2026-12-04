#include "Develop/Unassigned/unassigned.h"

// ch_DestroyAllCharacters — clear node table 0x1468ae0..0x14696e0.

int __cdecl ch_DestroyCharacter(int);

void __cdecl ch_DestroyAllCharacters(void)
{
	int p;
	for (p = (int) ch_CharacterSlots; p < ((int) ch_CharacterSlots + 0xc00); p += 4) {
		if (*(int*) p != 0) {
			ch_DestroyCharacter(*(int*) p);
			*(int*) p = 0;
		}
	}
}
