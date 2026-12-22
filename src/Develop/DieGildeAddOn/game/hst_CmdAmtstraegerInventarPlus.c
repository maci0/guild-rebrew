/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char g_7f4e09[];
/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDTL 0x004b0a90 */
/* ADDRESS: GOLDDETL 0x0049edb0 */
/* ADDRESS: GOLDDE 0x004b0950 */
/* ADDRESS: GOLD 0x004b0950 */
int hst_CmdAmtstraegerInventarPlus(int unused0, int unused1, char* arg)
{
	char* s;
	int objId;
	int i;
	char* slot;

	if (*arg != '-') {
		return 0;
	}
	s = arg + 1;
	if (strlen(s) < 4) {
		return 0;
	}
	s += 3;
	tolower(s + 1);
	objId = gm_FindObjektPrototypeByName(s);
	if (objId == 0) {
		return 0;
	}
	for (i = 0, slot = (char*) &g_7f4e09; (int) slot < ((int) &g_7f4e09 + 0x65400); slot += 0x21c, i++) {
		if (gm_IsSlotActivePerson(i) != 0) {
			if (*(slot - 3) != 0 || *slot != 0) {
				cm_SendSellObjekt(*(int*) (slot - 0x165), -1, objId, 1, gm_ActiveTownIndex, 0);
			}
		}
	}
	return 1;
}
