#include "Develop/DieGildeAddOn/command/cm_cutscene_header.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_06.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_CurrentYear;
#define gm_GameTime (gm_CurrentYear)
extern char gm_EntityIdField[];
extern char gm_EntityRelationMatrix[0x300][0x300];
extern unsigned short gm_LocalPlayerSlot;
#define flt_1_1 1.1f
#define str_werbung "werbung"

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int cm_GetCommandStatus(int);
int gm_CanCourtEntity(int, int);
int gm_ComputeWerbungSteps(int, int);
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
int cm_SendAllocCutscene(void*);
int gv_FindGraveyardWorkerSlot(int, unsigned char**, void**);
int gv_GetEntryIndexByKind(int, void*);
int gv_SendSetGraveOwner(int*, char*, int, int);
unsigned short gm_RandomMod(int);

extern pos14_7f4c00 gm_CurrentYear;
/* ADDRESS: GOLD 0x00544a90 */
/* ADDRESS: GOLDDE 0x00544840 */
void he_StepCourtshipAction(char* e)
{
	char* e_local = e;
	char* fill_dst;
	int fill_len;
	ENTITY_SLOT* a;
	ENTITY_SLOT* b;
	ENTITY_SLOT* pa;
	ENTITY_SLOT* pb;
	unsigned char* rec;
	void* hit;
	int v;
	char msg[0x114];
	CM_CUTSCENE_HEADER* msg_record = (CM_CUTSCENE_HEADER*) msg;
	char line[0xec];
	char text[0x200];
	char buf[0x200];

	a = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e_local)->f_ac.s32);
	b = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e_local)->f_b0);
	if (((HE_ACTION_RECORD*) e_local)->action_state == -1 || ((HE_ACTION_RECORD*) e_local)->action_state == -2) {
		goto tail;
	}
	if ((e_local[0x78] & 4) != 0) {
		return;
	}
	if (a == 0 || b == 0 || a->gender.u8 == b->gender.u8) {
		*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
		gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) e_local)->pending_command_id = cm_SendSetHE(-1, e_local);
		return;
	}
	if (((HE_ACTION_RECORD*) e_local)->pending_command_id != -1 &&
		cm_GetCommandStatus(((HE_ACTION_RECORD*) e_local)->pending_command_id) == 0) {
		return;
	}
	((HE_ACTION_RECORD*) e_local)->pending_command_id = -1;
	switch (((HE_ACTION_RECORD*) e_local)->action_state) {
	case 0:
		v = gm_CanCourtEntity(((HE_ACTION_RECORD*) e_local)->f_ac.s32, ((HE_ACTION_RECORD*) e_local)->f_b0);
		if (v == -0x405) {
			*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
			gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e_local)->pending_command_id = cm_SendSetHE(-1, e_local);
			io_FormatTextBuffer(text, 0x42f6, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 1, 0x5f4, 0);
			return;
		}
		if (v == -0x406) {
			*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
			gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) e_local)->pending_command_id = cm_SendSetHE(-1, e_local);
			io_FormatTextBuffer(text, 0x42f7, b->entity_index.u16);
			he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, text, 1, 0x5f4, 0);
			return;
		}
		if (v == -0x400 || v == -0x401 || v == -0x402) {
			goto Lneg;
		}
		if (v != -0x403) {
			if (v == 0) {
				if (a->entity_state.u8 == 6) {
					pa = gm_LookupEntityRecordById(b->f_60);
					if (pa != 0 && pa->health.u8 > 0 && b->entity_state.u8 != 5) {
						io_FormatTextBuffer(line, 0x1ceb, pa->entity_index.u16, a->entity_index.u16);
						io_FormatTextBuffer(line + strlen(line), 0x1cec);
						io_FormatTextBuffer(line + strlen(line), 0x1cf2, b->entity_index.u16);
						io_FormatTextBuffer(line + strlen(line), 0x1ced);
						io_FormatTextBuffer(line + strlen(line), 0x1cf0, pa->entity_index.u16);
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
				*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
				goto Lsend;
			}
			if (v == 1) {
				e_local[0xb9] = gm_ComputeWerbungSteps(
					((HE_ACTION_RECORD*) e_local)->f_ac.s32,
					((HE_ACTION_RECORD*) e_local)->f_b0
				);
				e_local[0xb8] = e_local[0xb8] + 1;
			}
			if (e_local[0xb8] >= e_local[0xb9]) {
				*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
				gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0, 2, 0);
				((HE_ACTION_RECORD*) e_local)->pending_command_id = cm_SendSetHE(1, e_local);
				return;
			}
			if (a->entity_state.u8 == 6) {
				io_FormatTextBuffer(line, 0x1cf3);
				io_FormatTextBuffer(
					line + strlen(line),
					0x1cf4,
					b->entity_index.u16,
					0x5d,
					(int) e_local[0xb9] - (int) e_local[0xb8],
					0x5d
				);
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, line, 0, 0x5f4, 0);
			}
			else if (a->entity_state.u8 == 5) {
				e_local[0xb8] = e_local[0xb8] + (char) gm_RandomMod(2) + 1;
			}
			else if (gm_RandomMod(4) == 0) {
				e_local[0xb8] = e_local[0xb8] + 1;
			}
			*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
			gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0x18, 0, 0);
			((HE_ACTION_RECORD*) e_local)->f_56.u16 = 8;
			e_local[0xba] = 1;
			he_RollTripletEventScores(e_local, (unsigned char*) a, (unsigned char*) b);
			((HE_ACTION_RECORD*) e_local)->pending_command_id = -1;
			cm_SendSetHE(0, e_local);
			return;
		}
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
		he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, line, 1, 0x5f4, 0);
		goto Lneg;
	case 1:
		cm_SendLogAction(str_werbung);
		cm_BeginPacketFieldDelta(b, b->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, ((unsigned char*) a) + 4);
		cm_AppendPacketFieldDelta(2, 1, 0x50, ((unsigned char*) a) + 0x50);
		cm_RequestChangeAttribute();
		cm_BeginPacketFieldDelta(a, a->entity_id.s32);
		cm_AppendPacketFieldDelta(4, 1, 0x5c, ((unsigned char*) b) + 4);
		cm_RequestChangeAttribute();
		cm_RequestChangeBits(b->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0x40000, 0);
		cm_SendTraceEnd(str_werbung);
		*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
		gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) e_local)->pending_command_id = cm_SendSetHE(5, e_local);
		return;
	case 2:
	case 3:
		return;
	case 4:
		gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) e_local)->pending_command_id = cm_SendSetHE(-1, e_local);
		return;
	case 5:
		if ((a->spouse_entity_id == b->entity_id.s32) & (b->spouse_entity_id == a->entity_id.s32)) {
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
				pb = a;
				if (a->gender.u8 != 1) {
					pb = b;
				}
				io_FormatTextBuffer(buf, 0x1d31, b->entity_index.u16);
				he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5f4, 0);
				cm_RequestChangeFloat(pb->entity_id.s32, 0x7c, flt_1_1 - pb->f_7c.f32);
			}
			if (gv_FindGraveyardWorkerSlot((int) b, &rec, &hit) != 0) {
				v = gv_GetEntryIndexByKind(*(int*) (rec + 0x65), hit);
				gv_SendSetGraveOwner(0, (char*) rec, *(int*) hit, v);
			}
			fill_dst = msg;
			fill_len = sizeof(msg);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (fill_dst);
				int fill_len_ = (int) (fill_len);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
			mov edi, fill_dst    ; edi = destination
			mov ebx, fill_len    ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short fill_done  ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		fill_done:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
			((CM_CUTSCENE_PACKET_06*) msg)->f_34 = a->entity_id.s32;
			((CM_CUTSCENE_PACKET_06*) msg)->f_38 = b->entity_id.s32;
			msg_record->f_18 = gm_CurrentYear.a;
			msg[8] = 6;
			msg[0x26] = 0xb2;
			msg_record->f_14 = -1;
			msg[0x30] = 2;
			msg_record->f_24 = gm_CurrentYear.d;
			msg_record->f_1c.s32 = gm_CurrentYear.b;
			msg_record->f_c = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
			msg_record->f_20 = gm_CurrentYear.c;
			gm_AddTime((pos14_7f4c00*) (msg + 0x18), 2, 0, 0);
			((CM_CUTSCENE_PACKET_06*) msg)->f_1e = 0;
			if (msg_record->f_1c.u16 > 0x16) {
				msg_record->f_18 = msg_record->f_18 + 1;
				msg_record->f_1c.u16 = 0xb;
			}
			else if (msg_record->f_1c.u16 < 7) {
				msg_record->f_1c.u16 = 0xb;
			}
			e_local[0xbb] = 1;
			*(pos14_7f4c00*) (e_local + 0x52) = *(pos14_7f4c00*) (msg + 0x18);
			((HE_ACTION_RECORD*) e_local)->pending_command_id = -1;
			cm_SendSetHE(4, e_local);
			cm_SendAllocCutscene(msg);
			return;
		}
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
		he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, line, 1, 0x5f4, 0);
		goto Lneg;
	default:
		return;
	}
tail:
	if ((e_local[0x78] & 2) != 0) {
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
	he_FreeAction(e_local);
	return;
Lneg:
	*(pos14_7f4c00*) (e_local + 0x52) = gm_CurrentYear;
Lsend:
	gm_AddTime((pos14_7f4c00*) (e_local + 0x52), 0, 2, 0);
	((HE_ACTION_RECORD*) e_local)->pending_command_id = cm_SendSetHE(-1, e_local);
}
