#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
void gm_KillSpieler(int slotIndex, int removeMode);

/* ADDRESS: GOLD 0x004c8de0 */
/* ADDRESS: GOLDTL 0x004c9980 */
/* ADDRESS: GOLDDETL 0x004b7160 */
/* ADDRESS: GOLDDE 0x004c8de0 */
int cm_ExRemoveSpieler(char* x, char* out)
{
	ENTITY_SLOT* e;
	int ok;

	ok = 0;
	if (out != 0) {
		*out = 2;
	}
	e = gm_LookupEntityRecordById(*(int*) (x + 0x10));
	if (e != 0) {
		ok = 1;
		((void (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, e->entity_index.u16, 0);
		if (e->character_instance.p != 0 && *(int*) (e->character_instance.p + 0x28) != -1) {
			evt_RequestScriptExit(evt_FindScriptById(*(int*) (e->character_instance.p + 0x28)));
		}
		gm_KillSpieler(e->entity_index.u16, *(int*) (x + 0x14));
	}
	if (out != 0 && ok != 0) {
		*out = 1;
	}
	return 0;
}
