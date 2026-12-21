#include "Develop/DieGildeAddOn/game/he_action_record.h"
void he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

char* gm_StartFilteredEntitySearch(int, int, int);
int cm_SendSetHE(int, char*);
typedef struct Bld57aa Bld57aa;
void he_ApplyBuildingAura(Bld57aa*, int, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00560bb0 */
/* ADDRESS: GOLDDE 0x005725b0 */
void he_RunAction0x90(char* o)
{
	pos14_7f4c00* p;
	char* e;

	if (((HE_ACTION_RECORD*) o)->action_state == -2 || ((HE_ACTION_RECORD*) o)->action_state == -1) {
		he_FreeAction(o);
	}
	if (o[0x78] & 4) {
		return;
	}
	p = (pos14_7f4c00*) (o + 0x52);
	*p = gm_GameTime;
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e == 0) {
		cm_SendSetHE(-1, o);
		return;
	}
	if (((HE_ACTION_RECORD*) o)->action_state != 0) {
		return;
	}
	if (((HE_ACTION_RECORD*) o)->f_b8 < 4) {
		he_ApplyBuildingAura(
			(Bld57aa*) e,
			((HE_ACTION_RECORD*) o)->f_b0,
			((HE_ACTION_RECORD*) o)->f_b4.s32,
			((HE_ACTION_RECORD*) o)->f_b8
		);
		gm_AddTime(p, 0, 0x1e, 0);
		(((HE_ACTION_RECORD*) o)->f_b8)++;
		cm_SendSetHE(0, o);
	}
	else {
		((HE_ACTION_RECORD*) o)->action_state = -1;
		gm_AddTime(p, 0x16, 0, 0);
		cm_SendSetHE(-1, o);
	}
}
