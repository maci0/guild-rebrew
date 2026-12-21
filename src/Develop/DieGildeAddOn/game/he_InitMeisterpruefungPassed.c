/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, ...);

/* ADDRESS: GOLDDETL 0x0054b440 */
/* ADDRESS: GOLDDE 0x0055ce00 */
void he_InitMeisterpruefungPassed(char* action)
{
	HE_ACTION_RECORD* found;

	gm_LookupEntityRecordById(*(int*) (action + 0xac));
	found = he_StartHandlungSearch(2, 2, *(unsigned short*) (action + 8), 0, 0x25);
	if (found != 0) {
		found->action_state = -1;
	}
	*(pos14_7f4c00*) (action + 0x52) = (*&gm_GameTime);
}
