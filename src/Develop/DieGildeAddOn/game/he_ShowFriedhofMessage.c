/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"



#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
void io_FormatTextBuffer(void*, int, int, int, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597ac0 */
/* ADDRESS: GOLDDE 0x005a9af0 */
void he_ShowFriedhofMessage(ENTITY_SLOT* recipient, ENTITY_SLOT* a2, ENTITY_SLOT* a3)
{
	io_FormatTextBuffer(
		io_MessageFormatBuf,
		0x40af,
		0x40a3,
		a2->entity_index.u16,
		a2->home_building.s32,
		a3->entity_index.u16
	);
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x5fa, str_NACHRICHTEN_FRIEDHOF_00);
}
