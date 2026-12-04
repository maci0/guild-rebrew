#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_EntityIdField[];
extern char gm_EntityIdField[];

/* ADDRESS: GOLD 0x005414b0 */
/* ADDRESS: GOLDTL 0x00549330 */
/* ADDRESS: GOLDDE 0x0052f870 */
void __cdecl he_SetActionSubject(HE_ACTION_RECORD* p, int slotId)
{
	p->house = slotId;
	if (slotId != 0xffff) {
		p->owner = *(int*) (gm_EntityIdField + slotId * 540);
		return;
	}
	p->owner = -1;
}
