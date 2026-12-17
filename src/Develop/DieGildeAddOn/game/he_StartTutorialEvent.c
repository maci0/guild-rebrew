#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
struct unit;
void he_FreeAction(struct unit*);

/* ADDRESS: GOLD 0x00552de0 */
/* ADDRESS: GOLDTL 0x0055af10 */
/* ADDRESS: GOLDDETL 0x005411c0 */
void he_StartTutorialEvent(char* o)
{
	if (d2_BindTutorialAction((int) o) != 0) {
		he_FreeAction((struct unit*) o);
	}
	else {
		((HE_ACTION_RECORD*) o)->action_state = 0;
	}
}
