


#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
void __cdecl he_AssignActionSlot(int, int, int, int);
int __cdecl evt_FindScriptById(int);
void __cdecl evt_RequestScriptExit(int);
void __cdecl gm_KillSpieler(int, int);

/* ADDRESS: GOLDDE 0x004b7160 */
int __cdecl cm_ExRemoveSpieler(char* x, char* out)
{
	ENTITY_SLOT* e;
	int ok;

	ok = 0;
	if (out != 0)
		*out = 2;
	e = gm_LookupEntityRecordById(*(int*) (x + 0x10));
	if (e != 0) {
		ok = 1;
		he_AssignActionSlot(0, 0, e->entity_index.u16, 0);
		if (e->f_184.p != 0 && *(int*) (e->f_184.p + 0x28) != -1)
			evt_RequestScriptExit(evt_FindScriptById(*(int*) (e->f_184.p + 0x28)));
		gm_KillSpieler(e->entity_index.u16, *(int*) (x + 0x14));
	}
	if (out != 0 && ok != 0)
		*out = 1;
	return 0;
}
