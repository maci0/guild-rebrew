/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

char* gm_QueryEntities(int, int, int, int);
char* he_StartHandlungSearch(int, int, int, int, int);
void d2_RunStammtischDialog(char*, char*);
void d2_RunPlayerStammtischDialog(int building, int table);

/* ADDRESS: GOLDDETL 0x00587380 */
/* ADDRESS: GOLDDE 0x00599240 */
void d2_OpenStammtischDialog(char* building, char* room)
{
	char* table;

	table = gm_QueryEntities(*(int*) (room + 0x14), 1, 0, 0x12d);
	if (table != 0 && he_StartHandlungSearch(2, 0, 0x2a, 3, *(int*) (building + 1)) != 0) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_index ==
			*(unsigned short*) (building + 0x27)) {
			d2_RunStammtischDialog(building, table);
		}
		else {
			d2_RunPlayerStammtischDialog((int) building, (int) table);
		}
	}
	d3_EndCameraAndUiMode();
}
