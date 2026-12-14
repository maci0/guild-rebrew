#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_ch_Create_Character[];

#include <string.h>

int m_alloc(int, char*);

/* ADDRESS: GOLD 0x00402a30 */
/* ADDRESS: GOLDTL 0x00403270 */
/* ADDRESS: GOLDDE 0x004027a0 */
void* ch_AllocateCharacterSlot(int index)
{
	void* p;

	p = (void*) m_alloc(0x244, str_ch_Create_Character);
	memset(p, 0, 0x244);
	if (ch_CharacterSlots[index] != 0) {
		return 0;
	}
	ch_CharacterSlots[index] = p;
	*(int*) p = index;
	return p;
}
