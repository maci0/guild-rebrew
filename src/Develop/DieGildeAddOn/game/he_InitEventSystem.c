#include "Develop/DieGildeAddOn/game/event_deal.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

extern Rec7dc6e0 he_EntityMarkerSlots[64];


#include <string.h>
#include "Develop/DieGildeAddOn/game/he_action.h"

int __cdecl he_RegisterHandler(int, void*, void*);

/* ADDRESS: GOLDDE 0x0052bae0 */
int __cdecl he_InitEventSystem(void)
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
