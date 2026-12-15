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

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x0054ca10 */
/* ADDRESS: GOLDDE 0x00532eb0 */
void he_RunCourtship(char* e)
{
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	int v;
	char msg[0x114];
	char line[0xec];
	char text[0x200];
	char buf[0x200];

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_b0);
	if (((HE_ACTION_RECORD*) e)->action_state == -1 || ((HE_ACTION_RECORD*) e)->action_state == -2) {
		goto tail;
	}
	if ((e[0x78] & 4) != 0) {
		return;
	}
	if (a == 0 || b == 0 || a->gender.u8 == b->gender.u8) {
		goto Learly;
	}
	if (((HE_ACTION_RECORD*) e)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) e)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) e)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		v = gm_CanCourtEntity(((HE_ACTION_RECORD*) e)->f_ac.s32, ((HE_ACTION_RECORD*) e)->f_b0);
		if (v == -0x405) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			io_FormatTextBuffer(text, 0x42f6, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 1, 0x5f4, 0);
			return;
		}
		else if (v == -0x406) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
			io_FormatTextBuffer(text, 0x42f7, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 1, 0x5f4, 0);
			return;
		}
		if (v == -0x400 || v == -0x401 || v == -0x402) {
			goto Lneg;
		}
		if (v == -0x403) {
			ENTITY_SLOT* pa;
			ENTITY_SLOT* pb;
			if (a->entity_state.u8 != 6) {
				goto Lneg;
			}
			pa = gm_LookupEntityRecordById(b->f_60);
			pb = gm_LookupEntityRecordById(b->spouse_entity_id);
			if (pa != 0 && pa->health.u8 > 0 && b->entity_state.u8 != 5) {
				io_FormatTextBuffer(line, 0x1ceb, pa->entity_index.u16, a->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf2, b->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, pb->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cf0, pa->entity_index.u16);
			}
			else {
				io_FormatTextBuffer(line, 0x1ceb, b->entity_index.u16, a->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf1);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, pb->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cf0, b->entity_index.u16);
			}
			goto Lpostneg;
		}
		if (v == 0) {
			if (a->entity_state.u8 == 6) {
				ENTITY_SLOT* pa2;
				pa2 = gm_LookupEntityRecordById(b->f_60);
				if (pa2 != 0 && pa2->health.u8 > 0 && b->entity_state.u8 != 5) {
					io_FormatTextBuffer(line, 0x1ceb, pa2->entity_index.u16, a->entity_index.u16);
					io_FormatTextBuffer(line + strlen(line), 0x1cec);
					io_FormatTextBuffer(line + strlen(line), 0x1cf2, b->entity_index.u16);
					io_FormatTextBuffer(line + strlen(line), 0x1ced);
					io_FormatTextBuffer(line + strlen(line), 0x1cf0, pa2->entity_index.u16);
				}
				else {
					io_FormatTextBuffer(line, 0x1ceb, b->entity_index.u16, a->entity_index.u16);
					io_FormatTextBuffer(line + strlen(line), 0x1cec);
					io_FormatTextBuffer(line + strlen(line), 0x1cf1);
					io_FormatTextBuffer(line + strlen(line), 0x1ced);
					io_FormatTextBuffer(line + strlen(line), 0x1cf0, b->entity_index.u16);
				}
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, line, 1, 0x5f4, 0);
			}
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			goto Lsend;
		}
		if (v == 1) {
			e[0xb9] = gm_CalcWerbungSteps(((HE_ACTION_RECORD*) e)->f_ac.s32, ((HE_ACTION_RECORD*) e)->f_b0);
			e[0xb8] = e[0xb8] + 1;
		}
		if (e[0xb8] >= e[0xb9]) {
			*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(1, e);
			return;
		}
		if (a->entity_state.u8 == 6) {
			io_FormatTextBuffer(line, 0x1cf3);
			v = (int) e[0xb9] - (int) e[0xb8];
			io_FormatTextBuffer(line + strlen(line), 0x1cf4, b->entity_index.u16, 0x5d, v, 0x5d);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, line, 0, 0x5f4, 0);
		}
		else if (a->entity_state.u8 == 5) {
			e[0xb8] = e[0xb8] + (char) gm_RandomMod(2) + 1;
		}
		else if (gm_RandomMod(4) == 0) {
			e[0xb8] = e[0xb8] + 1;
		}
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) e)->f_56.u16 = 8;
		e[0xba] = 1;
		he_RollTripletEventScores(e, (unsigned char*) a, (unsigned char*) b);
		((HE_ACTION_RECORD*) e)->pending_command_id = -1;
		cm_SendSetHE(0, e);
		return;
	case 1:
		cm_SendLogAction(str_werbung);
		cm_BeginPacketFieldDelta(b, b->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &a->entity_id.s32);
		cm_AppendPacketFieldDelta(2, 1, 0x50, ((unsigned char*) a) + 0x50);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta(a, a->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &b->entity_id.s32);
		cm_RequestChangeAttribute();
		cm_RequestChangeBits(b->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_SendTraceEnd(str_werbung);
		*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(5, e);
		return;
	case 2:
	case 3:
		return;
	case 4:
		gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
		return;
	case 5:
		if (((a->spouse_entity_id == b->entity_id.s32) & (b->spouse_entity_id == a->entity_id.s32)) == 0) {
			ENTITY_SLOT* pa;
			ENTITY_SLOT* pb;
			ENTITY_SLOT* px;
			if (a->entity_state.u8 != 6) {
				goto Lneg;
			}
			pa = gm_LookupEntityRecordById(b->f_60);
			pb = gm_LookupEntityRecordById(b->spouse_entity_id);
			if (pa != 0 && pa->health.u8 > 0 && b->entity_state.u8 != 5) {
				io_FormatTextBuffer(line, 0x1ceb, pa->entity_index.u16, a->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf2, b->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, pb->entity_index.u16);
				px = pa;
			}
			else {
				io_FormatTextBuffer(line, 0x1ceb, b->entity_index.u16, a->entity_index.u16);
				io_FormatTextBuffer(line + strlen(line), 0x1cee);
				io_FormatTextBuffer(line + strlen(line), 0x1cf1);
				io_FormatTextBuffer(line + strlen(line), 0x1cef, pb->entity_index.u16);
				px = b;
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
				a->entity_id.s32,
				b->entity_id.s32,
				0x7f - gm_EntityRelationMatrix[a->entity_index.u16][b->entity_index.u16],
				1
			);
			cm_RequestCopyEntityData(
				b->entity_id.s32,
				a->entity_id.s32,
				0x7f - gm_EntityRelationMatrix[b->entity_index.u16][a->entity_index.u16],
				1
			);
			if (a->entity_state.u8 == 6 || a->entity_state.u8 == 5) {
				pb2 = a;
				if (a->gender.u8 != 1) {
					pb2 = b;
				}
				io_FormatTextBuffer(buf, 0x1d31, b->entity_index.u16);
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5f4, 0);
				cm_RequestChangeFloat(pb2->entity_id.s32, 0x7c, 1.1f - pb2->f_7c.f32);
			}
			if (gv_FindEntityGraveSlot((int) b, &rec, &hit) != 0) {
				v = gm_GetEntitySlotIndex(*(int*) (rec + 0x65), hit);
				gv_SendSetGraveOwner(0, (char*) rec, *(int*) hit, v);
			}
			msg_record = (CM_CUTSCENE_HEADER*) msg;
			v = sizeof(msg);
			memset(msg_record, 0, v);
			((CM_CUTSCENE_PACKET_06*) msg)->f_38 = b->entity_id.s32;
			((CM_CUTSCENE_PACKET_06*) msg)->f_34 = a->entity_id.s32;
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
			((HE_ACTION_RECORD*) e)->pending_command_id = -1;
			*(pos14_7f4c00*) (e + 0x52) = *(pos14_7f4c00*) (msg + 0x18);
			e[0xbb] = 1;
			cm_SendSetHE(4, e);
			cm_EnqueueStagedPacket(msg);
			return;
		}
	default:
		return;
	}
Learly:
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
	return;
tail:
	if ((e[0x78] & 2) != 0) {
		if (b != 0 && (b->f_1c8.s32 & 0x40000) != 0) {
			if (a != 0) {
				goto tail_locked;
			}
			cm_RequestChangeBits(b->entity_id.s32, 0x1c8, 4, 0, 0x40000);
			goto tail_done;
		}
		if (a == 0) {
			goto tail_done;
		}
	tail_locked:
		if ((a->f_1c8.s32 & 0x40000) != 0 && b == 0) {
			cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0, 0x40000);
		}
	}
tail_done:
	he_FreeAction(e);
	return;
Lpostneg:
	he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, line, 1, 0x5f4, 0);
Lneg:
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
Lsend:
	gm_AddTime((pos14_7f4c00*) (e + 0x52), 0, 2, 0);
	((HE_ACTION_RECORD*) e)->pending_command_id = cm_SendSetHE(-1, e);
}
#pragma optimize("", on)
