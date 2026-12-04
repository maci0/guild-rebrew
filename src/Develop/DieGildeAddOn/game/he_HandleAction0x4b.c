


#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

int __cdecl cm_GetCommandStatus(int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00536890 */
void __cdecl he_HandleAction0x4b(HE_ACTION_RECORD* u)
{
	if (u->f_84 != -1 && cm_GetCommandStatus(u->f_84) == 0) {
		return;
	}
	u->f_84 = -1;
	switch (u->f_70) {
	case 0:
		if (u->flags.c & 2) {
			*(pos14_7f4c00*) (((char *) u) + 0x52) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (((char *) u) + 0x52), 0, 2, 0);
			u->f_84 = cm_SendSetHE(-1, (char *) u);
		}
		break;
	case -2:
	case -1:
		he_FreeAction((char *) u);
		break;
	}
}
