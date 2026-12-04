#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int);
OBJECT_INSTANCE* __cdecl gm_NextEntityQueryMatch(void);
WEAPON_SPEC* __cdecl gm_LookupWeaponSpec(int);
int __cdecl cm_SendSellObjekt(int, int, int, int, char, int);

/* ADDRESS: GOLDDE 0x004bbe80 */
void __cdecl gm_RemoveSpecialTableItems(char* entity)
{
	OBJECT_INSTANCE* p;
	int id;

	for (p = gm_QueryEntities(*(int*) (entity + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		id = p->type.u16;
		if (gm_LookupWeaponSpec(id) != 0) {
			cm_SendSellObjekt(-1, *(int*) (entity + 4), id, p->f_e, (*(char*)&gm_ActiveTownIndex), 0);
		}
	}
}
