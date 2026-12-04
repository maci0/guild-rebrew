#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char* d2_VisitedBuilding;
extern unsigned char* lpGebaeudePROT;
extern char str_empty[];

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int);
void __cdecl d2_EnterBuildingObjekt(char*, int, char*);

/* ADDRESS: GOLDDE 0x00565b00 */
void __cdecl d2_FocusTutorialBuilding0x12(int a)
{
	char* e;
	char* r;

	if (a == 0) {
		if (((unsigned char*)d2_VisitedBuilding) == 0 || ((char)(((BUILDING_PROTOTYPE*)lpGebaeudePROT)[*((unsigned char*)d2_VisitedBuilding)].category)) != 0x12) {
			e = gm_StartFilteredEntitySearch(1, 5, 0x12);
			if (e != 0) {
				r = gm_QueryEntities(((BUILDING_RECORD*) e)->f_5d.s32, 1, 0, 0x74);
				if (r != 0) {
					d2_EnterBuildingObjekt(e, ((OBJECT_INSTANCE*) r)->entity_id.s32, str_empty);
				}
			}
		}
	}
}
