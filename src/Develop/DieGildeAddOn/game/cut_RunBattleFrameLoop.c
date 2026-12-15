#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"

int main_RunFrameLoop(void*, int);
ENTITY_SLOT* gm_LookupEntityRecordIn32SlotTable(int);

struct BATTLE_UNIT_SLOT {
	int id;
	int active;
	char pad8[0x24];
};
/* SIZE 0x2c */

/* ADDRESS: GOLDTL 0x004d4640 */
void cut_RunBattleFrameLoop(char* context)
{
	struct BATTLE_UNIT_SLOT* s;
	ENTITY_SLOT* r;
	int busy;
	int i;

	while (cut_CombatCancelledEntity == 0 && main_RunFrameLoop(cut_RunBattleFrameLoop, 0x7d6c6) != 0) {
		d3_UpdateCameraAtScreenEdges();
		busy = 0;
		for (i = 0; i < 16; i++) {
			s = (struct BATTLE_UNIT_SLOT*) (context + 0x94) + i;
			if (s->active != 0 && s->id != -1) {
				r = gm_LookupEntityRecordIn32SlotTable(s->id);
				if (r != 0 && r->character_instance.p != 0 && *(int*) (r->character_instance.p + 0x128) != 0) {
					busy = 1;
					break;
				}
			}
		}
		if (cut_UpdateActiveBombs() != 0) {
			busy = 1;
		}
		if (d3_UpdateMineExplosions() != 0) {
			busy = 1;
		}
		cut_UpdateCombatEffects();
		if (busy == 0) {
			d2_DialogCloseRequested = 1;
		}
	}
}
