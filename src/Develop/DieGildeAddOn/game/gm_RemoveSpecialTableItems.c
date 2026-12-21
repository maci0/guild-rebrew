#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/weapon_spec.h"

OBJECT_INSTANCE* gm_QueryEntities(int, int, int);
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
WEAPON_SPEC* gm_LookupWeaponSpec(int);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLDDETL 0x004bbe80 */
/* ADDRESS: GOLDDE 0x004cdb20 */
void gm_RemoveSpecialTableItems(char* entity)
{
	OBJECT_INSTANCE* p;
	int id;

	for (p = gm_QueryEntities(*(int*) (entity + 0x178), 1, 5); p != 0; p = gm_NextEntityQueryMatch()) {
		id = p->type.u16;
		if (gm_LookupWeaponSpec(id) != 0) {
			cm_SendSellObjekt(-1, *(int*) (entity + 4), id, p->quantity, (*(char*) &gm_ActiveTownIndex), 0);
		}
	}
}
