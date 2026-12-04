#include "Develop/DieGildeAddOn/game/spiel.h"



#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned char gm_ActiveTownIndex;

int __cdecl gm_CompareGameTime(pos14_7f4c00*, pos14_7f4c00*);
int __cdecl cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int __cdecl cm_GetCommandStatus(int);
char* __cdecl cm_GetCommandResult(int);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);

void __cdecl d3_BindEntitySceneObject(int, char*, int);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00559a00 */
void __cdecl he_RunAction0x0c(HE_ACTION_RECORD* u)
{
	char* x;

	switch (u->f_70) {
	case 0:
		if (gm_CompareGameTime((pos14_7f4c00*) (((char *) u) + 0x52), &gm_GameTime) > 0) {
			break;
		}
		u->f_c8.s32 = cm_SendSellObjekt(u->f_ac.s32, -1, u->f_b4.s32, 1, gm_ActiveTownIndex, 0);
		(u->f_70)++;
		break;
	case 1:
		if (cm_GetCommandStatus(u->f_c8.s32) == 0) {
			break;
		}
		if (cm_GetCommandStatus(u->f_c8.s32) == 2) {
			goto kill;
		}
		x = cm_GetCommandResult(u->f_c8.s32);
		u->f_b8 = *(int*) (x + 2);
		u->f_c0 = 0x20;
		u->f_c4.s32 = 0;
		gm_AddTime((pos14_7f4c00*) (((char *) u) + 0x52), 0, 1, 0);
		(u->f_70)++;
		break;
	case 2:
		if (gm_CompareGameTime((pos14_7f4c00*) (((char *) u) + 0x52), &gm_GameTime) >= 0) {
			break;
		}
		do {
			gm_ResolveEntityById(0, (void**) (&x), 0, u->f_b8);
			gm_AddTime((pos14_7f4c00*) (((char *) u) + 0x52), 0, 1, 0);
			if (u->f_c4.s32 > u->f_c0) {
				d3_BindEntitySceneObject(*(int*) (x + 0x18), x, 1);
				he_FreeAction((char *) u);
				break;
			}
		} while (gm_CompareGameTime((pos14_7f4c00*) (((char *) u) + 0x52), &gm_GameTime) < 0);
		break;
	case -2:
	case -1:
kill:
		he_FreeAction((char *) u);
		break;
	}
}
