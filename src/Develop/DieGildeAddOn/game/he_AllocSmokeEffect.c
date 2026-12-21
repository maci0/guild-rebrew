#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/special_object_offer.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
void he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupSpecialObject(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x0053e1b0 */
/* ADDRESS: GOLDDE 0x0054fb50 */
void he_AllocSmokeEffect(char* o)
{
	BUILDING_RECORD* e;
	char* t;

	gm_ResolveEntityById((void**) (&e), 0, 0, ((HE_ACTION_RECORD*) o)->f_ac.s32);
	if (e != 0 && e->scene_object.s32 != 0) {
		t = gm_LookupSpecialObject(*(unsigned short*) (o + 0xc2));
		if (t != 0 && ((SPECIAL_OBJECT_OFFER*) t)->f_4 != 0) {
			*(pos14_7f4c00*) (o + 0xb4) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (o + 0xb4), 0, ((SPECIAL_OBJECT_OFFER*) t)->f_4, 0);
			((HE_ACTION_RECORD*) o)->f_b0 = 0;
			((HE_ACTION_RECORD*) o)->action_state = 0;
			return;
		}
	}
	he_FreeAction(o);
}
