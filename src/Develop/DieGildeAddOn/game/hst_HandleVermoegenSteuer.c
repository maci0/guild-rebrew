


#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern char gm_EntityIdField[];


BUILDING_RECORD* __cdecl gm_GetGuildHall(int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl atoi(char*);
int __cdecl gm_IsSlotActivePerson(int);
#include "Develop/DieGildeAddOn/game/spiel.h"
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, int, int);

/* ADDRESS: GOLDDE 0x0049e700 */
int __cdecl hst_HandleVermoegenSteuer(int sel, int id, char* arg)
{
	BUILDING_RECORD* city;
	OBJECT_INSTANCE* obj;
	float scale;
	int i;

	city = gm_GetGuildHall(1);
	if (city == 0)
		return 0;
	obj = gm_QueryEntities(city->f_5d.s32, 2, 6, 0, 0x115);
	if (obj == 0)
		return 0;
	if (*arg != '-')
		return 0;
	scale = (float) atoi(arg + 1) * 0.01f;
	for (i = 0; i < 0x300; i++) {
		if (gm_IsSlotActivePerson(i) != 0) {
			cm_RequestTransferCurrencyNoKill(obj->entity_id.s32, *(int*) (gm_EntityIdField + i * 0x21c), 0,
			    ((float) gm_CalcPersonWealth(*(unsigned short*) (gm_EntityIdField + i * 0x21c - 4)) * scale));
		}
	}
	return 1;
}
