/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_TurnBookPagesForward(void);
void d2_TurnBookPagesBack(void);

/* ADDRESS: GOLDDETL 0x0051d510 */
/* ADDRESS: GOLDDE 0x0052f340 */
void d2_HandleBookPageButton(void)
{
	int v;

	v = *(int*) ((char*) &d2_DialogButtonAction);
	if (v == 0x767) {
		d2_TurnBookPagesForward();
	}
	else if (v == 0x768) {
		d2_TurnBookPagesBack();
	}
}
