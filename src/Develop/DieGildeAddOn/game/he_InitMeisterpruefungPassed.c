





// SIZE 0xe

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

char* __cdecl gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, ...);

/* ADDRESS: GOLDDE 0x0054b440 */
void __cdecl he_InitMeisterpruefungPassed(char* action)
{
	HE_ACTION_RECORD* found;

	gm_LookupEntityRecordById(*(int*) (action + 0xac));
	found = he_StartHandlungSearch(2, 2, *(unsigned short*) (action + 8), 0, 0x25);
	if (found != 0) {
		found->f_70 = -1;
	}
	*(pos14_7f4c00*) (action + 0x52) = (*(pos14_7f4c00*)&gm_GameTime);
}
