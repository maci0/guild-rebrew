/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef int (*GM_PRIVILEGE_FN)(char*, int);

/* ADDRESS: GOLDDETL 0x004e6390 */
/* ADDRESS: GOLDDE 0x004f81c0 */
int gm_CheckPrivilege(int index, char* a2, int a3)
{
	if (index >= 0x3a) {
		return 0x40;
	}
	if (a2 == 0) {
		return 0x40;
	}
	if (*(unsigned char*) (a2 + 2) >= 0xa) {
		return 1;
	}
	return (*(GM_PRIVILEGE_FN*) (gm_PrivilegeHandlers + index * 4))(a2, a3);
}
