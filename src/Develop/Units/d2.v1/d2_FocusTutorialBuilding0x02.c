#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_player.h"

char* gm_StartFilteredEntitySearch(int, int, int, int, int);
char* gm_QueryEntities(int, int, int, int);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);

/* ADDRESS: GOLDDETL 0x00565b70 */
/* ADDRESS: GOLDDE 0x00577540 */
void d2_FocusTutorialBuilding0x02(int a)
{
	char* e;
	char* r;

	if (a == 0) {
		if (((unsigned char*) d2_VisitedBuilding) == 0 ||
			((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*((unsigned char*) d2_VisitedBuilding)].category) != 2) {
			e = gm_StartFilteredEntitySearch(2, 5, 2, 4, gm_LocalPlayerSlot);
			if (e != 0) {
				r = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 1, 0, 0x13);
				if (r != 0) {
					d2_EnterBuildingObjekt(e, ((OBJECT_INSTANCE*) r)->entity_id.s32, str_empty);
				}
			}
		}
	}
}
