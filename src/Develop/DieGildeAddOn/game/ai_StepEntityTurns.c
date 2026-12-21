/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

/* SIZE 0xe */

/* SIZE 0x21c */
typedef struct {
	unsigned short id;
	unsigned char kind;
	char pad3;
	int h;
	char pad8[0x24 - 8];
	int gold;
	char pad28[0x1cc - 0x28];
	int flags;
	char pad1d0[0x21c - 0x1d0];
} AI_STEP_ENTITY;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern GAME_TIMESTAMP ai_LastTurnTimestamp;
extern int ai_NextTurnEntityIndex;
extern int ai_TurnCarryAccumulator;
extern int gm_DifficultyLevel;
float ai_DifficultyFactor = 1.0f;
float ai_DifficultyRate = 0.5f;
extern unsigned char gm_ClientModeFlags;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

int gm_GetElapsedMinutes(GAME_TIMESTAMP* a, GAME_TIMESTAMP* b);
int sprintf(char*, char*, ...);
void ai_RepairMeisterObjects(char* e);
int gm_IsLocalSimEntity(AI_STEP_ENTITY* e);
/* clang-format off */
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);

/* ADDRESS: GOLD 0x0047e550 */
/* ADDRESS: GOLDTL 0x0047da10 */
/* ADDRESS: GOLDDETL 0x0046c9d0 */
/* ADDRESS: GOLDDE 0x0047e560 */
void ai_StepEntityTurns(void)
{
	float f;
	int n;
	GAME_TIMESTAMP now;
	char buf[0x400];
	AI_STEP_ENTITY* e;
	int d;
	int k;
	int idx;

	now = (*(GAME_TIMESTAMP*) &gm_GameTime);
	d = gm_GetElapsedMinutes(&ai_LastTurnTimestamp, &now);
	f = d * 12.8f;
	n = f;
	ai_DifficultyFactor = gm_DifficultyLevel;
	ai_DifficultyRate = gm_DifficultyLevel * 0.0625f + 0.5f;
	if (d <= 0 || (*(GAME_TIMESTAMP*) &gm_GameTime).hour > 0x16 || (*(GAME_TIMESTAMP*) &gm_GameTime).hour < 6) {
		return;
	}
	if (ai_LastTurnTimestamp.unit_0 < now.unit_0) {
		ai_LastTurnTimestamp = now;
		return;
	}
	if (d > 0x3c) {
		ai_LastTurnTimestamp.hour++;
		n = 0x300;
	}
	else {
		ai_LastTurnTimestamp = now;
		(*(float*) &ai_TurnCarryAccumulator) += f - n;
		if ((*(float*) &ai_TurnCarryAccumulator) >= 1.0f) {
			(*(float*) &ai_TurnCarryAccumulator) -= 1.0f;
			n++;
		}
	}
	sprintf(buf, "Player count: %i, Starting with: %i Count: %i Deltatime: %i", n, ai_NextTurnEntityIndex, n, d);
	idx = ai_NextTurnEntityIndex;
	for (k = n; k != 0; k--) {
		if ((*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx].entity_index) != 0xffff) {
			e = ((AI_STEP_ENTITY*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
			ai_RepairMeisterObjects(e);
			if ((*(GAME_TIMESTAMP*) &gm_GameTime).hour > 6 && (*(GAME_TIMESTAMP*) &gm_GameTime).hour < 0x16 &&
				(gm_ClientModeFlags & 0x80) == 0 &&
				(e->kind == 5 || ((e->id ^ (*(GAME_TIMESTAMP*) &gm_GameTime).hour) & 1) == 0)) {
				ai_UpdateEntityTurn(e);
			}
			if ((gm_IsLocalSimEntity(e) != 0 && e->gold != 0) || (e->flags & 0x3000)) {
				int v;

				v = -e->gold - (int) (e->gold * -0.89f);
				cm_BeginPacketFieldDelta((char*) e, e->h);
				cm_AppendPacketFieldValue(4, 1, 0x24, &v);
				cm_RequestChangeAttribute();
			}
		}
		idx = (idx + 1) % 0x300;
	}
	ai_NextTurnEntityIndex = idx;
	if (ai_NextTurnEntityIndex == 0x300) {
		ai_NextTurnEntityIndex = 0;
		ai_LastTurnTimestamp.hour++;
		ai_LastTurnTimestamp.minute = 0;
		ai_LastTurnTimestamp.second = 0;
		(*(float*) &ai_TurnCarryAccumulator) = 0;
	}
	sprintf(buf, "Next Player: %i", ai_NextTurnEntityIndex);
}
