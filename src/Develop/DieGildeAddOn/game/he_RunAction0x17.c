/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(char*, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00547450 */
/* ADDRESS: GOLDDE 0x00558e10 */
void he_RunAction0x17(char* e)
{
	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 3:
		*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
		gm_AddTime(e + 0x52, 0, 1, 0);
		break;
	case 9:
		he_FreeAction(e);
		break;
	}
}
