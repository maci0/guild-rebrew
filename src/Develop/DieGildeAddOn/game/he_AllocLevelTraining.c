#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl he_fn_Handlung(void);
int __cdecl cm_SendSetHE(char a1, unsigned char* e);
struct unit* __cdecl he_StartHandlungSearch(int n, ...);

/* ADDRESS: GOLDTL 0x00551650 */
/* ADDRESS: GOLDDE 0x00537a00 */
void __cdecl he_AllocLevelTraining(HE_ACTION_RECORD* e)
{
	int entry;

	entry = (int) he_StartHandlungSearch(2, 0, 0x5e, 2, (unsigned int) e->house);
	while (entry != 0) {
		if (entry != (int) e) {
			*(pos14_7f4c00*) (((char *) e) + 0x52) = gm_GameTime;
			e->f_84 = cm_SendSetHE(-1, (unsigned char*) e);
			return;
		}
		entry = he_fn_Handlung();
	}
	e->f_70 = 0;
	((char *) e)[0xb8] = 0;
	e->f_84 = cm_SendSetHE(0, (unsigned char*) e);
}
