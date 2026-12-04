


// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"







#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

extern char g_6a7e18[];

HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, ...);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
void __cdecl io_FormatTextBuffer(char*, int, ...);
int __cdecl he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
int __cdecl cm_SendSetHE(int, char*);
void __cdecl he_FreeAction(char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendAllocCharacter(int, int, int, int, int, int, char*);

/* ADDRESS: GOLDDE 0x0055ca70 */
void __cdecl he_StartAssassinAction(HE_ACTION_RECORD* u)
{
	char text[0x400];
	HE_ACTION_RECORD* o;

	if (u->flags.c & 4) {
		return;
	}
	for (o = he_StartHandlungSearch(1, 0, 0x99); o != 0; o = he_fn_Handlung()) {
		if (o != u && o->house == u->house) {
			io_FormatTextBuffer(text, 0x3ff7, u->house);
			he_PostEntityMessage((&((ENTITY_RECORD_VIEW *)gm_EntitySlotTable)[u->house])->entity_id, -1, text, 0, 0x5fa, 0);
			u->f_84 = cm_SendSetHE(-1, (char *) u);
			he_FreeAction((char *) u);
			return;
		}
	}
	*(pos14_7f4c00*) (((char *) u) + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (((char *) u) + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (((char *) u) + 0x52), 0, 1, 0);
	u->f_cc.s32 = cm_SendAllocCharacter(0xd, u->f_b0, -1, 0x2d, 0, 0, g_6a7e18);
	u->f_84 = cm_SendSetHE(0, (char *) u);
}
