#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern unsigned char g_85a0a2[];
extern char gm_SlotTableKindView[];
#ifdef REBREW_GOLD
extern unsigned char gm_PlayerCount;
#endif
#include "Develop/client_types.h"

#include <string.h>

extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern int gm_CalcPersonWealth(int);
extern unsigned short* gm_StartFilteredEntitySearch(int, ...);
extern unsigned short* gm_QueryEntities(int, int, ...);
extern void cm_RequestChangeBits(int, int, int, int, int);
extern void io_FormatTextBuffer(char*, char*, ...);
extern void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
extern void cm_BeginPacketFieldDelta(char*, int);
extern void cm_AppendPacketFieldDelta(unsigned char, unsigned char, short, void*);
extern void cm_RequestChangeAttribute(void);
extern void cm_SendCopyEntityData(void*);
extern unsigned short gm_RandomMod(int);
extern void gm_AddTime(void*, int, int, int);
extern char s_6903e8[];

#pragma optimize("y", off)

/* Erhoeht den Diebstahls-Zaehler eines Objekts und schickt je nach
 * Objektart ein Aendern-Paket 0x69 oder die Quickjump-Meldung. */
/* ADDRESS: GOLDTL 0x004f6d60 */
/* ADDRESS: GOLDDETL 0x004e2b40 */
/* ADDRESS: GOLDDE 0x004f4970 */
void gm_AdvanceTitle(unsigned int entityIndex)
{
	char text[0x200];
	char msg[0xf8];
	ENTITY_SLOT* slot;
	char* other;
	BUILDING_RECORD* found;
	OBJECT_INSTANCE* alloc;
	int count;
	int v;
	int limit;

	slot = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[entityIndex & 0xffff];
	if (slot->entity_index.u16 == 0xffff) {
		return;
	}
	if (slot->entity_state.u8 >= 0xa) {
		return;
	}
	if (slot->health.c == 0) {
		return;
	}
	if (slot->entity_state.u8 == 0) {
		return;
	}
	v = gm_CalcPersonWealth(entityIndex);
	count = slot->is_active.u8;
	limit = count + 1;
	if (limit > 0xa) {
		limit = 0xa;
	}
	if (v > *(int*) ((char*) &gm_TitleWealthThresholds + limit * 4) && count == 1) {
		found = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 5, 0xf);
		if (found == 0) {
			return;
		}
		alloc = (OBJECT_INSTANCE*) gm_QueryEntities(found->object_list_head.u32, 2, 6, 0, 0x110);
		if (alloc == 0) {
			return;
		}
		cm_RequestChangeBits(slot->entity_id.s32, 0x1c8, 4, 0x4000, 0);
		if (slot->entity_state.c == 6 || slot->entity_state.c == 7) {
			io_FormatTextBuffer(text, (char*) 0x161d, slot->entity_index.u16);
			he_MessageBoxQuickjump(
				slot->entity_id.s32,
				-1,
				text,
				0,
				0x5fd,
				found->entity_id.s32,
				alloc->entity_id.s32,
				0,
				s_6903e8
			);
		}
		return;
	}
	if (v > *(int*) ((char*) &gm_TitleWealthThresholds + limit * 4) && count < 9) {
		*((unsigned char*) &entityIndex + 3) = count + 1;
		if (slot->entity_state.c != 6 && slot->entity_state.c != 7) {
			cm_BeginPacketFieldDelta((char*) slot, slot->entity_id.s32);
			cm_AppendPacketFieldDelta(1, 1, 0xd, ((unsigned char*) &entityIndex + 3));
			cm_RequestChangeAttribute();
		}
		else {
			{
				char* fill_dst;
				int fill_count;
				fill_dst = msg;
				fill_count = 0xf8;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fill_dst);
					int fill_len_ = (int) (fill_count);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
                mov edi, fill_dst      ; edi = destination
                mov ebx, fill_count    ; ebx = byte count
                xor eax, eax           ; fill value 0
                lea ecx, [edi+edi*2]   ; ecx = 3 * destination
                and ecx, 3             ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx           ; bytes left after the head
                jle short L_fill_tail0 ; too short for the aligned path: do it all bytewise
                rep stosb              ; fill one byte at a time
                mov ecx, ebx           ; ecx = bytes after the head
                and ebx, 3             ; ebx = tail bytes
                shr ecx, 2             ; ecx = whole dwords
                rep stosd              ; fill four bytes at a time
            L_fill_tail0:
                add ecx, ebx           ; ecx = remaining bytes
                rep stosb              ; fill one byte at a time
				}
				/* clang-format on */
#endif
			}
			((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x69;
			((HE_MESSAGE_HEADER*) msg)->f_8.s32 = slot->entity_id.s32;
			((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
			((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
			((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTime.d;
			((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
			((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 9;
			((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 7;
			*(int*) (msg + 0x2e) = 0;
			msg[0x58] = *((unsigned char*) &entityIndex + 3);
			*(int*) (msg + 0x5c) = slot->entity_id.s32;
			cm_SendCopyEntityData(msg);
		}
		if (slot->entity_state.c != 5 && slot->entity_state.c != 6 && slot->entity_state.c != 7) {
			return;
		}
		other = (char*) &gm_SlotTableKindView;
		v = 0;
		do {
			if (v >= gm_PlayerCount) {
				return;
			}
			if ((*other == 6 || *other == 7) && other - 2 != ((char*) slot)) {
				{
					char* fill_dst;
					int fill_count;
					fill_dst = msg;
					fill_count = 0xf8;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (fill_dst);
						int fill_len_ = (int) (fill_count);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
                mov edi, fill_dst      ; edi = destination
                mov ebx, fill_count    ; ebx = byte count
                xor eax, eax           ; fill value 0
                lea ecx, [edi+edi*2]   ; ecx = 3 * destination
                and ecx, 3             ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx           ; bytes left after the head
                jle short L_fill_tail1 ; too short for the aligned path: do it all bytewise
                rep stosb              ; fill one byte at a time
                mov ecx, ebx           ; ecx = bytes after the head
                and ebx, 3             ; ebx = tail bytes
                shr ecx, 2             ; ecx = whole dwords
                rep stosd              ; fill four bytes at a time
            L_fill_tail1:
                add ecx, ebx           ; ecx = remaining bytes
                rep stosb              ; fill one byte at a time
					}
					/* clang-format on */
#endif
				}
				((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (other + 2);
				((HE_MESSAGE_HEADER*) msg)->game_time = gm_GameTime.a;
				((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = gm_GameTime.b;
				((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTime.c;
				((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x69;
				((HE_MESSAGE_HEADER*) msg)->f_c.s32 = -1;
				((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 9;
				((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTime.d;
				((HE_MESSAGE_HEADER*) msg)->game_time_hour.s16 = 7;
				*(int*) (msg + 0x2e) = 0;
				if (slot->entity_state.c == 5) {
					gm_AddTime(msg + 0x28, gm_RandomMod(4), gm_RandomMod(8) * 7, 0);
				}
				msg[0x58] = *((unsigned char*) &entityIndex + 3);
				*(int*) (msg + 0x5c) = slot->entity_id.s32;
				cm_SendCopyEntityData(msg);
				v++;
			}
			other += sizeof(ENTITY_RECORD);
		} while ((int) other < (int) &g_85a0a2);
	}
}

#pragma optimize("", on)
