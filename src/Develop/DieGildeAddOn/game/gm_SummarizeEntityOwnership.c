/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
typedef struct {
	int a;
	int n;
	float f;
} stat12;
/* SIZE 0xc */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, ...);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);

/* ADDRESS: GOLDDETL 0x004a3650 */
/* ADDRESS: GOLDDE 0x004b51f0 */
void gm_SummarizeEntityOwnership(unsigned short* key, int kind, stat12* out)
{
	BUILDING_RECORD* e;
	int match;
	int total;

	match = 0;
	if (kind != 0) {
		e = gm_StartFilteredEntitySearch(1, 5, kind);
	}
	else {
		e = gm_StartFilteredEntitySearch(1, 6);
	}
	total = 0;
	while (e != 0) {
		if (e->slot_index.u16 == *key) {
			match++;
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
