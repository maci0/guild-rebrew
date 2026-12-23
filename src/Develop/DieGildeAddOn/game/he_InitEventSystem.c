/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_deal.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

extern Rec7dc6e0 he_EntityMarkerSlots[64];

/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */

int he_RegisterHandler(int, void*, void*);

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_NoOp(void);
#define he_RunDummyEvent d2_NoOp
#define he_AllocDummyEvent d2_NoOp
#endif

/* ADDRESS: GOLDDETL 0x0052bae0 */
/* ADDRESS: GOLDDE 0x0053d4b0 */
int he_InitEventSystem(void)
{
	if (he_RegisterHandler(0, (void*) he_AllocNone, (void*) he_RunNone) != 0) {
		return 1;
	}
	if (he_RegisterHandler(1, (void*) he_AllocDummyEvent, (void*) he_RunDummyEvent) != 0) {
		return 1;
	}
	if (he_RegisterEventHandlers() != 0) {
		return 1;
	}
	if (he_RegisterActionHandlers() != 0) {
		return 1;
	}
	if (he_RegisterCoreActionHandlers() != 0) {
		return 1;
	}
	if (he_RegisterFriedhofHandlers() != 0) {
		return 1;
	}
	if (he_RegisterAhmHandlers() != 0) {
		return 1;
	}
	if (he_RegisterAssassinHandlers() != 0) {
		return 1;
	}
	if (he_RegisterZigeunerHandlers() != 0) {
		return 1;
	}
	if (he_RegisterAction0xa2Handler() != 0) {
		return 1;
	}
	memset(he_EventDeals, 0, sizeof(he_EventDeals));
	memset(he_ApEvents, 0, sizeof(he_ApEvents));
	memset(he_EntityMarkerSlots, 0, sizeof(he_EntityMarkerSlots));
	return 0;
}
