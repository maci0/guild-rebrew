/* clang-format off */
extern unsigned short* cut_CombatDefenderEntity;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */

char* gm_LookupEntityRecordIn32SlotTable(int);
double gm_RandomFloat01(void);

/* ADDRESS: GOLDTL 0x004d3fe0 */
/* ADDRESS: GOLDDETL 0x004c12d0 */
/* ADDRESS: GOLDDE 0x004d2f80 */
void cut_AssignCombatTeamOrders(char* teamActor)
{
	char* rec;
	char* base;
	char* e;
	float* w;
	float best;
	float rnd;
	int n;
	float f;
	char* ent[16];
	int i;
	int k;
	int auswahl;
	int chosen;

	chosen = 0;
	n = 0;
	auswahl = 0;
	rec = 0;
	w = cut_GetCombatActionWeights(teamActor);
	for (i = 0; i < ((unsigned char*) cut_ActiveBattleContext)[0x30]; i++) {
		if (*(int*) ((char*) cut_ActiveBattleContext + 0x34 + i * 4) == ((ENTITY_SLOT*) teamActor)->entity_id.s32) {
			rec = cut_ParticipantSlots + i * 0x35c;
			break;
		}
	}
	if (teamActor == (char*) cut_CombatDefenderEntity) {
		base = (char*) cut_ActiveBattleContext + 0xc0;
	}
	else {
		base = (char*) cut_ActiveBattleContext + 0x80;
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (base + i * 4) != -1) {
			ent[i] = gm_LookupEntityRecordIn32SlotTable(*(int*) (base + i * 4));
			n++;
		}
		else {
			ent[i] = 0;
		}
	}
	if (n > 0) {
		k = n;
		do {
			rnd = gm_RandomFloat01();
			for (i = 0; i < 6; i++) {
				if (rnd <= w[i]) {
					auswahl = i;
					break;
				}
			}
			best = -1.0f;
			for (i = 0; i < 16; i++) {
				if (ent[i] != 0) {
					f = cut_ScoreCombatUnitMode(ent[i], auswahl);
					if (f > best) {
						best = f;
						chosen = i;
					}
				}
			}
			e = ent[chosen];
			if (e[0x1c4] == 0 || cut_RandFloat() > 0.25) {
				e[0x1c4] = auswahl;
				ent[chosen] = 0;
			}
			k--;
		} while (k != 0);
	}
	for (i = 0; i < 16; i++) {
		if (*(int*) (base + i * 4) != -1) {
			cut_AssignCombatUnitOrder(rec, gm_LookupEntityRecordIn32SlotTable(*(int*) (base + i * 4)));
		}
	}
}
