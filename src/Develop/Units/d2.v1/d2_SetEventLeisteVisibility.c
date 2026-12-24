/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int d2_ActionPopupSelectedIndex;

void d2_SetFormVisibility(int, int);

/* ADDRESS: GOLDDETL 0x0052c100 */
/* ADDRESS: GOLDDE 0x0053dad0 */
void d2_SetEventLeisteVisibility(int visible)
{
	if (d2_ActionPopupSelectedIndex != -1) {
		d2_SetFormVisibility(d2_ActionPopupFormId, visible);
	}
}
