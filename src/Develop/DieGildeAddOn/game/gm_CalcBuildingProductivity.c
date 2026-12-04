#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char* lpGebaeudePROT;
extern char gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/entity_record.h"
int __cdecl gm_GetBuildingTechEffect(unsigned char* p, int a, int b);
char* __cdecl gm_FindBuildingOwner(int arg1);
char* __cdecl gm_LookupEntityRecordById(int id);
float __cdecl gm_GetEntityHealthRatio(char* e);
float __cdecl gm_CalcAvgEntityFavor(int k, int n, int* ids);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* ADDRESS: GOLDTL 0x00510260 */
/* ADDRESS: GOLDDE 0x004faf30 */
float __cdecl gm_CalcBuildingProductivity(unsigned char* buildingData, int countArg, int idsAddress)
{
	float a;
	float f;
	float sum;
	float avg;
	float bonus;
	int count;
	int i;
	char* typePrototype;
	char* e;
	char* ent;
	int* arr;

	arr = (int*) idsAddress;
	i = 0;
	avg = 0.0f;
	count = 0;
	sum = 0.0f;
	bonus = 0.0f;
	typePrototype = (char*)&((BUILDING_PROTOTYPE*)lpGebaeudePROT)[(int) *buildingData];
	a = gm_GetBuildingTechEffect(buildingData, 1, 1) * 0.01 + 1.0;
	e = gm_FindBuildingOwner((int) buildingData);
	if (e == 0) {
		e = (char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[(int) *(unsigned short*) (buildingData + 0x27)];
	}
	if (((ENTITY_SLOT*) e)->entity_state.u8 == 6 || ((ENTITY_SLOT*) e)->entity_state.u8 == 7) {
		f = (((ENTITY_SLOT*) e)->slot_name.u8[1] * 0.000992063492063492);
	} else {
		f = 0.0f;
	}
	a = a + f;
	if (countArg > 0) {
		do {
			if (arr[i] != -1) {
				ent = gm_LookupEntityRecordById(arr[i]);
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
	f = (gm_CalcAvgEntityFavor(*(unsigned short*) (buildingData + 0x27), countArg, idsAddress) - 0.5);
	f = (f * 0.25);
	if (*(unsigned short*) (buildingData + 0x5a) & 0x1000) {
		a = a + 0.1f;
	}
	f = (f + a + (*(int*) (buildingData + 0x41) - 2) * 0.1);
	return (bonus + avg) * f;
}
