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

extern float flt_0_015;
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
	unsigned char* cand[5];
	int candidateCount;
	ENTITY_SLOT* e0;
	int i;
	int raw_wealth;
	int v29;
	unsigned char* rec;
	unsigned char* e1;
	unsigned char* chosen;
	unsigned char* best;
	int* slot;
	int* ap;
	int record_range_stat_id;
	int related_entity_wealth_score;
	int related_entity_range_stat_id;
	int selected_wealth_score;
	int selected_range_stat_id;
	int fn;
	char* fp;

	fn = sizeof flags;
	fp = (char*) flags;
	__asm {
		mov edi, fp
		mov ebx, fn
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L1
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L1:
		add ecx, ebx
		rep stosb
	}
	rec = (unsigned char*) gm_SlotTableKindView;
	slot = flags;
	do {
		if (!*slot) {
			if (*(unsigned short*) (rec - 2) != 0xffff && rec[6] && rec[0] < 10 && rec[0] != 6 && rec[0] != 7) {
				candidateCount = 0;
				e0 = gm_LookupEntityRecordById(*(unsigned int*) (rec + 0x5a));
				v29 = (e0->entity_state.u8 == 6 || e0->entity_state.u8 == 7);
				ap = (int*) (rec + 0x66);
				for (i = 5; i != 0; i--, ap++) {
					e1 = (unsigned char*) gm_LookupEntityRecordById(*ap);

					if (!e1) {
						continue;
					}
					if (v29) {
						flags[*(unsigned short*) e1] = 1;
					}
					else if (
						e1[8] > 0 && (float) (*(unsigned short*) (e1 + 0xa) + 3) >= *(float*) (e1 + 0x20) &&
						!e1[0x164] && !he_StartHandlungSearch(2, 2, *(unsigned short*) e1, 0, 0x5e)
					) {
						cand[candidateCount] = e1;
						candidateCount++;
					}
					else {
						v29 = 1;
						flags[*(unsigned short*) e1] = 1;
					}
				}
				if (!v29 && candidateCount) {
					rec -= 2;
					record_range_stat_id = gm_MapEntityStatRange(rec[0x164]);
					raw_wealth = gm_CalcPersonWealth(*(unsigned short*) rec);
					v29 = ((float) raw_wealth * flt_0_015);
					related_entity_range_stat_id = gm_MapEntityStatRange(e0->occupation_code.u8);
					raw_wealth = gm_CalcPersonWealth(e0->entity_index.u16);
					related_entity_wealth_score = ((float) raw_wealth * flt_0_015);
					if (record_range_stat_id &&
						!related_entity_range_stat_id) { /* NOLINT(bugprone-branch-clone): keep native branch order. */
						chosen = rec;
						selected_wealth_score = v29;
						selected_range_stat_id = record_range_stat_id;
					}
					else if (
						!record_range_stat_id && related_entity_range_stat_id
					) { /* NOLINT(bugprone-branch-clone): keep native branch order. */
						chosen = (unsigned char*) e0;
						selected_wealth_score = related_entity_wealth_score;
						selected_range_stat_id = related_entity_range_stat_id;
					}
					else if (rec[2] == 5) {
						chosen = rec;
						selected_wealth_score = v29;
						selected_range_stat_id = record_range_stat_id;
					}
					else if (e0->entity_state.u8 != 5 && !rec[9]) {
						chosen = rec;
						selected_wealth_score = v29;
						selected_range_stat_id = record_range_stat_id;
					}
					else {
						chosen = (unsigned char*) e0;
						selected_wealth_score = related_entity_wealth_score;
						selected_range_stat_id = related_entity_range_stat_id;
					}
					if (selected_wealth_score <= 0x320) {
						selected_wealth_score = 0x320;
					}
					best = cand[0];
					flags[*(unsigned short*) best] = 1;
					i = 1;
					if (candidateCount > 1) {
						do {
							e1 = cand[i];
							flags[*(unsigned short*) e1] = 1;
							if (*(unsigned short*) (e1 + 0xa) > *(unsigned short*) (best + 0xa)) {
								best = e1;
							}
							i++;
						} while (i < candidateCount);
					}
					msg.f36 = 0x11;
					msg.message_type = 0x5e;
					msg.candidate_entity_id = *(int*) (best + 4);
					msg.fc = -1;
					msg.selected_entity_id = *(int*) (chosen + 4);
					msg.range_stat_id = gm_GetRangeStatId(selected_range_stat_id, 1);
					msg.wealth_score = selected_wealth_score;
					cm_SendCopyEntityData(&msg);
					rec += 2;
				}
				flags[e0->entity_index.u16] = 1;
				flags[*(unsigned short*) (rec - 2)] = 1;
			}
			else {
				*slot = 1;
			}
		}
		rec += 0x21c;
		slot++;
	} while ((int) rec < 0x85a0a2);
}
