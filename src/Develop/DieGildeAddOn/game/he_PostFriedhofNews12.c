/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int gm_RandomMod(int);
void io_FormatTextBuffer(void*, int, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLD 0x005a9ae0 */
void he_PostFriedhofNews12(void* a1)
{
	io_FormatTextBuffer(io_MessageFormatBuf, 0x40a8, (gm_RandomMod(3) & 0xffff) + 0x40a9);
	he_PostEntityMessage(*(int*) ((char*) a1 + 4), -1, io_MessageFormatBuf, 1, 0x5fb, "_NACHRICHTEN_FRIEDHOF_12");
}
