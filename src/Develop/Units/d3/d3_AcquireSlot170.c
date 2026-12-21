/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
typedef Slot170_7731b8 Slot170;
/* SIZE 0x170 */

extern Slot170_7731b8 gm_CannonTowers[8];

/* ADDRESS: GOLDDETL 0x004dcc70 */
/* ADDRESS: GOLDDE 0x004eeaa0 */
int d3_AcquireSlot170(int id)
{
	int free;
	int i;
	int v;

	free = -1;
	if (id != -1) {
		for (i = 0; i < 8; i++) {
			v = gm_CannonTowers[i].id;
			if (v == -1) {
				if (free == -1) {
					free = i;
				}
			}
			else if (v == id) {
				return 1;
			}
		}
		if (free >= -1) {
			gm_CannonTowers[free].id = id;
			return 1;
		}
	}
	return 0;
}
