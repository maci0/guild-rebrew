/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void ch_ValidateQueueTable(void)
{
	int o;
	char* base;

	base = ch_ActionQueuePool;
	for (o = 0; o < 0xc5440; o += 0x194) {
		if (*(unsigned char*) (base + o + 9) != 0) {
			ch_ValidateActorPtrs(*(int*) (base + o + 0x14));
			base = ch_ActionQueuePool;
		}
	}
}
