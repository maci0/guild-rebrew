#include "Develop/DieGildeAddOn/game/he_action_record.h"
void he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

unsigned short* gm_LookupEntityRecordById(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x005463b0 */
/* ADDRESS: GOLDDE 0x00557d70 */
void he_StartKraeuter(char* o)
{
	int any;
	int i;
	unsigned short* e;

	any = 0;
	for (i = 0; i < ((HE_ACTION_RECORD*) o)->f_ac.u8[0]; i++) {
		e = gm_LookupEntityRecordById(((int*) (o + 0x8c))[i]);
		if (e != 0) {
			any |= 1;
			((void (*)(int, int, int, char*)) he_AssignActionSlot)(0, 0, *e, o);
		}
	}
	if (any == 0) {
		he_FreeAction(o);
		return;
	}
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	((HE_ACTION_RECORD*) o)->action_state = 1;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
}
