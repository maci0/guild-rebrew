/* he_HasZigeunerAction0x9f: return he_StartHandlungSearch(2, 0, 0x9f, 2, *(unsigned short*)a) != 0. */

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x00562720 */
/* ADDRESS: GOLDDE 0x005740f0 */
int he_HasZigeunerAction0x9f(ENTITY_SLOT* entity)
{
	return he_StartHandlungSearch(2, 0, 0x9f, 2, entity->entity_index.u16) != 0;
}
