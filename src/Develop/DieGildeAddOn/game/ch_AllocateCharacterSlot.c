#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>

/* ADDRESS: GOLD 0x00402a30 */
/* ADDRESS: GOLDTL 0x00403270 */
/* ADDRESS: GOLDDETL 0x004027a0 */
/* ADDRESS: GOLDDE 0x00402a30 */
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
