#include <stdio.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_CheckPrivilege(int, void*, void*);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x498890: addresses read from its body (D18) */
#define ADDR_67FB1C 0x62a16c
#define ADDR_67FB04 0x62a154
#define ADDR_67FAF4 0x62a144
#define ADDR_67FADC 0x62a12c
#define ADDR_67FAC8 0x62a118
#define ADDR_67FAB0 0x62a100
#else
#define ADDR_67FB1C 0x67fb1c
#define ADDR_67FB04 0x67fb04
#define ADDR_67FAF4 0x67faf4
#define ADDR_67FADC 0x67fadc
#define ADDR_67FAC8 0x67fac8
#define ADDR_67FAB0 0x67fab0
#endif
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
		format = (char*) ADDR_67FB1C;
		break;
	case 3:
		format = (char*) ADDR_67FB04;
		break;
	case 4:
		format = (char*) ADDR_67FAF4;
		break;
	case 7:
		format = (char*) ADDR_67FADC;
		break;
	case 8:
		format = (char*) ADDR_67FAC8;
		break;
	default:
		return 0;
	}
	sprintf(text, format);
	*(int*) (msg + 0x214) = *(int*) (a2 + 4);
	sprintf(text2, (char*) ADDR_67FAB0, a0 + 0x18, (int) *a0, text);
	r = gm_CheckPrivilege(*(int*) (request + 4), a0, msg);
	return (r & 0x60) == 0;
}
