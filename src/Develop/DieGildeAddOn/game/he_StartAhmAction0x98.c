#include "Develop/DieGildeAddOn/game/he_action_record.h"
unsigned short gm_RandomMod(int);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x0055c330 */
/* ADDRESS: GOLDDE 0x0056dd20 */
void he_StartAhmAction0x98(char* o)
{
	pos14_7f4c00* p;

	if (o[0x78] & 4) {
		return;
	}
	p = (pos14_7f4c00*) (o + 0x52);
	*p = gm_GameTime;
	if (((HE_ACTION_RECORD*) o)->f_56.u16 > 0x13) {
		((pos14_7f4c00*) (o + 0x52))->a++;
		((HE_ACTION_RECORD*) o)->f_56.s16 = 0xd;
	}
	else if (((HE_ACTION_RECORD*) o)->f_56.u16 < 9) {
		((HE_ACTION_RECORD*) o)->f_56.s16 = gm_RandomMod(8) + 9;
	}
	((HE_ACTION_RECORD*) o)->f_ac.s32 = 0;
	((HE_ACTION_RECORD*) o)->f_b0 = -1;
	((HE_ACTION_RECORD*) o)->f_b4.s32 = -1;
	((HE_ACTION_RECORD*) o)->pending_command_id = cm_SendSetHE(0, o);
}
