#include <string.h>

/* Message object handed to cm_SendCopyEntityData: 0xf8 bytes, the stores pin
 * +0x04/+0x08/+0x0c/+0x36/+0x58/+0x5c/+0x60. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern unsigned char g_entity_base[];
typedef struct AI_LEVEL_TRAINING_MSG {
	int f0;                     /* 0x00 */
	unsigned char message_type; /* 0x04 */
	char pad5[3];
	int candidate_entity_id; /* 0x08 */
	int fc;                  /* 0x0c */
	char pad10[0x18];
	int f28;            /* 0x28 */
	int f2c;            /* 0x2c */
	int f30;            /* 0x30 */
	unsigned short f34; /* 0x34 */
	unsigned char f36;  /* 0x36 */
	char pad37[0x21];
	int selected_entity_id;      /* 0x58 */
	unsigned char range_stat_id; /* 0x5c */
	char pad5d[3];
	int wealth_score; /* 0x60 */
	char pad64[0x94];
} AI_LEVEL_TRAINING_MSG; /* SIZE 0xf8 */

static const float flt_0_015 = 0.015f;
extern char gm_SlotTableKindView[1];

ENTITY_SLOT* gm_LookupEntityRecordById(unsigned int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
int gm_MapEntityStatRange(unsigned char);
int gm_CalcPersonWealth(unsigned short);
unsigned char gm_GetRangeStatId(int, int);
void cm_SendCopyEntityData(AI_LEVEL_TRAINING_MSG*);

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00493f80 */
void ai_ScheduleLevelTraining(void)
{
	int flags[0x300];
	AI_LEVEL_TRAINING_MSG msg;
	unsigned char* candidates[5];
	int candidateCount;
	ENTITY_SLOT* related_entity;
	int i;
	int raw_wealth;
	int training_blocked_or_wealth_score;
	unsigned char* entity_cursor;
	unsigned char* candidate;
	unsigned char* selected_entity;
	unsigned char* best_candidate;
	int* flag_cursor;
	int* candidate_id_cursor;
	int record_range_stat_id;
	int related_entity_wealth_score;
	int related_entity_range_stat_id;
	int selected_wealth_score;
	int selected_range_stat_id;
	int flag_bytes;
	char* flag_buffer;

	flag_bytes = sizeof flags;
	flag_buffer = (char*) flags;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (flag_buffer);
		int fill_len_ = (int) (flag_bytes);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, flag_buffer ; edi = destination
		mov ebx, flag_bytes  ; ebx = byte count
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
	entity_cursor = (unsigned char*) gm_SlotTableKindView;
	flag_cursor = flags;
	do {
		if (!*flag_cursor) {
			if (*(unsigned short*) (entity_cursor - 2) != 0xffff && entity_cursor[6] && entity_cursor[0] < 10 &&
				entity_cursor[0] != 6 && entity_cursor[0] != 7) {
				related_entity = gm_LookupEntityRecordById(*(unsigned int*) (entity_cursor + 0x5a));
				candidateCount = 0;
				training_blocked_or_wealth_score =
					(related_entity->entity_state.u8 == 6 || related_entity->entity_state.u8 == 7);
				candidate_id_cursor = (int*) (entity_cursor + 0x66);
				for (i = 5; i != 0; i--, candidate_id_cursor++) {
					candidate = (unsigned char*) gm_LookupEntityRecordById(*candidate_id_cursor);

					if (!candidate) {
						continue;
					}
					if (training_blocked_or_wealth_score) {
						flags[*(unsigned short*) candidate] = 1;
					}
					else if (
						candidate[8] > 0 &&
						(float) (*(unsigned short*) (candidate + 0xa) + 3) >= *(float*) (candidate + 0x20) &&
						!candidate[0x164] && !he_StartHandlungSearch(2, 2, *(unsigned short*) candidate, 0, 0x5e)
					) {
						candidates[candidateCount] = candidate;
						candidateCount++;
					}
					else {
						training_blocked_or_wealth_score = 1;
						flags[*(unsigned short*) candidate] = 1;
					}
				}
				if (!training_blocked_or_wealth_score && candidateCount) {
					entity_cursor -= 2;
					record_range_stat_id = gm_MapEntityStatRange(entity_cursor[0x164]);
					raw_wealth = gm_CalcPersonWealth(*(unsigned short*) entity_cursor);
					training_blocked_or_wealth_score = ((float) raw_wealth * flt_0_015);
					related_entity_range_stat_id = gm_MapEntityStatRange(related_entity->occupation_code.u8);
					raw_wealth = gm_CalcPersonWealth(related_entity->entity_index.u16);
					related_entity_wealth_score = ((float) raw_wealth * flt_0_015);
					if (record_range_stat_id &&
						!related_entity_range_stat_id) { /* NOLINT(bugprone-branch-clone): keep native branch order. */
						selected_wealth_score = training_blocked_or_wealth_score;
						selected_range_stat_id = record_range_stat_id;
						selected_entity = entity_cursor;
					}
					else if (
						!record_range_stat_id && related_entity_range_stat_id
					) { /* NOLINT(bugprone-branch-clone): keep native branch order. */
						selected_entity = (unsigned char*) related_entity;
						selected_wealth_score = related_entity_wealth_score;
						selected_range_stat_id = related_entity_range_stat_id;
					}
					else if (entity_cursor[2] == 5) {
						selected_entity = entity_cursor;
						selected_wealth_score = training_blocked_or_wealth_score;
						selected_range_stat_id = record_range_stat_id;
					}
					else if (related_entity->entity_state.u8 != 5 && !entity_cursor[9]) {
						selected_entity = entity_cursor;
						selected_wealth_score = training_blocked_or_wealth_score;
						selected_range_stat_id = record_range_stat_id;
					}
					else {
						selected_entity = (unsigned char*) related_entity;
						selected_wealth_score = related_entity_wealth_score;
						selected_range_stat_id = related_entity_range_stat_id;
					}
					if (selected_wealth_score <= 0x320) {
						selected_wealth_score = 0x320;
					}
					best_candidate = candidates[0];
					flags[*(unsigned short*) best_candidate] = 1;
					i = 1;
					if (candidateCount > 1) {
						do {
							candidate = candidates[i];
							flags[*(unsigned short*) candidate] = 1;
							if (*(unsigned short*) (candidate + 0xa) > *(unsigned short*) (best_candidate + 0xa)) {
								best_candidate = candidate;
							}
							i++;
						} while (i < candidateCount);
					}
					msg.selected_entity_id = *(int*) (selected_entity + 4);
					msg.f36 = 0x11;
					msg.message_type = 0x5e;
					msg.candidate_entity_id = *(int*) (best_candidate + 4);
					msg.fc = -1;
					msg.range_stat_id = gm_GetRangeStatId(selected_range_stat_id, 1);
					msg.wealth_score = selected_wealth_score;
					cm_SendCopyEntityData(&msg);
					entity_cursor += 2;
				}
				flags[related_entity->entity_index.u16] = 1;
				flags[*(unsigned short*) (entity_cursor - 2)] = 1;
			}
			else {
				*flag_cursor = 1;
			}
		}
		entity_cursor += 0x21c;
		flag_cursor++;
	} while ((int) entity_cursor < ((int) g_entity_base + 0x2));
}
