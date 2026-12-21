#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern int gm_AllEntitiesControllable;

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

unsigned short gm_RandomMod(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
int cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x00562750 */
/* ADDRESS: GOLDDE 0x00574120 */
void he_InitEvent0a0(char* o)
{
	if (o[0x78] & 4) {
		return;
	}
	*(pos14_7f4c00*) (o + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	if (gm_AllEntitiesControllable != 0) {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 1, 0, 0);
	}
	else {
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) o)->f_56.s16 = gm_RandomMod(2) + 0x13;
	}
	((HE_ACTION_RECORD*) o)->f_58 = 0;
	((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
}
