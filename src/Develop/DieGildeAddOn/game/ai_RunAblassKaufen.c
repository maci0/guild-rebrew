#include "Develop/DieGildeAddOn/game/client_method_registry.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/method_ids.h"
/* Command handler for the entity selection dialog: reacts to the show (0x12)
 * and hide (0x0f) command of the dialog record and drives the GUI helpers. */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"

#include <math.h>
#pragma intrinsic(log10)

extern char gm_ActiveTownIndex;
extern AM_METHOD am_Methods[];

BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
void cm_BeginPacketFieldDelta(int src, int id);
void cm_AppendPacketFieldValue(int type, int count, int id, char* data);
int cm_RequestChangeAttribute(void);
int cm_RequestTransferCurrencyNoKill(int destination_entity_id, int source_entity_id, char slot_kind, int amount);
void gs_ClearTargetStraftaten(int target, int max);
void he_NotifyAblassPurchase(int entity, char* recipient, int church, int payout, int cost);
void gm_ModifyHealth(int id, int amount);

/* ADDRESS: GOLDTL 0x0049c590 */
/* ADDRESS: GOLDDETL 0x0048afd0 */
/* ADDRESS: GOLDDE 0x0049cb60 */
int ai_RunAblassKaufen(int entityArg, char* purchaseReq, char* commandArg)
{
	BUILDING_RECORD* rec;
	int itemMatch;
	int computedAmount;
	unsigned char cmd;
	int n;

	if (*(unsigned char*) purchaseReq != 4) {
		return 0;
	}
	rec = gm_StartFilteredEntitySearch(1, 1, *(int*) (purchaseReq + 4));
	if (rec == 0) {
		return 0;
	}
	if (rec->slot_index.u16 == 0xffff) {
		return 0;
	}
	itemMatch = gm_QueryEntities(rec->object_list_head.s32, 2, 6, 0, 0xf2);
	cmd = *(unsigned char*) commandArg;
	if (cmd == 0x12) {
		n = *(int*) (purchaseReq + 0x10);
		computedAmount = ((float) n / log10(n));
		cm_BeginPacketFieldDelta(entityArg, *(int*) (entityArg + 4));
		cm_AppendPacketFieldValue(4, 1, 0x1ac, purchaseReq + 0x10);
		cm_RequestChangeAttribute();
		cm_RequestTransferCurrencyNoKill(-1, *(int*) (entityArg + 4), gm_ActiveTownIndex, *(int*) (purchaseReq + 0x10));
		cm_RequestTransferCurrencyNoKill(
			*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[rec->slot_index.u16] + 4),
			-1,
			gm_ActiveTownIndex,
			computedAmount
		);
		gs_ClearTargetStraftaten(*(int*) (entityArg + 4), *(float*) (purchaseReq + 0x14));
		he_NotifyAblassPurchase(
			entityArg,
			(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[rec->slot_index.u16],
			(int) rec,
			computedAmount,
			*(int*) (purchaseReq + 0x10)
		);
		am_Methods[am_METHOD_ABLASS_KAUFEN].saved_effects[0].value =
			am_Methods[am_METHOD_ABLASS_KAUFEN].effects[0].value * *(float*) (purchaseReq + 0x14);
		am_Methods[am_METHOD_ABLASS_KAUFEN].saved_effects[1].value =
			am_Methods[am_METHOD_ABLASS_KAUFEN].effects[1].value * *(float*) (purchaseReq + 0x14);
		am_Methods[am_METHOD_ABLASS_KAUFEN].saved_effects[2].value =
			am_Methods[am_METHOD_ABLASS_KAUFEN].effects[2].value * *(float*) (purchaseReq + 0x14);
		return 0x26;
	}
	if (cmd == 0x0f && itemMatch != 0) {
		gs_ClearTargetStraftaten(*(int*) (entityArg + 4), *(float*) (purchaseReq + 0x14));
		gm_ModifyHealth(*(int*) (entityArg + 4), -*(int*) (purchaseReq + 0x10));
		gm_ModifyHealth(*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[rec->slot_index.u16] + 4), 1);
		he_NotifyConfession((void*) entityArg, &((ENTITY_RECORD*) gm_EntitySlotTable)[rec->slot_index.u16], (int) rec);
		return 0x26;
	}
	return 0;
}
