#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/client_types.h"
#pragma pack(push, 1)
typedef GM_RECIPE_ENTRY Rec15;
/* SIZE 0x15 */
#pragma pack(pop)

extern GM_RECIPE_ENTRY gm_RecipeTable[37];

OBJECT_INSTANCE* gm_QueryEntities(int list, int arg_count, int filter_kind, int filter_word_2, ...);

/* ADDRESS: GOLDDETL 0x004ef5d0 */
/* ADDRESS: GOLDDE 0x00501400 */
void gm_InitBuildingStartingGoods(BUILDING_RECORD* e)
{
	OBJECT_INSTANCE* o;
	int i;
	int j;

	for (i = 0; i < 37; i++) {
		if (e->type.u8 == gm_RecipeTable[i].k) {
			o = gm_QueryEntities(e->object_list_head.s32, 2, 6, 0, 0xff);
			if (o == 0) {
				o = (OBJECT_INSTANCE*) gm_AllocObjekt(e->entity_id.s32, 0xff, 1);
				if (o == 0) {
					continue;
				}
			}
			for (j = 0; j < 10; j++) {
				if (gm_RecipeTable[i].ids[j] != 0 && !gm_QueryEntities(o->children, 1, 0, gm_RecipeTable[i].ids[j])) {
					gm_AllocObjekt(o->entity_id.s32, gm_RecipeTable[i].ids[j], 2);
				}
			}
		}
	}
}
