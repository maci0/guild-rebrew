


#include <string.h>
#include "Develop/DieGildeAddOn/game/spiel.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_IsSlotActivePerson(unsigned short);
int __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDDE 0x004a00f0 */
int __cdecl hst_CmdInventarPlus(char* tbl, int idx, char* arg)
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
