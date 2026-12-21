#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char* lpGebaeudePROT;
int gm_GetBuildingTechEffect(unsigned char* p, int a, int b);
char* gm_LookupEntityRecordById(int id);
float gm_GetEntityHealthRatio(char* e);
float gm_CalcAvgEntityFavor(int k, int n, int* ids);
#include "Develop/DieGildeAddOn/game/building_prototype.h"

/* ADDRESS: GOLDDETL 0x004f89e0 */
/* ADDRESS: GOLD 0x0050a810 */
/* ADDRESS: GOLDTL 0x0050dc90 */
/* ADDRESS: GOLDDE 0x0050a810 */
char* gm_FindBuildingOwner(int building)
{
	int i;
	int cursor;
	char* record;

	record = 0;
	if (building == 0) {
		return record;
	}
	i = 0;
	cursor = (int) (gm_EntitySlotTable + 2);
	while (cursor < (int) (gm_EntitySlotTable + 2 + 768 * (int) sizeof(ENTITY_RECORD))) {
		if (*(char*) (cursor + 0x162) != 0 && *(int*) (cursor + 0x16a) == building) {
			if (*(char*) cursor == 6 || *(char*) cursor == 7 || *(char*) cursor == 1 || *(char*) cursor == 2) {
				record = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
				break;
			}
		}
		cursor += (int) sizeof(ENTITY_RECORD);
		i++;
	}
	return record;
}

/* ADDRESS: GOLDTL 0x00510260 */
/* ADDRESS: GOLDDETL 0x004faf30 */
/* ADDRESS: GOLD 0x0050cdc0 */
/* ADDRESS: GOLDDE 0x0050cdc0 */
float gm_CalcBuildingProductivity(unsigned char* buildingData, int countArg, int idsAddress)
{
	float a;
	float avg;
	float f;
	float sum;
	float bonus;
	int count;
	int i;
	char* typePrototype;
	char* e;
	char* ent;

	avg = 0.0f;
	i = 0;
	count = 0;
	sum = 0.0f;
	bonus = 0.0f;
	typePrototype = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(int) *buildingData];
	a = gm_GetBuildingTechEffect(buildingData, 1, 1) * 0.01 + 1.0;
	e = gm_FindBuildingOwner((int) buildingData);
	if (e == 0) {
		e = (char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(int) *(unsigned short*) (buildingData + 0x27)];
	}
	a += (((ENTITY_SLOT*) e)->entity_state.u8 == 6 || ((ENTITY_SLOT*) e)->entity_state.u8 == 7)
			 ? (float) (((ENTITY_SLOT*) e)->slot_name.u8[1] * 0.000992063492063492)
			 : 0.0f;
	if (countArg > 0) {
		do {
			if (((int*) idsAddress)[i] != -1) {
				ent = gm_LookupEntityRecordById(((int*) idsAddress)[i]);
				if (ent != 0) {
					sum = (gm_GetEntityHealthRatio(ent) + sum);
					if (typePrototype[0x22f] == ent[0x165]) {
						bonus = (bonus + 0.3);
					}
					count++;
				}
			}
			i++;
		} while (i < countArg);
	}
	if (count != 0) {
		avg = sum * (1.0f / count);
		bonus = (1.0f / count) * bonus;
	}
	f = (gm_CalcAvgEntityFavor(*(unsigned short*) (buildingData + 0x27), countArg, (int*) idsAddress) - 0.5);
	f = (f * 0.25);
	if (*(unsigned short*) (buildingData + 0x5a) & 0x1000) {
		a = a + 0.1f;
	}
	f = (f + a + (*(int*) (buildingData + 0x41) - 2) * 0.1);
	return (bonus + avg) * f;
}
