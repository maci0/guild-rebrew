/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

void d3snd_PlayObjectClickSound(ENTITY_RECORD*);

/* ADDRESS: GOLD 0x004c2ce0 */
/* ADDRESS: GOLDTL 0x004c35b0 */
/* ADDRESS: GOLDDETL 0x004b1060 */
/* ADDRESS: GOLDDE 0x004c2ce0 */
void d3snd_PlaySelectedObjectClickSound(void)
{
	int i;

	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].selected != 0) {
			d3snd_PlayObjectClickSound(((ENTITY_RECORD*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]));
			return;
		}
	}
}
