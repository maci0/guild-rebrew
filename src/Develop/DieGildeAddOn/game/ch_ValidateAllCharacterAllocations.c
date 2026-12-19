/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* ch_ValidateAllCharacterAllocations -- drop every entry of a pointer table. */

/* ADDRESS: GOLDTL 0x004e7390 */
void ch_ValidateAllCharacterAllocations(void)
{
	int* entry;

	for (entry = (int*) ch_CharacterSlots; (int) entry < (int) (ch_CharacterSlots + 0x300); entry++) {
		if (*entry != 0) {
			ch_AssertValidCharacterSlot(*entry);
		}
	}
}
