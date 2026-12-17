#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <math.h>
extern pos14_7f4c00 gm_GameTime;

int gm_RandomMod(int);
void he_FreeAction(char*);
void cm_BeginPacketFieldDelta(char*, int);
void cm_AppendPacketFieldDelta(unsigned char, unsigned char, unsigned short, char*);
void cm_RequestChangeAttribute(void);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(char, char*);

/* ADDRESS: GOLDTL 0x0055a920 */
/* ADDRESS: GOLDDETL 0x00540bd0 */
void he_RunSideChange(char* action_record)
{
	int changed_entity_count;
	int destination_side;
	double target_entity_count_value;
	int remaining_pass_count;
	int remaining_entity_count;
	int target_entity_count;
	char* candidate_entity;
	unsigned int entity_slot_index;
	int remaining_slots;

	changed_entity_count = 0;
	destination_side = 1 - ((HE_ACTION_RECORD*) action_record)->f_b4.s32;
	remaining_pass_count = ((HE_ACTION_RECORD*) action_record)->f_b0;
	remaining_entity_count = ((HE_ACTION_RECORD*) action_record)->f_ac.s32;
	if (((HE_ACTION_RECORD*) action_record)->action_state < 0 || remaining_pass_count <= 0 ||
		remaining_entity_count <= 0) {
		he_FreeAction(action_record);
		return;
	}
	if ((((HE_ACTION_RECORD*) action_record)->flags.u8 & 4) != 0) {
		return;
	}
	remaining_pass_count = ((HE_ACTION_RECORD*) action_record)->f_b0;
	remaining_entity_count = ((HE_ACTION_RECORD*) action_record)->f_ac.s32;
	target_entity_count_value = remaining_entity_count;
	if (target_entity_count_value < ceil((remaining_entity_count + remaining_pass_count))) {
		target_entity_count_value = ((HE_ACTION_RECORD*) action_record)->f_ac.s32;
	}
	else {
		target_entity_count_value =
			ceil((((HE_ACTION_RECORD*) action_record)->f_b0 + ((HE_ACTION_RECORD*) action_record)->f_ac.s32));
	}
	target_entity_count = target_entity_count_value;
	entity_slot_index = (unsigned short) gm_RandomMod(0x300);
	for (remaining_slots = 0x300; remaining_slots > 0; remaining_slots--) {
		if (changed_entity_count >= target_entity_count) {
			break;
		}
		candidate_entity = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index]);
		if (((ENTITY_SLOT*) candidate_entity)->entity_index.u16 != 0xffff &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].entity_type <= 4 &&
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entity_slot_index].side ==
				((HE_ACTION_RECORD*) action_record)->f_b4.s32) {
			cm_BeginPacketFieldDelta(candidate_entity, *&((ENTITY_RECORD_VIEW*) candidate_entity)->entity_id);
			cm_AppendPacketFieldDelta(1, 1, 0xc, (char*) &destination_side);
			cm_RequestChangeAttribute();
			changed_entity_count++;
		}
		entity_slot_index = ((entity_slot_index + 1) % 0x300);
	}
	if (changed_entity_count < target_entity_count) {
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), remaining_slots, 5, remaining_slots);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
	}
	else {
		((HE_ACTION_RECORD*) action_record)->f_b0 = ((HE_ACTION_RECORD*) action_record)->f_b0 - 1;
		((HE_ACTION_RECORD*) action_record)->f_ac.s32 =
			((HE_ACTION_RECORD*) action_record)->f_ac.s32 - target_entity_count;
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(0, action_record);
	}
}
