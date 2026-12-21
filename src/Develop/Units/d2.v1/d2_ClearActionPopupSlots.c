/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

typedef struct {
	int a;
	int b;
	int c;
} ACTION_POPUP_SLOT_545930;
/* SIZE 0xc */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern D2_ACTION_POPUP_SLOT d2_ActionPopupSlots[16];

void d2_CloseActionPopup(int);
void d2_DestroyForm(int);

/* ADDRESS: GOLDDETL 0x0052bfe0 */
/* ADDRESS: GOLDDE 0x0053d9b0 */
void d2_ClearActionPopupSlots(void)
{
	int i;

	for (i = 0; i < 0x10; i++) {
		if (((ACTION_POPUP_SLOT_545930*) d2_ActionPopupSlots)[i].b != -1) {
			d2_CloseActionPopup(((ACTION_POPUP_SLOT_545930*) d2_ActionPopupSlots)[i].a);
		}
	}
	d2_DestroyForm(d2_ActionPopupFormId);
}
