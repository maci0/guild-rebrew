#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <float.h>
#include <string.h>
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char s_6a5b74[];
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char str_s_s_2[5];

int gm_RandomMod(unsigned short n);
void he_FreeAction(void* u);
void io_FormatTextBuffer(char* out, int a2, int a3, int a4);
void he_PostEntityMessage(int id, int arg, char* text1, unsigned char flags, int value, char* text2);
void cm_SendCopyEntityData(void* packet);
int sprintf(char*, const char*, ...);

#pragma optimize("y", off)

/* Sends one behaviour event to the server when its delay has elapsed. */
/* ADDRESS: GOLDTL 0x00551d50 */
/* ADDRESS: GOLDDETL 0x00538100 */
/* ADDRESS: GOLDDE 0x00549aa0 */
void he_RunTalentBoost(char* actionRecord)
{
	char buf[0x800];
	char packet[0xf8];
	char msg[0x20];
	ENTITY_SLOT* row;
	int index;
	int delay;
	int byte;
	int id;
	int value;
	int fn;
	char* fp;

	row = 0;
	if (((HE_ACTION_RECORD*) actionRecord)->action_state != -2) {
		if (((HE_ACTION_RECORD*) actionRecord)->action_state != 0) {
			return;
		}
		delay = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[0] -
				(gm_RandomMod(((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[1]) & 0xffff);
		index = ((HE_ACTION_RECORD*) actionRecord)->house;
		byte = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2];
		row = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[index];
		id = *(unsigned char*) (((char*) row) + 0x80 + byte);
		if ((float) (id + delay) > 252.0f) {
			delay = (252.0f - (float) id);
		}
		cm_RequestModifyEntityLevel(row->entity_id.s32, byte, delay);
		if (row->entity_state.u8 == 6) {
			byte = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2];
			id = *(unsigned char*) (((char*) row) + 0x80 + byte);
			value = ((float) (id + delay) * 0.023809524f);
			if (value > (int) ((float) id * 0.023809524f)) {
				fn = 0xf8;
				fp = packet;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fp);
					int fill_len_ = (int) (fn);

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
					mov edi, fp          ; edi = destination
					mov ebx, fn          ; ebx = byte count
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
				((HE_MESSAGE_HEADER*) packet)->f_8.s32 = row->entity_id.s32;
				((HE_MESSAGE_HEADER*) packet)->game_time = gm_GameTime;
				((HE_MESSAGE_HEADER*) packet)->game_time_hour.s32 = gm_GameTimeHour;
				((HE_MESSAGE_HEADER*) packet)->game_time_slice = gm_GameTimeSliceDword;
				((HE_MESSAGE_HEADER*) packet)->game_time_tail.s16 = gm_GameTimeTailWord;
				packet[4] = 0x6a;
				((HE_MESSAGE_HEADER*) packet)->f_c.s32 = -1;
				packet[0x36] = 9;
				packet[0x58] = ((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2];
				*(int*) (packet + 0x5c) = value;
				cm_SendCopyEntityData(packet);
			}
			else {
				sprintf(msg, s_6a5b74, byte);
				io_FormatTextBuffer(
					buf,
					(int) str_s_s_2,
					0x16f2,
					((HE_ACTION_RECORD*) actionRecord)->f_ac.u8[2] + 0x16f3
				);
				id = ((ENTITY_RECORD*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) actionRecord)->house].entity_id;
				he_PostEntityMessage(id, id, buf, 0, 0x5fd, msg);
			}
		}
		cm_RequestUpdateResidenceDecor(row->entity_id.s32);
		he_FreeAction(actionRecord);
		return;
	}
	he_FreeAction(actionRecord);
}
