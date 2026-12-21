/* clang-format off */
#include "Develop/Units/d2.v1/d2_cannon_state.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char d2_KanoneFireKeyPending;

/* ADDRESS: GOLDDETL 0x0056dc50 */
/* ADDRESS: GOLDDE 0x0057f620 */
int d2_CheckKanoneFireInput(D2_CANNON_STATE* o)
{
	if (o->f_7c == 0 && !(o->f_20 > 0.01f)) {
		if (d2_DialogButtonAction != -1 && d2_CurrentElementId == o->f_b8) {
			d2_KanoneFireKeyPending = 0;
			o->f_78.s32 = o->f_6c.s32;
			o->f_7c = 1;
			return 1;
		}
		if (d2_KanoneFireKeyPending != 0) {
			d2_KanoneFireKeyPending = 0;
			o->f_78.s32 = o->f_6c.s32;
			o->f_7c = 1;
			return 1;
		}
	}
	return 0;
}
