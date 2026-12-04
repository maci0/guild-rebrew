#include "Develop/client_types.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"

void* he_StartHandlungSearch(int a1, int a2, int a3, int a4, int a5);
void* he_fn_Handlung(void);
void he_FreeAction(char* obj);
void gm_AddTime(void* clock, int arg2, int arg3, int arg4);

/* ADDRESS: GOLDTL 0x00551c20 */
void he_AllocTalentBoost(char* obj)
{
	char* otherAction;
	unsigned int idx;
	unsigned char type;
	unsigned char shade;
	unsigned char tilt;
	int t;

	idx = ((HE_ACTION_RECORD*) obj)->house;
	type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
	shade = *(unsigned char*) (type + idx * 0x21c + 0x7f4d20);
	if (*(float*) 0x66413c <= (float) shade) {
		he_FreeAction((char *) obj);
		return;
	}
	{
		otherAction = he_StartHandlungSearch(2, 2, idx, 0, 0x60);
		while (otherAction != 0) {
			if (otherAction != obj) {
				he_FreeAction((char *) obj);
				return;
			}
			otherAction = he_fn_Handlung();
		}
		idx = ((HE_ACTION_RECORD*) obj)->house;
		type = ((HE_ACTION_RECORD*) obj)->f_ac.u8[2];
		shade = *(unsigned char*) (type + idx * 0x21c + 0x7f4d20);
		t = ((float) shade * *(float*) 0x664168 + flt_1_0);
		tilt = t;
		tilt = (tilt + 2);
		tilt = (tilt * 2);
		((HE_ACTION_RECORD*) obj)->f_ac.u8[0] = 0x15;
		((HE_ACTION_RECORD*) obj)->f_70 = 0;
		((HE_ACTION_RECORD*) obj)->f_ac.u8[1] = tilt;
		*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
		if (gm_AllEntitiesControllable != 0) {
			gm_AddTime(((char *) obj) + 0x52, 0, 0, 1);
		} else {
			gm_AddTime(((char *) obj) + 0x52, 5, 0, 0);
		}
		*(pos14_7f4c00*) (((char *) obj) + 0x44) = gm_GameTime;
	}
}
