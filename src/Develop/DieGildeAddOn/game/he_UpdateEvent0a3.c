#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
unsigned short gm_RandomMod(unsigned short n);
void gm_AddTime(void* clock, int arg2, int arg3, int arg4);
void gm_ModifyHealth(int a, int b);
void io_FormatTextBuffer(int a, int b, ...);
void he_PostEntityMessage(int a, int b, void* buf, int d, int e, void* f);
void he_FreeAction(char* a);

/* ADDRESS: GOLDDETL 0x00563810 */
/* ADDRESS: GOLD 0x005754a0 */
/* ADDRESS: GOLDDE 0x005751e0 */
void he_UpdateEvent0a3(char* a)
{
	ENTITY_SLOT* e;
	int v;
	char buf[0x400];

	e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) a)->owner);
	if (((HE_ACTION_RECORD*) a)->action_state == -1 || ((HE_ACTION_RECORD*) a)->action_state == -2 ||
		((HE_ACTION_RECORD*) a)->action_state > 3 || e == 0) {
		he_FreeAction(a);
		return;
	}
	((HE_ACTION_RECORD*) a)->action_state = ((HE_ACTION_RECORD*) a)->action_state + 1;
	gm_AddTime(a + 0x52, gm_RandomMod(3) + 3, 0, 0);
	if (e->f_194.s32 >= 1) {
		v = ((gm_RandomMod(2) + 1) < e->f_194.s32) ? (gm_RandomMod(2) + 1) : e->f_194.s32;
		gm_ModifyHealth(e->entity_id.s32, -v);
		if (e->entity_state.c == 6 || e->entity_state.c == 7) {
			io_FormatTextBuffer((int) buf, 0x1008, v);
			he_PostEntityMessage(e->entity_id.s32, -1, buf, 0, 0x5fb, 0);
		}
		if (((HE_ACTION_RECORD*) a)->action_state > 3) {
			*(pos14_7f4c00*) (a + 0x52) = gm_GameTime;
		}
	}
}
