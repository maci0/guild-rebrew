


// SIZE 0xe
#include "Develop/DieGildeAddOn/game/he_action_record.h"
typedef struct {
	char b[14];
} Stamp;

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
void __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDE 0x0059c7b0 */
void __cdecl cm_CompleteAction0x0f(char* e)
{
	char* p;

	for (p = he_StartHandlungSearch(1, 0, 0xf); p != 0; p = he_fn_Handlung()) {
		if (((HE_ACTION_RECORD*) p)->f_ac.s32 == *(int*) (e + 2)) {
			*(Stamp*) (p + 0x52) = (*(Stamp*)&gm_GameTime);
			cm_SendSetHE(-1, p);
			return;
		}
	}
}
