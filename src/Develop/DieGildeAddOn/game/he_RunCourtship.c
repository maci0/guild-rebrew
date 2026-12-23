#include "Develop/DieGildeAddOn/command/cm_cutscene_header.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_06.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern pos14_7f4c00 gm_CurrentYear;
#define gm_GameTime gm_CurrentYear
#else
extern pos14_7f4c00 gm_GameTime;
#endif
extern char gm_EntityIdField[];
#include "Develop/DieGildeAddOn/game/game_matrices.h"
#include "Develop/DieGildeAddOn/game/game_player.h"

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
/* ADDRESS: GOLD 0x00544a90 */
/* ADDRESS: GOLDDE 0x00544840 */
/* ADDRESS: GOLDDETL 0x00532eb0 */
void he_RunCourtship(char* action_record)
{
	ENTITY_SLOT* werber;
	ENTITY_SLOT* zielperson;
	int eignung;
	int rest_schritte;
	char text_buf[0x200];
	char arbeits_buf[0x200];

	werber = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_ac.s32);
	zielperson = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action_record)->f_b0);
	if (((HE_ACTION_RECORD*) action_record)->action_state == -1 ||
		((HE_ACTION_RECORD*) action_record)->action_state == -2) {
		goto tail;
	}
	if ((action_record[0x78] & 4) != 0) {
		return;
	}
	if (werber == 0 || zielperson == 0 || werber->gender.u8 == zielperson->gender.u8) {
		goto Learly;
	}
	if (((HE_ACTION_RECORD*) action_record)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) action_record)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) action_record)->action_state) {
	case 0: {
		char zeile_buf[0x200];
		eignung =
			gm_CanCourtEntity(((HE_ACTION_RECORD*) action_record)->f_ac.s32, ((HE_ACTION_RECORD*) action_record)->f_b0);
		if (eignung == -0x405) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_FormatTextBuffer(text_buf, 0x42f6, zielperson->entity_index.u16);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, text_buf, 1, 0x5f4, 0);
			break;
		}
		else if (eignung == -0x406) {
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			io_FormatTextBuffer(text_buf, 0x42f7, zielperson->entity_index.u16);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, text_buf, 1, 0x5f4, 0);
			return;
		}
		if (eignung == -0x400 || eignung == -0x401 || eignung == -0x402) {
			goto Lneg;
		}
		if (eignung == -0x403) {
			ENTITY_SLOT* eltern_a;
			ENTITY_SLOT* ziel_ehepartner;
			if (werber->entity_state.u8 != 6) {
				goto Lneg;
			}
			eltern_a = gm_LookupEntityRecordById(zielperson->f_60);
			ziel_ehepartner = gm_LookupEntityRecordById(zielperson->spouse_entity_id);
			if (eltern_a != 0 && eltern_a->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, eltern_a->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a->entity_index.u16);
			}
			else {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf1);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
			}
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
			goto Lneg;
		}
		if (eignung == 0) {
			if (werber->entity_state.u8 == 6) {
				ENTITY_SLOT* eltern_a2;
				eltern_a2 = gm_LookupEntityRecordById(zielperson->f_60);
				if (eltern_a2 != 0 && eltern_a2->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
					io_FormatTextBuffer(zeile_buf, 0x1ceb, eltern_a2->entity_index.u16, werber->entity_index.u16);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cec);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1ced);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a2->entity_index.u16);
				}
				else {
					io_FormatTextBuffer(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cec);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf1);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1ced);
					io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
				}
				he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
			}
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
			goto Lsend;
		}
		if (eignung == 1) {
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
		if (werber->entity_state.u8 == 6) {
			io_FormatTextBuffer(zeile_buf, 0x1cf3);
			rest_schritte = (int) action_record[COURTSHIP_REQUIRED_STEPS_OFFSET] -
							(int) action_record[COURTSHIP_COMPLETED_STEPS_OFFSET];
			io_FormatTextBuffer(
				zeile_buf + strlen(zeile_buf),
				0x1cf4,
				zielperson->entity_index.u16,
				0x5d,
				rest_schritte,
				0x5d
			);
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 0, 0x5f4, 0);
		}
		else if (werber->entity_state.u8 == 5) {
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
		he_RollTripletEventScores(action_record, (unsigned char*) werber, (unsigned char*) zielperson);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
		cm_SendSetHE(0, action_record);
		return;
	}
	case 1:
		cm_SendLogAction("werbung");
		cm_BeginPacketFieldDelta(zielperson, zielperson->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &werber->entity_id.s32);
		cm_AppendPacketFieldDelta(2, 1, 0x50, ((unsigned char*) werber) + 0x50);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta(werber, werber->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, &zielperson->entity_id.s32);
		cm_RequestChangeAttribute();
		cm_RequestChangeBits(zielperson->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_RequestChangeBits(werber->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_SendTraceEnd("werbung");
		*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(5, action_record);
		return;
	case 5:
		if (((werber->spouse_entity_id == zielperson->entity_id.s32) &
			 (zielperson->spouse_entity_id == werber->entity_id.s32) & 1) == 0) {
			char zeile_buf[0x200];
			ENTITY_SLOT* eltern_a;
			ENTITY_SLOT* ziel_ehepartner;
			if (werber->entity_state.u8 != 6) {
				goto Lneg;
			}
			eltern_a = gm_LookupEntityRecordById(zielperson->f_60);
			ziel_ehepartner = gm_LookupEntityRecordById(zielperson->spouse_entity_id);
			if (eltern_a != 0 && eltern_a->health.u8 > 0 && zielperson->entity_state.u8 != 5) {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, eltern_a->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf2, zielperson->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, eltern_a->entity_index.u16);
			}
			else {
				io_FormatTextBuffer(zeile_buf, 0x1ceb, zielperson->entity_index.u16, werber->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cee);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf1, zielperson->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cef, ziel_ehepartner->entity_index.u16);
				io_FormatTextBuffer(zeile_buf + strlen(zeile_buf), 0x1cf0, zielperson->entity_index.u16);
			}
			he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, zeile_buf, 1, 0x5f4, 0);
		Lneg:
			*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
		Lsend:
			gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
			break;
		}
		{
			char nachricht[0x114];
			void* treffer;
			unsigned char* rec;
			ENTITY_SLOT* eltern_b2;
			CM_CUTSCENE_HEADER* msg_record;
			cm_RequestCopyEntityData(
				werber->entity_id.s32,
				zielperson->entity_id.s32,
				0x7f - gm_EntityRelationMatrix[werber->entity_index.u16][zielperson->entity_index.u16],
				1
			);
			cm_RequestCopyEntityData(
				zielperson->entity_id.s32,
				werber->entity_id.s32,
				0x7f - gm_EntityRelationMatrix[zielperson->entity_index.u16][werber->entity_index.u16],
				1
			);
			if (werber->entity_state.u8 == 6 || werber->entity_state.u8 == 5) {
				eltern_b2 = werber;
				if (werber->gender.u8 != 1) {
					eltern_b2 = zielperson;
				}
				io_FormatTextBuffer(arbeits_buf, 0x1d31, zielperson->entity_index.u16);
				he_PostEntityMessage(werber->entity_id.s32, werber->entity_id.s32, arbeits_buf, 0, 0x5f4, 0);
				cm_RequestChangeFloat(eltern_b2->entity_id.s32, 0x7c, 1.1f - eltern_b2->f_7c.f32);
			}
			if (gv_FindEntityGraveSlot((int) zielperson, &rec, &treffer) != 0) {
				int grab_slot = gm_GetEntitySlotIndex(*(int*) (rec + 0x65), treffer);
				gv_SendSetGraveOwner(0, (char*) rec, *(int*) treffer, grab_slot);
			}
			msg_record = (CM_CUTSCENE_HEADER*) nachricht;
			{
				int n;
				char* dst;
				n = (int) (sizeof(nachricht));
				dst = (char*) msg_record;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) dst;
					int fill_len_ = (int) n;

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
				 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
				 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
				 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov ebx, n           ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			((CM_CUTSCENE_PACKET_06*) nachricht)->f_34 = werber->entity_id.s32;
			((CM_CUTSCENE_PACKET_06*) nachricht)->f_38 = zielperson->entity_id.s32;
			nachricht[8] = 6;
			nachricht[0x26] = 0xb2;
			msg_record->f_14 = -1;
			nachricht[0x30] = 2;
			msg_record->f_c = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			*(pos14_7f4c00*) (nachricht + 0x18) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (nachricht + 0x18), 2, 0, 0);
			((CM_CUTSCENE_PACKET_06*) nachricht)->f_1e = 0;
			if (msg_record->f_1c.u16 > 0x16) {
				msg_record->f_18 = msg_record->f_18 + 1;
				msg_record->f_1c.u16 = 0xb;
			}
			else if (msg_record->f_1c.u16 < 7) {
				msg_record->f_1c.u16 = 0xb;
			}
			action_record[0xbb] = 1;
			*(pos14_7f4c00*) (action_record + 0x52) = *(pos14_7f4c00*) (nachricht + 0x18);
			((HE_ACTION_RECORD*) action_record)->pending_command_id = -1;
			cm_SendSetHE(4, action_record);
			cm_EnqueueStagedPacket(nachricht);
			return;
		}
	case 4:
		gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
		break;
	}
	return;
Learly:
	*(pos14_7f4c00*) (action_record + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (action_record + 0x52), 0, 2, 0);
	((HE_ACTION_RECORD*) action_record)->pending_command_id = cm_SendSetHE(-1, action_record);
	return;
tail:
	if ((action_record[0x78] & 2) != 0) {
		if (zielperson != 0 && (zielperson->f_1c8.s32 & 0x40000) != 0) {
			if (werber != 0) {
				goto tail_locked;
			}
			cm_RequestChangeBits(zielperson->entity_id.s32, 0x1c8, 4, 0, 0x40000);
			goto tail_done;
		}
		if (werber == 0) {
			goto tail_done;
		}
	tail_locked:
		if ((werber->f_1c8.s32 & 0x40000) != 0 && zielperson == 0) {
			cm_RequestChangeBits(werber->entity_id.s32, 0x1c8, 4, 0, 0x40000);
		}
	}
tail_done:
	he_FreeAction(action_record);
}
#pragma optimize("", on)
