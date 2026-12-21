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

/* ADDRESS: GOLDDETL 0x00476d30 */
/* ADDRESS: GOLDDE 0x004888c0 */
void ai_CancelBlockedActions(ENTITY_SLOT* workshop_entity, int action_kind)
{
	HE_ACTION_RECORD* blocked_action;
	int found;
	int plan_index;
	int entity_slot_index;

	for (blocked_action = he_StartHandlungSearch(2, 0, action_kind, 3, *(int*) (workshop_entity->home_building.p + 1));
		 blocked_action != 0;
		 blocked_action = he_fn_Handlung()) {
		found = 0;
		if (action_kind == 4) { /* NOLINT(bugprone-branch-clone): preserve the native action-kind branch order. */
			for (plan_index = 0; plan_index < ai_ProductionGoodsCount; plan_index++) {
				if (ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_ProductionGoodsPlans[plan_index].flags & 8)) {
					found = 1;
				}
			}
		}
		else if (action_kind == 8) {
			for (plan_index = 0; plan_index < ai_ProductionGoodsCount; plan_index++) {
				if (ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_ProductionGoodsPlans[plan_index].flags & 0x10)) {
					found = 1;
				}
			}
		}
		else if (action_kind == 3) {
			for (plan_index = 0; plan_index < ai_ProductionGoodsCount; plan_index++) {
				if (ai_ProductionGoodsPlans[plan_index].goods_id == blocked_action->f_ac.u16 &&
					!(ai_ProductionGoodsPlans[plan_index].flags & 8)) {
					found = 1;
				}
			}
		}
		if (found) {
			for (entity_slot_index = 0; entity_slot_index < 768; entity_slot_index++) {
				if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].entity_index) != 0xffff &&
					(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].assigned_action) ==
						((char*) blocked_action)) {
					((void (*)(char* o, int a, int id, int b)) he_AssignActionSlot)(
						workshop_entity->home_building.p,
						0,
						(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].entity_index),
						0
					);
				}
			}
		}
	}
}
