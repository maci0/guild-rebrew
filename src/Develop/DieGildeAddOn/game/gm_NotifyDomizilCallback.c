#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
typedef struct {
	int id;
	int pad4;
	int kind;
	float f;
} Rec16;
/* SIZE 0x10 */

typedef struct {
	int n;
	int pad4;
	Rec16 recs[3];
} Set;
/* SIZE 0x38 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action.h"

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int kind);

/* ADDRESS: GOLDDETL 0x004db5c0 */
/* ADDRESS: GOLDDE 0x004ed3f0 */
int gm_NotifyDomizilCallback(Set* p)
{
	int i;
	int mode;
	BUILDING_RECORD* r;
	char* e;

	for (i = 0; i < 3; i++) {
		if (p->n == i) {
			r = gm_StartFilteredEntitySearch(1, 1, p->recs[i].id);
			mode = 0;
			if (r != 0 && r->slot_index.u16 != 0xffff) {
				e = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[r->slot_index.u16]);
				if (p->recs[i].kind == 1) {
					mode = 2;
					if (!(p->recs[i].f > 25.0f)) {
						mode = 1;
					}
				}
				if ((*(char*) &((ENTITY_RECORD_VIEW*) e)->entity_type) == 6) {
					he_NotifyDomizilStatus(e, r, mode);
				}
			}
		}
	}
	return 0;
}
