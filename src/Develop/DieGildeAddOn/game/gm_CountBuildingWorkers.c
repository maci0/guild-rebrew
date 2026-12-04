#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/building_prototype.h"



ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl ahm_CheckFlag(unsigned char*);

/* ADDRESS: GOLDDE 0x005122e0 */
void __cdecl gm_CountBuildingWorkers(char* o)
{
	int i;
	ENTITY_SLOT* e;
	BUILDING_PROTOTYPE *t;

	*(int*) (o + 0x14) = 0;
	*(int*) (o + 0x18) = 0;
	for (i = 0; i < 8; i++) {
		if (((int*) (o + 0x8c))[i] != -1) {
			e = gm_LookupEntityRecordById(((int*) (o + 0x8c))[i]);
			if (e != 0 && e->home_building.up != 0) {
				t = &((BUILDING_PROTOTYPE *)lpGebaeudePROT)[*e->home_building.up];
				if (e->active.u8 == t->role_22f) {
					(*(int*) (o + 0x14))++;
				} else if (e->active.u8 == t->role_230) {
					(*(int*) (o + 0x18))++;
				} else if (t->category == 0x1e && ahm_CheckFlag((unsigned char *) e) != 0) {
					(*(int*) (o + 0x14))++;
				}
			}
		}
	}
}
