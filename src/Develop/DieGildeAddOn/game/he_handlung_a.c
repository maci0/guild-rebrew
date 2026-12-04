#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/entity_record.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int a, int b, int c);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);

HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int a, int b, int c);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
char* __cdecl gm_StartFilteredEntitySearch(int a, int b, int c);

/* ADDRESS: GOLD 0x0050a150 */
/* ADDRESS: GOLDTL 0x0050d5d0 */
/* ADDRESS: GOLDDE 0x004f8320 */
int __cdecl he_GetActiveKrediteByBorrower(int id, char* owner, char** out)
{
	HE_ACTION_RECORD* action;
	int count;

	count = 0;
	action = he_StartHandlungSearch(1, count, 0x23);
	while (action != 0) {
		if (count >= 9) {
			break;
		}
		if (action->f_b0 == *(int*) (((char *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[id] + 4)) && (owner == 0 || action->f_ac.s32 == *(int*) (owner + 1))) {
			out[count++] = (char *) action;
		}
		action = he_fn_Handlung();
	}
	return count;
}

/* ADDRESS: GOLD 0x0050a1c0 */
/* ADDRESS: GOLDTL 0x0050d640 */
/* ADDRESS: GOLDDE 0x004f8390 */
int __cdecl he_GetActiveKrediteByLender(int key, char* obj, unsigned int id, char** out)
{
	HE_ACTION_RECORD* action;
	char* lender;
	int count;

	count = 0;
	action = he_StartHandlungSearch(1, count, 0x23);
	while (action != 0) {
		if (count >= 9) {
			break;
		}
		lender = gm_StartFilteredEntitySearch(1, 1, action->f_ac.s32);
		if (lender != 0 && *(unsigned short*) (lender + 0x27) == key && (obj == 0 || obj == lender)
		    && (id == 0xffff || *(int*) (((char *)&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[id] + 4)) == action->f_b0)) {
			out[count++] = (char *) action;
		}
		action = he_fn_Handlung();
	}
	return count;
}
