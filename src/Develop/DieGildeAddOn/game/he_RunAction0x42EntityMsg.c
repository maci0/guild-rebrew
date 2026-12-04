


// fcn_00545890 — if([a+0x70]!=-2) gm_DispatchEntityMessage(a+0xac); he_FreeAction(a).

#include "Develop/DieGildeAddOn/game/he_action_record.h"
int __cdecl gm_DispatchEntityMessage(void*);
int __cdecl he_FreeAction(int);

/* ADDRESS: GOLDDE 0x00533cb0 */
void __cdecl he_RunAction0x42EntityMsg(char* action)
{
	if (((HE_ACTION_RECORD*) action)->f_70 != -2) {
		gm_DispatchEntityMessage(action + 0xac);
	}
	he_FreeAction((int) action);
}

