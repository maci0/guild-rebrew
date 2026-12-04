#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


void __cdecl ch_ValidateCharacterTable(void)
{
	int a;
	int v;

	for (a = (int) ch_CharacterSlots; a < ((int) ch_CharacterSlots + 0xc00); a += 4) {
		v = *(int*) a;
		if (v != 0) {
			ch_ValidateActorPtrs(v);
		}
	}
}
