/* clang-format off */
#include "client_table_names.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

/* SIZE 0x21c */
typedef struct {
	char pad0[0x16c];
	unsigned char* home;
	char pad170[0x184 - 0x170];
	char* view;
	char pad188[0x21c - 0x188];
} Obj;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void ch_PreloadCharacterMotions(char* view, int n, ...);

/* ADDRESS: GOLDDETL 0x00501110 */
/* ADDRESS: GOLDDE 0x00512f30 */
void ch_PreloadBuildingMotions(unsigned char* home)
{
	BuildingMotionSet* s;
	int k;
	unsigned char* rec;
	int i;

	rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*home];
	for (k = 0; ch_BuildingMotionSets[k].key != 0; k++) {
		if (ch_BuildingMotionSets[k].key == (((BUILDING_PROTOTYPE*) rec)->category)) {
			break;
		}
	}
	s = &ch_BuildingMotionSets[k];
	ch_CollectContextCharacters(home);
	for (i = 0; i < 768; i++) {
		if ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184) != 0 &&
			((*(unsigned char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c) == home ||
			 *(int*) ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184) + 0x2c) ==
				 *(int*) (home + 1))) {
			ch_PreloadCharacterMotions(
				(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_184),
				0x10,
				s->names[0],
				s->names[1],
				s->names[2],
				s->names[3],
				s->names[4],
				s->names[5],
				s->names[6],
				s->names[7],
				s->names[8],
				s->names[9],
				s->names[10],
				s->names[11],
				s->names[12],
				s->names[13],
				s->names[14],
				s->names[15]
			);
		}
	}
}
