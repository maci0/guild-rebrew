





// SIZE 0xe

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDE 0x0053c4c0 */
void __cdecl he_InitAction0x6d(HE_ACTION_RECORD* e)
{
	if ((e->flags.c & 4) == 0) {
		*(pos14_7f4c00*) (((char *) e) + 0x52) = (*&gm_GameTime);
		e->f_ac.s32 = 0;
		e->f_b0 = 0;
		e->f_84 = cm_SendSetHE(0, (char *) e);
	}
}
