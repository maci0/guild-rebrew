#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDETL 0x004b4d40 */
/* ADDRESS: GOLDDE 0x004c69c0 */
int cm_ChkCutsceneReady(char* command)
{
	int i;
	ENTITY_SLOT* entity_slot;
	int active_cutscene_id;

	if (*(int*) (command + 0x10) == -1) {
		return 1;
	}
	for (i = 0; i < 0x10; i++) {
		entity_slot = gm_LookupEntityRecordById(*(int*) (command + 0x14 + i * 4));
		if (entity_slot != 0 && (entity_slot->entity_state.c == 6 || entity_slot->entity_state.c == 7)) {
			active_cutscene_id = entity_slot->cutscene_id;
			if (active_cutscene_id != -1 && active_cutscene_id != *(int*) (command + 0x10)) {
				return 1;
			}
		}
	}
	return 0;
}
