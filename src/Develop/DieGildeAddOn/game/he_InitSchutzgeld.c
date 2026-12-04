#include "Develop/DieGildeAddOn/game/he_action_record.h"
int __cdecl cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;




void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDE 0x005397d0 */
void __cdecl he_InitSchutzgeld(char* o)
{
	((HE_ACTION_RECORD*) o)->f_84 = -1;
	if ((o[0x78] & 4) == 0) {
		((HE_ACTION_RECORD*) o)->f_b8 = -1;
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) o)->f_70 = 1;
		((HE_ACTION_RECORD*) o)->f_84 = cm_SendSetHE(1, o);
	}
}
