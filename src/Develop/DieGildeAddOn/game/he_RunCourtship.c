#include "Develop/DieGildeAddOn/command/cm_cutscene_header.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_06.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern char gm_EntityIdField[];
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

extern char str_werbung[];

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int cm_GetCommandStatus(int);
int gm_CanCourtEntity(int, int);
int gm_CalcWerbungSteps(int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(char, char*);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void cm_SendLogAction(char*);
void cm_SendTraceEnd(char*);
void cm_BeginPacketFieldDelta(void*, int);
void cm_AppendPacketFieldDelta(int, int, int, void*);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);
void cm_RequestCopyEntityData(int, int, int, int);
void cm_RequestChangeFloat(int, int, float);
void he_FreeAction(char*);
void he_RollTripletEventScores(char*, char*, char*);
int cm_EnqueueStagedPacket(void*);
int gv_FindEntityGraveSlot(int, unsigned char**, void**);
int gm_GetEntitySlotIndex(int, void*);
int gv_SendSetGraveOwner(int*, char*, int, int);
unsigned short gm_RandomMod(int);

#define COURTSHIP_COMPLETED_STEPS_OFFSET 0xb8
#define COURTSHIP_REQUIRED_STEPS_OFFSET 0xb9

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0054ca10 */
/* ADDRESS: GOLDDETL 0x00532eb0 */
void he_RunCourtship(char* action_record)
{
	ENTITY_SLOT* courting_entity;
	ENTITY_SLOT* courtship_target;
	int eligibility_result;
	int remaining_courtship_steps;
	char msg[0x114];
	char line[0xec];
	char text[0x200];
	char buf[0x200];

	courting_entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_ac.s32);
	courtship_target = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_b0);
	if (((HE_ACTION_RECORD*) action_record)->action_state == -1 ||
		((HE_ACTION_RECORD*) action_record)->action_state == -2) {
		goto tail;
	}
	if ((action_record[0x78] & 4) != 0) {
		return;
	}
	if (courting_entity == 0 || courtship_target == 0 || courting_entity->gender.u8 == courtship_target->gender.u8) {
		goto Learly;
	}
	if (((HE_ACTION_RECORD*) action_record)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) action_record)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) action_record)->action_state) {
	case 0:
		eligibility_result =
			gm_CanCourtEntity(((HE_ACTION_RECORD*) action_record)->f_ac.s32, ((HE_ACTION_RECORD*) action_record)->f_b0);
		if (eligibility_result == -0x405) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_FormatTextBuffer(text, 0x42f6, courtship_target->entity_index.u16);
			he_PostEntityMessage(courting_entity->entity_id.s32, courting_entity->entity_id.s32, text, 1, 0x5f4, 0);
			return;
		}
		else if (eligibility_result == -0x406) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_FormatTextBuffer(text, 0x42f7, courtship_target->entity_index.u16);
			he_PostEntityMessage(courting_entity->entity_id.s32, courting_entity->entity_id.s32, text, 1, 0x5f4, 0);
			return;
		}
		if (eligibility_result == -0x400 || eligibility_result == -0x401 || eligibility_result == -0x402) {
			goto Lneg;
		}
		if (eligibility_result == -0x403) {
			ENTITY_SLOT* pa;
			ENTITY_SLOT* target_spouse;
			if (courting_entity->entity_state.u8 != 6) {
				goto Lneg;
			}
			pa = gm_LookupEntityRecordById(courtship_target->f_60);
			target_spouse = gm_LookupEntityRecordById(courtship_target->spouse_entity_id);
			if (pa != 0 && pa->health.u8 > 0 && courtship_target->entity_state.u8 != 5) {
				io_FormatTextBuffer(line, 0x1ceb, pa->entity_index.u16, courting_entity->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf2, courtship_target->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, target_spouse->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cf0, pa->entity_index.u16);
			}
			else {
				io_FormatTextBuffer(
					line,
					0x1ceb,
					courtship_target->entity_index.u16,
					courting_entity->entity_index.u16
				);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf1);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, target_spouse->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cf0, courtship_target->entity_index.u16);
			}
			goto Lpostneg;
		}
		if (eligibility_result == 0) {
			if (courting_entity->entity_state.u8 == 6) {
				ENTITY_SLOT* pa2;
				pa2 = gm_LookupEntityRecordById(courtship_target->f_60);
				if (pa2 != 0 && pa2->health.u8 > 0 && courtship_target->entity_state.u8 != 5) {
					io_FormatTextBuffer(line, 0x1ceb, pa2->entity_index.u16, courting_entity->entity_index.u16);
					io_FormatTextBuffer(line + strlen(line), 0x1cec);
					io_FormatTextBuffer(line + strlen(line), 0x1cf2, courtship_target->entity_index.u16);
					io_FormatTextBuffer(line + strlen(line), 0x1ced);
					io_FormatTextBuffer(line + strlen(line), 0x1cf0, pa2->entity_index.u16);
				}
				else {
					io_FormatTextBuffer(
						line,
						0x1ceb,
						courtship_target->entity_index.u16,
						courting_entity->entity_index.u16
					);
					io_FormatTextBuffer(line + strlen(line), 0x1cec);
					io_FormatTextBuffer(line + strlen(line), 0x1cf1);
					io_FormatTextBuffer(line + strlen(line), 0x1ced);
					io_FormatTextBuffer(line + strlen(line), 0x1cf0, courtship_target->entity_index.u16);
				}
				he_PostEntityMessage(courting_entity->entity_id.s32, courting_entity->entity_id.s32, line, 1, 0x5f4, 0);
			}
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			goto Lsend;
		}
		if (eligibility_result == 1) {
			action_record[COURTSHIP_REQUIRED_STEPS_OFFSET] = gm_CalcWerbungSteps(
				((HE_ACTION_RECORD*) action_record)->f_ac.s32,
				((HE_ACTION_RECORD*) action_record)->f_b0
			);
			action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] = action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] + 1;
		}
		if (action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] >= action_record[COURTSHIP_REQUIRED_STEPS_OFFSET]) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(1, action_record);
			return;
		}
		if (courting_entity->entity_state.u8 == 6) {
			io_FormatTextBuffer(line, 0x1cf3);
			remaining_courtship_steps = (int) action_record[COURTSHIP_REQUIRED_STEPS_OFFSET] -
										(int) action_record[COURTSHIP_COMPLETED_STEPS_OFFSET];
			io_FormatTextBuffer(
				line + strlen(line),
				0x1cf4,
				courtship_target->entity_index.u16,
				0x5d,
				remaining_courtship_steps,
				0x5d
			);
			he_PostEntityMessage(courting_entity->entity_id.s32, courting_entity->entity_id.s32, line, 0, 0x5f4, 0);
		}
		else if (courting_entity->entity_state.u8 == 5) {
			action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] =
				action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] + (char) gm_RandomMod(2) + 1;
		}
		else if (gm_RandomMod(4) == 0) {
			action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] = action_record[COURTSHIP_COMPLETED_STEPS_OFFSET] + 1;
		}
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) action_record)->f_56.u16 = 8;
		action_record[0xba] = 1;
		he_RollTripletEventScores(action_record, (unsigned char*) courting_entity, (unsigned char*) courtship_target);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
		cm_SendSetHE(0, action_record);
		return;
	case 1:
		cm_SendLogAction(str_werbung);
		cm_BeginPacketFieldDelta(courtship_target, courtship_target->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &courting_entity->entity_id.s32);
		cm_AppendPacketFieldDelta(2, 1, 0x50, ((unsigned char*) courting_entity) + 0x50);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta(courting_entity, courting_entity->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &courtship_target->entity_id.s32);
		cm_RequestChangeAttribute();
		cm_RequestChangeBits(courtship_target->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_RequestChangeBits(courting_entity->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_SendTraceEnd(str_werbung);
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(5, action_record);
		return;
	case 2:
	case 3:
		return;
	case 4:
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
		return;
	case 5:
		if (((courting_entity->spouse_entity_id == courtship_target->entity_id.s32) &
			 (courtship_target->spouse_entity_id == courting_entity->entity_id.s32)) == 0) {
			ENTITY_SLOT* pa;
			ENTITY_SLOT* target_spouse;
			ENTITY_SLOT* px;
			if (courting_entity->entity_state.u8 != 6) {
				goto Lneg;
			}
			pa = gm_LookupEntityRecordById(courtship_target->f_60);
			target_spouse = gm_LookupEntityRecordById(courtship_target->spouse_entity_id);
			if (pa != 0 && pa->health.u8 > 0 && courtship_target->entity_state.u8 != 5) {
				io_FormatTextBuffer(line, 0x1ceb, pa->entity_index.u16, courting_entity->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf2, courtship_target->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, target_spouse->entity_index.u16);
				px = pa;
			}
			else {
				io_FormatTextBuffer(
					line,
					0x1ceb,
					courtship_target->entity_index.u16,
					courting_entity->entity_index.u16
				);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf1);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, target_spouse->entity_index.u16);
				px = courtship_target;
			}
			io_FormatTextBuffer(line + strlen(line), 0x1cf0, px->entity_index.u16);
			goto Lpostneg;
		}
		{
			void* hit;
			unsigned char* rec;
			ENTITY_SLOT* pb2;
			CM_CUTSCENE_HEADER* msg_record;
			cm_RequestCopyEntityData(
				courting_entity->entity_id.s32,
				courtship_target->entity_id.s32,
				0x7f - gm_EntityRelationMatrix[courting_entity->entity_index.u16][courtship_target->entity_index.u16],
				1
			);
			cm_RequestCopyEntityData(
				courtship_target->entity_id.s32,
				courting_entity->entity_id.s32,
				0x7f - gm_EntityRelationMatrix[courtship_target->entity_index.u16][courting_entity->entity_index.u16],
				1
			);
			if (courting_entity->entity_state.u8 == 6 || courting_entity->entity_state.u8 == 5) {
				pb2 = courting_entity;
				if (courting_entity->gender.u8 != 1) {
					pb2 = courtship_target;
				}
				io_FormatTextBuffer(buf, 0x1d31, courtship_target->entity_index.u16);
				he_PostEntityMessage(courting_entity->entity_id.s32, courting_entity->entity_id.s32, buf, 0, 0x5f4, 0);
				cm_RequestChangeFloat(pb2->entity_id.s32, 0x7c, 1.1f - pb2->f_7c.f32);
			}
			if (gv_FindEntityGraveSlot((int) courtship_target, &rec, &hit) != 0) {
				int grave_slot_index = gm_GetEntitySlotIndex(*(int*) (rec + 0x65), hit);
				gv_SendSetGraveOwner(0, (char*) rec, *(int*) hit, grave_slot_index);
			}
			msg_record = (CM_CUTSCENE_HEADER*) msg;
			memset(msg_record, 0, sizeof(msg));
			((CM_CUTSCENE_PACKET_06*) msg)->f_38 = courtship_target->entity_id.s32;
			((CM_CUTSCENE_PACKET_06*) msg)->f_34 = courting_entity->entity_id.s32;
			msg_record->f_18 = gm_GameTime.a;
			msg[8] = 6;
			msg[0x26] = 0xb2;
			msg_record->f_14 = -1;
			msg[0x30] = 2;
			msg_record->f_24 = gm_GameTime.d;
			msg_record->f_c = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			msg_record->f_1c.s32 = gm_GameTime.b;
			msg_record->f_20 = gm_GameTime.c;
			gm_AddTime((pos14_7f4c00*) (msg + 0x18), 2, 0, 0);
			((CM_CUTSCENE_PACKET_06*) msg)->f_1e = 0;
			if (msg_record->f_1c.u16 > 0x16) {
				msg_record->f_18 = msg_record->f_18 + 1;
				msg_record->f_1c.u16 = 0xb;
			}
			else if (msg_record->f_1c.u16 < 7) {
				msg_record->f_1c.u16 = 0xb;
			}
			((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
			*(pos14_7f4c00*) (action_record + 0x52) = *(pos14_7f4c00*) (msg + 0x18);
			action_record[0xbb] = 1;
			cm_SendSetHE(4, action_record);
			cm_EnqueueStagedPacket(msg);
			return;
		}
	default:
		return;
	}
Learly:
	*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
	((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
	return;
tail:
	if ((action_record[0x78] & 2) != 0) {
		if (courtship_target != 0 && (courtship_target->f_1c8.s32 & 0x40000) != 0) {
			if (courting_entity != 0) {
				goto tail_locked;
			}
			cm_RequestChangeBits(courtship_target->entity_id.s32, 0x1c8, 4, 0, 0x40000);
			goto tail_done;
		}
		if (courting_entity == 0) {
			goto tail_done;
		}
	tail_locked:
		if ((courting_entity->f_1c8.s32 & 0x40000) != 0 && courtship_target == 0) {
			cm_RequestChangeBits(courting_entity->entity_id.s32, 0x1c8, 4, 0, 0x40000);
		}
	}
tail_done:
	he_FreeAction(action_record);
	return;
Lpostneg:
	he_PostEntityMessage(courting_entity->entity_id.s32, courting_entity->entity_id.s32, line, 1, 0x5f4, 0);
Lneg:
	*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
Lsend:
	gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
	((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
}
#pragma optimize("", on)
