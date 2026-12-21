#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>

void SelectTextureSet(char*, int, int, int);

/* ADDRESS: GOLDDETL 0x00501060 */
/* ADDRESS: GOLDDE 0x00512e80 */
char d3_ApplyBuildingTextureSet(char* obj, unsigned char* ent)
{
	BUILDING_PROTOTYPE* proto;
	int max_level;
	int state;
	int i;

	proto = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*ent];
	max_level = proto->level - 1;
	if (proto->category == 2) {
		max_level++;
	}
	state = ((D3_OBJECT*) obj)->scene_kind;
	if (state == 2 || state == 4 || state == 3) {
		return 1;
	}
	if (strncmp(obj, "pfl_", 4) != 0 && strncmp(obj, "vg_", 3) != 0 && strncmp(obj, "!vg_", 4) != 0) {
		for (i = 0; i <= max_level; i++) {
			SelectTextureSet(obj, *(int*) (obj + 0x1cc), i, 1);
		}
	}
	return 1;
}
