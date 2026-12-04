


#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDE 0x004b4d40 */
int __cdecl cm_ChkCutsceneReady(char* a1)
{
	int i;
	ENTITY_SLOT* e;
	int v;

	if (*(int*) (a1 + 0x10) == -1) {
		return 1;
	}
	for (i = 0; i < 0x10; i++) {
		e = gm_LookupEntityRecordById(*(int*) (a1 + 0x14 + i * 4));
		if (e != 0 && (e->entity_state.c == 6 || e->entity_state.c == 7)) {
			v = e->cutscene_id;
			if (v != -1 && v != *(int*) (a1 + 0x10)) {
				return 1;
			}
		}
	}
	return 0;
}
