/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
extern void (*he_EventDispatchHandlers[])(unsigned char*);

void he_CancelInvalidBuildingAction(unsigned char*);

/* ADDRESS: GOLDDETL 0x0052d460 */
/* ADDRESS: GOLDDE 0x0053ee40 */
void he_DispatchFlaggedEvents(void)
{
	int i;
	unsigned char* p;

	for (i = 0; i <= he_LastEventSlot && i < 0x400; i++) {
		p = &he_ActionSlots[i].kind;
		if (*p != 0 && (p[0x78] & 0x10) != 0 && *p < 0xa7) {
			he_CancelInvalidBuildingAction(p);
			he_EventDispatchHandlers[*p](p);
		}
	}
}
