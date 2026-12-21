#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <stdio.h>
#include <string.h>
extern char str_NPC_s_i_waehlt_s[21];
extern char str_prva_ANKLAGE_ERHEBEN[21];
extern char str_prva_BELEIDIGUNG[17];
extern char str_prva_ERPRESSUNG[16];
extern char str_prva_FURCHT_EINFLOESSEN[24];
extern char str_prva_WERBUNG[13];
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
int gm_LookupEntityRecordById(int);
int gm_CheckPrivilege(int, void*, void*);

/* ADDRESS: GOLD 0x004aa430 */
/* ADDRESS: GOLDTL 0x004aa550 */
/* ADDRESS: GOLDDETL 0x00498890 */
/* ADDRESS: GOLDDE 0x004aa430 */
int ai_DispatchPrivilege(unsigned short* actor, char* request, char* context)
{
	char privilege_label[0x40];
	char privilege_query[0x220];
	char npc_selection_text[0x100];
	HE_ACTION_RECORD* matching_action;
	unsigned char privilege_result;

	if (*request != 0x10) {
		return 0;
	}
	memset(privilege_query, 0, sizeof(privilege_query));
	*(int*) (privilege_query + 0x21c) = 0;
	if ((*(int*) ((char*) actor + 0x1c8) & 0x100) && *(int*) (request + 8) == 4) {
		matching_action = he_StartHandlungSearch(1, 0, 0x45);
		while (matching_action != 0) {
			if (matching_action->f_ac.s32 == *(int*) ((char*) actor + 4)) {
				*(int*) (privilege_query + 0x21c) = gm_LookupEntityRecordById(matching_action->f_b0);
				break;
			}
			matching_action = he_fn_Handlung();
		}
		if (matching_action == 0) {
			return 0;
		}
	}
	*(int*) privilege_query = *(int*) (request + 8);
	switch (*(int*) (request + 4)) {
	case 0:
		sprintf(privilege_label, str_prva_WERBUNG);
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 3:
		sprintf(privilege_label, str_prva_ANKLAGE_ERHEBEN);
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 4:
		sprintf(privilege_label, str_prva_ERPRESSUNG);
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 7:
		sprintf(privilege_label, str_prva_FURCHT_EINFLOESSEN);
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	case 8:
		sprintf(privilege_label, str_prva_BELEIDIGUNG);
		*(int*) (privilege_query + 0x214) = *(int*) (context + 4);
		break;
	default:
		return 0;
	}
	sprintf(npc_selection_text, str_NPC_s_i_waehlt_s, actor + 0x18, (int) *actor, privilege_label);
	privilege_result = gm_CheckPrivilege(*(int*) (request + 4), actor, privilege_query);
	return 0 == (privilege_result & 0x60);
}
