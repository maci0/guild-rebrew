#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/entity_record.h"
int gm_GetBuildingTechEffect(unsigned char* p, int a, int b);
char* gm_FindBuildingOwner(int arg1);
char* gm_LookupEntityRecordById(int id);
float gm_GetEntityHealthRatio(char* e);
float gm_CalcAvgEntityFavor(int k, int n, int* ids);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* ADDRESS: GOLDTL 0x00510260 */
/* ADDRESS: GOLDDE 0x004faf30 */
float gm_CalcBuildingProductivity(unsigned char* buildingData, int countArg, int idsAddress)
{
	float bonus;
	int count;
	float sum;
	float f = 0.0f;
	float a = 0.0f;
	int i;
	char* typePrototype;
	char* e;
	char* ent;

	count = 0;
	sum = 0.0f;
	i = 0;
	bonus = 0.0f;
	typePrototype = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(int) *buildingData];
	a = gm_GetBuildingTechEffect(buildingData, 1, 1) * 0.01 + 1.0;
	e = gm_FindBuildingOwner((int) buildingData);
	if (e == 0) {
		e = (char*) gm_EntitySlotTable + (int) *(unsigned short*) (buildingData + 0x27) * sizeof(ENTITY_RECORD);
	}
	if (((ENTITY_SLOT*) e)->entity_state.u8 == 6 || ((ENTITY_SLOT*) e)->entity_state.u8 == 7) {
		f = (((ENTITY_SLOT*) e)->slot_name.u8[1] * 0.000992063492063492);
	}
	else {
		f = 0.0f;
	}
	f = f + a;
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
		a = sum * (1.0f / count);
		bonus = (1.0f / count) * bonus;
	}
	sum = (gm_CalcAvgEntityFavor(*(unsigned short*) (buildingData + 0x27), countArg, idsAddress) - 0.5);
	sum = (sum * 0.25);
	if (*(unsigned short*) (buildingData + 0x5a) & 0x1000) {
		f = f + 0.1f;
	}
	sum = (sum + f + (*(int*) (buildingData + 0x41) - 2) * 0.1);
	return (bonus + a) * sum;
}
