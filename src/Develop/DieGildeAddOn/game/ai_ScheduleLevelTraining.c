#include <string.h>

/* Message object handed to cm_SendCopyEntityData: 0xf8 bytes, the stores pin
 * +0x04/+0x08/+0x0c/+0x36/+0x58/+0x5c/+0x60. */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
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
extern char gm_EntitySlotTable[];

#define ENTITY_SLOT_COUNT 0x300
#define ENTITY_SLOTS ((ENTITY_SLOT*) gm_EntitySlotTable)

ENTITY_SLOT* gm_LookupEntityRecordById(unsigned int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
int gm_MapEntityStatRange(int);
int gm_CalcPersonWealth(unsigned short);
unsigned char gm_GetRangeStatId(int, int);
void cm_SendCopyEntityData(AI_LEVEL_TRAINING_MSG*);

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00493f80 */
void ai_ScheduleLevelTraining(void)
{
	int flags[ENTITY_SLOT_COUNT];
	ENTITY_SLOT* candidates[5];
	int slot;
	int i;
	int candidate_count;
	int training_blocked;
	ENTITY_SLOT* parent;
	ENTITY_SLOT* related_entity;
	ENTITY_SLOT* candidate;
	ENTITY_SLOT* best_candidate;
	ENTITY_SLOT* selected_entity;
	int parent_range_stat_id;
	int parent_wealth_score;
	int related_range_stat_id;
	int related_wealth_score;
	int selected_range_stat_id;
	int selected_wealth_score;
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
	for (slot = 0; slot < ENTITY_SLOT_COUNT; slot++) {
		if (flags[slot]) {
			continue;
		}
		if (ENTITY_SLOTS[slot].entity_index.u16 != 0xffff && ENTITY_SLOTS[slot].health.u8 &&
			ENTITY_SLOTS[slot].entity_state.u8 < 10 && ENTITY_SLOTS[slot].entity_state.u8 != 6 &&
			ENTITY_SLOTS[slot].entity_state.u8 != 7) {
			parent = &ENTITY_SLOTS[slot];
			related_entity = gm_LookupEntityRecordById(ENTITY_SLOTS[slot].spouse_entity_id);
			training_blocked = 0;
			if (related_entity->entity_state.u8 == 6 || related_entity->entity_state.u8 == 7) {
				training_blocked = 1;
			}
			candidate_count = 0;
			for (i = 0; i < 5; i++) {
				candidate = gm_LookupEntityRecordById(((int*) ENTITY_SLOTS[slot].pad_68)[i]);
				if (!candidate) {
					continue;
				}
				if (training_blocked) {
					flags[candidate->entity_index.u16] = 1;
				}
				else if (
					candidate->health.u8 > 0 && (float) (candidate->profession_type + 3) >= candidate->rotation.f32 &&
					!candidate->occupation_code.u8 &&
					!he_StartHandlungSearch(2, 2, candidate->entity_index.u16, 0, 0x5e)
				) {
					candidates[candidate_count] = candidate;
					candidate_count++;
				}
				else {
					training_blocked = 1;
					flags[candidate->entity_index.u16] = 1;
				}
			}
			if (!training_blocked && candidate_count) {
				AI_LEVEL_TRAINING_MSG msg;

				parent_range_stat_id = gm_MapEntityStatRange(parent->occupation_code.u8);
				parent_wealth_score = gm_CalcPersonWealth(parent->entity_index.u16) * flt_0_015;
				related_range_stat_id = gm_MapEntityStatRange(related_entity->occupation_code.u8);
				related_wealth_score = gm_CalcPersonWealth(related_entity->entity_index.u16) * flt_0_015;
				/* NOLINTBEGIN(bugprone-branch-clone): the native code keeps one branch per condition. */
				if (parent_range_stat_id && !related_range_stat_id) {
					selected_range_stat_id = parent_range_stat_id;
					selected_wealth_score = parent_wealth_score;
					selected_entity = parent;
				}
				else if (!parent_range_stat_id && related_range_stat_id) {
					selected_range_stat_id = related_range_stat_id;
					selected_wealth_score = related_wealth_score;
					selected_entity = related_entity;
				}
				else if (parent->entity_state.u8 == 5) {
					selected_range_stat_id = parent_range_stat_id;
					selected_wealth_score = parent_wealth_score;
					selected_entity = parent;
				}
				else if (related_entity->entity_state.u8 == 5) {
					selected_range_stat_id = related_range_stat_id;
					selected_wealth_score = related_wealth_score;
					selected_entity = related_entity;
				}
				else if (!parent->gender.u8) {
					selected_range_stat_id = parent_range_stat_id;
					selected_wealth_score = parent_wealth_score;
					selected_entity = parent;
				}
				else {
					selected_range_stat_id = related_range_stat_id;
					selected_wealth_score = related_wealth_score;
					selected_entity = related_entity;
				}
				/* NOLINTEND(bugprone-branch-clone) */
				if (selected_wealth_score <= 800) {
					selected_wealth_score = 800;
				}
				best_candidate = candidates[0];
				flags[best_candidate->entity_index.u16] = 1;
				for (i = 1; i < candidate_count; i++) {
					candidate = candidates[i];
					flags[candidate->entity_index.u16] = 1;
					if (candidate->profession_type > best_candidate->profession_type) {
						best_candidate = candidate;
					}
				}
				msg.f36 = 0x11;
				msg.message_type = 0x5e;
				msg.candidate_entity_id = best_candidate->entity_id.s32;
				msg.fc = -1;
				msg.selected_entity_id = selected_entity->entity_id.s32;
				msg.range_stat_id = gm_GetRangeStatId(selected_range_stat_id, 1);
				msg.wealth_score = selected_wealth_score;
				cm_SendCopyEntityData(&msg);
			}
			flags[related_entity->entity_index.u16] = 1;
			flags[ENTITY_SLOTS[slot].entity_index.u16] = 1;
		}
		else {
			flags[slot] = 1;
		}
	}
}
