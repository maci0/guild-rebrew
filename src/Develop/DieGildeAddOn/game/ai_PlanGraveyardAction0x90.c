#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct ENTITY_FAVOR_FILTER {
	int filterLo;
	int filterHi;
} ENTITY_FAVOR_FILTER;
/* SIZE 0x8 */

extern char* ai_FeudTargetEntity;

int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
int he_StartHandlungSearch(int a, int b, int c, int d, int e);
unsigned short gm_RandomMod(int n);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* ADDRESS: GOLDTL 0x0048f710 */
/* ADDRESS: GOLDDETL 0x0047e5e0 */
/* ADDRESS: GOLDDE 0x00490170 */
int ai_PlanGraveyardAction0x90(char* actor, BUILDING_RECORD* building, char* req, char* out)
{
	int w;
	int h;
	int target_entity_id;
	ENTITY_FAVOR_FILTER f;

	w = gm_RandomMod(3);
	h = gm_RandomMod(3);
	*(int*) (req + 0x10) = 1;
	*(int*) (req + 0xc) = building->entity_id.s32;
	if ((unsigned int) ((h + 2) * (w + 2)) > ((ENTITY_SLOT*) actor)->f_194.u32) {
		return 0;
	}
	if (!gm_QueryEntities(building->object_list_head.s32, 2, 0, 0x211, 6)) {
		return 0;
	}
	if (he_StartHandlungSearch(2, 0, 0x90, 3, building->entity_id.s32)) {
		return 0;
	}
	target_entity_id = -1;
	f.filterLo = 0xa07c43b4;
	f.filterHi = 1;
	if (ai_FeudTargetEntity == 0 ||
		(((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
			  ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &target_entity_id),
		 target_entity_id == -1)) {
		if (!((int (*)(char* p, int kind, ENTITY_FAVOR_FILTER f, int c, float r, int* out))
				  ai_FindEntityInFavorRange)(actor, 6, f, 0, (float) gm_RandomMod(0x20) + 19.0f, &target_entity_id)) {
			return 0;
		}
	}
	*(int*) (out + 8) = h;
	*(int*) (out + 4) = w;
	*(int*) (out + 0xc) = target_entity_id;
	return 1;
}
