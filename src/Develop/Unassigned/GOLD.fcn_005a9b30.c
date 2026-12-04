#include "Develop/DieGildeAddOn/game/game_data.h"

int __cdecl gm_RandomMod(int);
void __cdecl io_FormatTextBuffer(void*, int, int);
void __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLD 0x005a9b30 */
void __cdecl he_PostFriedhofNews13(void* a1)
{
	io_FormatTextBuffer(io_MessageFormatBuf, 0x40ac, (gm_RandomMod(3) & 0xffff) + 0x40a9);
	he_PostEntityMessage(*(int*) ((char*) a1 + 4), -1, io_MessageFormatBuf, 1, 0x5fb,
	    "_NACHRICHTEN_FRIEDHOF_13");
}
