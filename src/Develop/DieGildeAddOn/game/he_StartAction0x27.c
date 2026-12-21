/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
void he_FreeAction(char*);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

char* gm_StartFilteredEntitySearch(int, int, int);
void gm_GetBuildingTechEffect(char*, int, int);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x0054b950 */
/* ADDRESS: GOLDDE 0x0055d310 */
void he_StartAction0x27(char* o)
{
	char* e;

	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e != 0) {
		gm_GetBuildingTechEffect(e, 0x10, 1);
		*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
		gm_AddTime((pos14_7f4c00*) (o + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) o)->f_58 = 0;
		return;
	}
	he_FreeAction(o);
}
