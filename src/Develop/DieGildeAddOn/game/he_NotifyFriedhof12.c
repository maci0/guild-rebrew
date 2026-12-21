/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char str_NACHRICHTEN_FRIEDHOF_12[] = "_NACHRICHTEN_FRIEDHOF_12";

int gm_RandomMod(int);
void io_FormatTextBuffer(void*, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597960 */
/* ADDRESS: GOLDDE 0x005a9990 */
void he_NotifyFriedhof12(ENTITY_SLOT* recipient)
{
	io_FormatTextBuffer(io_MessageFormatBuf, 0x40a8, (gm_RandomMod(3) & 0xffff) + 0x40a9);
	he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5fb, str_NACHRICHTEN_FRIEDHOF_12);
}
