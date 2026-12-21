/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct {
	int a;
	int n;
	float f;
} stat12;
/* SIZE 0xc */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDDETL 0x004a36d0 */
/* ADDRESS: GOLDDE 0x004b5270 */
void gm_SummarizeBuildingOwnership(int kind, stat12* out)
{
	BUILDING_RECORD* e;
	int match;
	int total;
	unsigned short k;
	char t;

	match = 0;
	if (kind != 0) {
		e = gm_StartFilteredEntitySearch(1, 5, kind);
	}
	else {
		e = gm_StartFilteredEntitySearch(1, 6);
	}
	total = 0;
	while (e != 0) {
		k = e->slot_index.u16;
		if (k != 0xffff) {
			t = gm_EntityIdField[k * 0x21c - 2];
			if (t == 6 || t == 7) {
				match++;
			}
		}
		e = gm_FindNextFilteredEntity();
		total++;
	}
	out->a = match;
	out->n = total;
	if (total > 0) {
		out->f = (float) match / total;
	}
	else {
		out->f = 0;
	}
}
