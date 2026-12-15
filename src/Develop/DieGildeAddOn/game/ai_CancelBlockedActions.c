#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct Ent {
	unsigned short id;
	char pad2[0x17c - 2];
	char* host;
	char pad180[0x21c - 0x180];
} Ent;
/* SIZE 0x21c */

#include "Develop/DieGildeAddOn/game/production_goods.h"

/* SIZE 0x58 */

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
#include "Develop/DieGildeAddOn/game/he_action.h"

/* ADDRESS: GOLDDE 0x00476d30 */
void ai_CancelBlockedActions(ENTITY_SLOT* e, int k)
{
	HE_ACTION_RECORD* q;
	int found;
	int i;

	for (q = he_StartHandlungSearch(2, 0, k, 3, *(int*) (e->home_building.p + 1)); q != 0; q = he_fn_Handlung()) {
		found = 0;
		if (k == 4) { /* NOLINT(bugprone-branch-clone): preserve the native action-kind branch order. */
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id == q->f_ac.u16 && !(ai_ProductionGoodsPlans[i].flags & 8)) {
					found = 1;
				}
			}
		}
		else if (k == 8) {
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id == q->f_ac.u16 && !(ai_ProductionGoodsPlans[i].flags & 0x10)) {
					found = 1;
				}
			}
		}
		else if (k == 3) {
			for (i = 0; i < ai_ProductionGoodsCount; i++) {
				if (ai_ProductionGoodsPlans[i].goods_id == q->f_ac.u16 && !(ai_ProductionGoodsPlans[i].flags & 8)) {
					found = 1;
				}
			}
		}
		if (found) {
			for (i = 0; i < 768; i++) {
				if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index) != 0xffff &&
					(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].assigned_action) == ((char*) q)) {
					((void (*)(char* o, int a, int id, int b)) he_AssignActionSlot)(
						e->home_building.p,
						0,
						(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index),
						0
					);
				}
			}
		}
	}
}
