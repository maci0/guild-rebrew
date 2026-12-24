#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern void (*he_EventDispatchHandlers[])(unsigned char*);

#include "Develop/DieGildeAddOn/game/he_action.h"

void he_CreateEventGfxInfo(HE_ACTION*);
int gm_CompareGameTime(char* first_time, char* second_time);
void he_CancelInvalidBuildingAction(HE_ACTION*);

/* ADDRESS: GOLDDETL 0x0052d390 */
/* ADDRESS: GOLDDE 0x0053ed70 */
void he_RunDueActions(void)
{
	int i;

	d3_PruneEventGfxSlots();
	for (i = 0; i <= he_LastEventSlot && i < 1024; i++) {
		if (he_ActionSlots[i].kind != 0 && (he_ActionSlots[i].flags & 0x18) == 0) {
			he_CreateEventGfxInfo(&he_ActionSlots[i]);
			if (gm_CompareGameTime(((char*) &gm_GameTime), he_ActionSlots[i].due_time) > 0 &&
				he_ActionSlots[i].kind < 0xa7) {
				he_CancelInvalidBuildingAction(&he_ActionSlots[i]);
				he_EventDispatchHandlers[he_ActionSlots[i].kind](&he_ActionSlots[i].kind);
			}
		}
	}
}
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
#endif
