/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
void he_FreeAction(char*);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

char* he_StartHandlungSearch(int, int, int, ...);
char* he_fn_Handlung(void);
char* gm_LookupEntityRecordById(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x0054c3b0 */
/* ADDRESS: GOLDDE 0x0055dd70 */
void he_StartBefoerdern(char* o)
{
	char* p;
	char* e;

	for (p = he_StartHandlungSearch(1, 0, 0x32); p != 0; p = he_fn_Handlung()) {
		if (p != o && ((HE_ACTION_RECORD*) o)->f_ac.s32 == ((HE_ACTION_RECORD*) p)->f_ac.s32) {
			he_FreeAction(o);
			return;
		}
	}
	((HE_ACTION_RECORD*) o)->f_b0 = -1;
	*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 0, 1);
	e = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e == 0) {
		he_FreeAction(o);
		return;
	}
	if (o[0x78] & 2) {
		cm_RequestChangeBits(((ENTITY_SLOT*) e)->entity_id.s32, 0x1cc, 4, 0x1000000, 0);
	}
}
