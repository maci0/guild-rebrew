/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
void d3_BindEntitySceneObject(char* obj, unsigned char* ent, int kind);

/* ADDRESS: GOLDDETL 0x0050b780 */
char d3_BindBuildingSceneObjects(char* e)
{
	int i;
	char* r;

	for (i = 0; i < 0x100; i++) {
		r = ((char*) lpGebaeudeINST) + i * 0xa9;
		if (*r != 0 && *(int*) (e + 0x204) == ((BUILDING_RECORD*) r)->entity_id.s32) {
			d3_BindEntitySceneObject(e, r, 2);
		}
	}
	return 1;
}
