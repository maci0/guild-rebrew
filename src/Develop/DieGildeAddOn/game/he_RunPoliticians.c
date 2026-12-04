


// SIZE 0x10
#include "Develop/DieGildeAddOn/game/he_action_record.h"
struct job {
	int house;
	int item;
	unsigned char f8;
	unsigned char flags;
	char pada[6];
};

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl cm_GetCommandStatus(int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl he_ReturnPoliticianFromJob(struct job*);
void __cdecl gm_SimulatePoliticians(struct job*);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x005401f0 */
void __cdecl he_RunPoliticians(char* u)
{
	int n;
	int i;

	if (((HE_ACTION_RECORD*) u)->f_70 != -1 && ((HE_ACTION_RECORD*) u)->f_70 != -2) {
		if (u[0x78] & 4) {
			return;
		}
		if (((HE_ACTION_RECORD*) u)->f_84 != -1 && cm_GetCommandStatus(((HE_ACTION_RECORD*) u)->f_84) == 0) {
			return;
		}
		*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 5, 0);
		n = 0;
		((HE_ACTION_RECORD*) u)->f_84 = -1;
		if (((HE_ACTION_RECORD*) u)->f_56.u16 >= 0x11) {
			for (i = 0; i < 10; i++) {
				if (he_ReturnPoliticianFromJob(&((struct job*) (u + 0xac))[i]) == 2) {
					n++;
				}
			}
			if (n == 0) {
				((HE_ACTION_RECORD*) u)->f_56.u16 = n;
				(((HE_ACTION_RECORD*) u)->f_52)++;
			}
			cm_SendSetHE(0, u);
			return;
		}
		for (i = 0; i < 10; i++) {
			if (((struct job*) (u + 0xac))[i].flags & 4) {
				he_ReturnPoliticianFromJob(&((struct job*) (u + 0xac))[i]);
			} else {
				gm_SimulatePoliticians(&((struct job*) (u + 0xac))[i]);
			}
			if (((struct job*) (u + 0xac))[i].flags & 1) {
				n++;
			}
		}
		for (i = 0; i < 10; i++) {
			((HE_ACTION_RECORD*) u)->f_84 = he_TryDispatchNpcAction(&((struct job*) (u + 0xac))[i], n, 0);
			if (((HE_ACTION_RECORD*) u)->f_84 != -1) {
				*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
				gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 1, 0);
				break;
			}
		}
		cm_SendSetHE(0, u);
	} else {
		he_FreeAction(u);
	}
}
