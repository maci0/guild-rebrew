/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */

extern const int gm_OfficeCandidateIncludeMasks[3];
extern const int gm_OfficeCandidateExcludeMasks[3];
extern const int gm_TitleWealthThresholds[10];
extern unsigned char gm_ActiveTownIndex;

void gm_RandomizeIntArray(int, int*);
int __ftol(void);
int gm_RandomMod(int);
int gm_GetRangeStatId(int, int);
int gm_IsInRange(int);
int cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);
void cm_StepCommandQueue(void);
float gm_RandomFloat01(void);
char* cm_GetCommandResult(int);
void cm_RequestMoveCredits(int, int, unsigned char, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
/* clang-format on */
void cm_AppendPacketFieldDelta(int, int, int, int*);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLD 0x4ad7a0 */
/* ADDRESS: GOLDDETL 0x0049bc00 */
/* ADDRESS: GOLD 0x004ad7a0 */
/* ADDRESS: GOLDDE 0x004ad7a0 */
void gm_ReplenishOfficeCandidates(void)
{
	int cnt;
	int seven;
	int kind;
	float score[3];
	int owner[3];
	int kinds[3];
	int ids[15];
	int i;
	int j;
	int k;
	int h;
	int x;
	int v;
	int mask;
	char* candidate;
	ENTITY_RECORD* p;

	ids[0] = 1;
	ids[1] = 2;
	ids[2] = 3;
	ids[3] = 4;
	ids[4] = 5;
	ids[5] = 6;
	ids[6] = 7;
	ids[7] = 8;
	ids[8] = 9;
	ids[9] = 10;
	ids[10] = 11;
	ids[11] = 12;
	ids[12] = 13;
	ids[13] = 14;
	ids[14] = 15;
	score[0] = 0.0f;
	score[1] = 0.0f;
	score[2] = 0.0f;
	owner[0] = -1;
	owner[1] = -1;
	owner[2] = -1;
	kinds[0] = 15;
	kinds[1] = 21;
	kinds[2] = 27;
	for (i = 0; i < 768; i++) {
		p = ((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (p->mode >= 7 && (p->entity_state == 6 || p->entity_state == 7 || p->entity_state == 5 ||
							 p->entity_state == 4 || p->entity_state == 3 || p->entity_state == 2)) {
			k = 3;
			do {
				j = k - 1;
				if ((p->entity_flags & gm_OfficeCandidateExcludeMasks[j]) == 0 &&
					(p->entity_flags & gm_OfficeCandidateIncludeMasks[j]) != 0) {
					if (p->entity_id != owner[(j + 1) % 3] && p->entity_id != owner[(j + 2) % 3]) {
						score[j] += 0.67f;
						owner[j] = p->entity_id;
					}
					score[j] += 0.33f;
				}
			} while (--k != 0);
		}
	}
	gm_RandomizeIntArray(15, ids);
	for (j = 0, k = 0; j < 3; j++) {
		for (cnt = score[j]; cnt < 2; cnt++) {
			x = gm_GetRangeStatId(ids[k++], (unsigned short) gm_RandomMod(3) + 4);
			h = cm_RequestAllocSpieler(3, -1, -1, gm_RandomMod(8) + 0x19, -1, x, 0, gm_IsInRange(x));
			if (h != -1) {
				do {
					if (cm_GetCommandStatus(h) != 0) {
						break;
					}
					cm_StepCommandQueue();
				} while (1);
			}
			if (cm_GetCommandStatus(h) != 1) {
				return;
			}
			seven = 7;
			v = (gm_TitleWealthThresholds[7] * ((gm_RandomFloat01() + 1.0f) * 0.5f));
			kind = kinds[j];
			candidate = cm_GetCommandResult(h);
			cm_RequestMoveCredits(*(int*) (candidate + 4), -1, gm_ActiveTownIndex, v);
			cm_BeginPacketFieldDelta(candidate, *(int*) (candidate + 4));
			cm_AppendPacketFieldDelta(1, 1, 0xd, &seven);
			cm_AppendPacketFieldDelta(1, 1, 0x167, &kind);
			cm_RequestChangeAttribute();
			mask = gm_OfficeCandidateIncludeMasks[j];
			if (j == 2) {
				mask |= gm_OfficeCandidateIncludeMasks[(unsigned short) gm_RandomMod(j)];
			}
			cm_RequestChangeBits(*(int*) (candidate + 4), 0x1cc, 4, mask, 0);
		}
	}
}
