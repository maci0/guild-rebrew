#include <stdio.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_NPC_s_i_waehlt_s[21];
extern char str_prva_ANKLAGE_ERHEBEN[21];
extern char str_prva_BELEIDIGUNG[17];
extern char str_prva_ERPRESSUNG[16];
extern char str_prva_FURCHT_EINFLOESSEN[24];
extern char str_prva_WERBUNG[13];
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_CheckPrivilege(int, void*, void*);

/* ADDRESS: GOLDTL 0x004aa550 */
/* ADDRESS: GOLDDE 0x00498890 */
int __cdecl ai_DispatchPrivilege(unsigned short* a0, char* request, char* a2)
{
	char text[0x40];
	char msg[0x220];
	char text2[0x100];
	HE_ACTION_RECORD* e;
	int r;
	char* format;

	if (*request != 0x10) {
		return 0;
	}
	memset(msg, 0, sizeof(msg));
	*(int*) (msg + 0x21c) = 0;
	if ((*(int*) ((char*) a0 + 0x1c8) & 0x100) && *(int*) (request + 8) == 4) {
		e = he_StartHandlungSearch(1, 0, 0x45);
		while (e != 0) {
			if (e->f_ac.s32 == *(int*) ((char*) a0 + 4)) {
				*(int*) (msg + 0x21c) = gm_LookupEntityRecordById(e->f_b0);
				break;
			}
			e = he_fn_Handlung();
		}
		if (e == 0) {
			return 0;
		}
	}
	*(int*) msg = *(int*) (request + 8);
	switch (*(int*) (request + 4)) {
	case 0:
		format = str_prva_WERBUNG;
		break;
	case 3:
		format = str_prva_ANKLAGE_ERHEBEN;
		break;
	case 4:
		format = str_prva_ERPRESSUNG;
		break;
	case 7:
		format = str_prva_FURCHT_EINFLOESSEN;
		break;
	case 8:
		format = str_prva_BELEIDIGUNG;
		break;
	default:
		return 0;
	}
	sprintf(text, format);
	*(int*) (msg + 0x214) = *(int*) (a2 + 4);
	sprintf(text2, str_NPC_s_i_waehlt_s, a0 + 0x18, (int) *a0, text);
	r = gm_CheckPrivilege(*(int*) (request + 4), a0, msg);
	return (r & 0x60) == 0;
}
