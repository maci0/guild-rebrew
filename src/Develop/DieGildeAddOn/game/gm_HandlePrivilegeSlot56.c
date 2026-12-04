/* Owned (both targets) by src/GOLDTL.gm_HandleSkill3Rank4Privilege.c. */
#include "Develop/DieGildeAddOn/game/game_data.h"

int  __cdecl d2_ShowPrivilegMessage(void*, int, int);
void __cdecl io_FormatTextBuffer(void*, int, ...);


/* ADDRESS: GOLD 0x004f8070 */
/* ADDRESS: GOLDTL 0x004fa460 */
/* ADDRESS: GOLDDE 0x004e6240 */
int __cdecl gm_HandlePrivilegeSlot56(void* a1, void* a2)
{
	char buf[0x100];

	if (*(int*) a2 != 3 && *(int*) a2 != 1) {
		return 1;
	}
	if ((*(unsigned int*) ((char*) a1 + 0x1cc) & 0x400) == 0) {
		return 1;
	}
	if (*(int*) a2 == 3 && *((char*) a1 + 2) == 6) {
		io_FormatTextBuffer(buf, 0x1e22,
		    0x277 + (*((char*) a1 + 9) != 0 ? 0x28 : 0), 0x16bb);
		d2_ShowPrivilegMessage(buf, 0, 0x657c7);
		return 2;
	}
	if (*(int*) a2 == 1 && *((char*) a1 + 2) == 6) {
		io_FormatTextBuffer((char*) a2 + 0x14, (int) "%s", 0x1e21);
	}
	return 2;
}
