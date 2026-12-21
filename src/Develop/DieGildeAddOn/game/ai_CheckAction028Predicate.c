#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char* ai_FeudTargetEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"

unsigned short gm_RandomMod(int n);
typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
char* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int id);

/* ADDRESS: GOLDTL 0x004a8ed0 */
/* ADDRESS: GOLDDETL 0x00497210 */
/* ADDRESS: GOLDDE 0x004a8db0 */
int ai_CheckAction028Predicate(char* unused1, char* actor, char* unused3, char* unused4, char* out)
{
	int found;
	char* q;
	ENTITY_RECORD* t;
	int i;
	int n;
	F8 f;

	f.mask = 0x807d4190;
	f.b = 1;
	if (ai_FeudTargetEntity != 0) {
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)(ai_FeudTargetEntity, 4, f, 0, 100.0f, &found);
	}
	if (found == -1 && ((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
							ai_FindEntityInFavorRange)(actor, 6, f, 0, gm_RandomMod(0x20) + 32.0f, &found) == 0) {
		return 0;
	}
	q = gm_StartFilteredEntitySearch(1, 1, found);
	if (q == 0) {
		return 0;
	}
	t = 0;
	i = gm_RandomMod(0x300);
	for (n = 0x300; n != 0;) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].home_building_ptr == q &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_state == 0) {
			t = &((ENTITY_RECORD*) gm_EntitySlotTable)[i];
			break;
		}
		n--;
		i = (i + 1) % 0x300;
	}
	if (t == 0) {
		return 0;
	}
	out[0] = 7;
	*(int*) (out + 4) = t->entity_id;
	*(int*) (out + 8) = ((BUILDING_RECORD*) q)->entity_id.s32;
	return 1;
}
