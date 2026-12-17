/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0xc */
struct slot {
	void* obj;
	int ctl;
	int dlg;
};

/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

extern unsigned char* he_ActiveActions[];
/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

extern int he_MaxActiveEventIndex;
extern int he_ActiveActionCount;

void d2_CloseActionPopup(HE_ACTION*);

/* ADDRESS: GOLDDETL 0x0052c810 */
void he_FreeAction(HE_ACTION* u)
{
	int i;
	int n;

	if (u == 0) {
		return;
	}
	if (u->data != 0) {
		m_FreeTracked(u->data);
		u->data = 0;
	}
	if (u->flags & 8) {
		for (i = 0; i < 256; i++) {
			if (((HE_ACTION**) he_ActiveActions)[i] == u) {
				break;
			}
		}
		if (((HE_ACTION**) he_ActiveActions)[i] != u) {
			return;
		}
		if (((HE_ACTION**) he_ActiveActions)[i]->slot != 0 &&
			((struct slot*) ((HE_ACTION**) he_ActiveActions)[i]->slot)->dlg != -1) {
			d2_CloseActionPopup(((HE_ACTION**) he_ActiveActions)[i]);
		}
		((HE_ACTION**) he_ActiveActions)[i] = 0;
		if (i == he_MaxActiveEventIndex) {
			for (n = he_MaxActiveEventIndex; n >= 0; n--) {
				if (((HE_ACTION**) he_ActiveActions)[n] != 0) {
					break;
				}
			}
			he_MaxActiveEventIndex = n < 0 ? 0 : n;
		}
	}
	he_ActiveActionCount--;
	memset(u, 0, sizeof(HE_ACTION));
	if (u == &he_ActionSlots[he_LastEventSlot]) {
		for (n = he_LastEventSlot; n >= 0; n--) {
			if (he_ActionSlots[n].kind != 0) {
				break;
			}
		}
		he_LastEventSlot = n < 0 ? 0 : n;
	}
}
