#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;

void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);
int __cdecl cm_SendSetHE(int, char*);

/* ADDRESS: GOLDTL 0x0055ac00 */
/* ADDRESS: GOLDDE 0x00540eb0 */
void __cdecl he_AllocDailyCouncilEvent(HE_ACTION_RECORD* e)
{
	if ((e->flags.c & 4) != 0) {
		return;
	}
	*(pos14_7f4c00*) (((char *) e) + 0x52) = gm_GameTime;
	if (e->f_56.u16 >= 0x11) {
		gm_AddTime((pos14_7f4c00*) (((char *) e) + 0x52), 0x18, 0, 0);
	}
	e->f_56.u16 = 0x11;
	e->f_58 = 0;
	e->f_ac.s32 = 0;
	e->f_b0 = 0x1b;
	e->f_b4.s32 = -1;
	e->f_b8 = -1;
	e->f_84 = cm_SendSetHE(0, (char *) e);
}
