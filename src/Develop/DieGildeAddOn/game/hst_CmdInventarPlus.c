/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDDETL 0x004a00f0 */
/* ADDRESS: GOLDDE 0x004b1c90 */
int hst_CmdInventarPlus(char* tbl, int idx, char* arg)
{
	ENTITY_SLOT* e;
	char* s;
	int r;

	e = gm_LookupEntityRecordById(*(int*) (tbl + idx * 8 + 4));
	if (e != 0 && gm_IsSlotActivePerson(e->entity_index.u16) != 0 && *arg == '-') {
		s = arg + 1;
		if (strlen(s) >= 4) {
			s += 3;
			tolower(s + 1);
			r = gm_FindObjektPrototypeByName(s);
			if (r != 0) {
				cm_SendSellObjekt(e->entity_id.s32, -1, r, 1, gm_ActiveTownIndex, 0);
				return 1;
			}
		}
	}
	return 0;
}
