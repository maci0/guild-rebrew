#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDE 0x0041f790 */
/* ADDRESS: GOLD 0x004264a0 */
/* ADDRESS: GOLDTL 0x00422910 */
int sb_EnsureSampleMemory(int need)
{
	char* s;

	while (sb_MaxSampleMemory - MemUsed < need) {
		s = sb_FindOldestUnusedSample();
		if (s != 0) {
			if (*(char**) (s + 0x38) == 0) {
				return -1;
			}
			if (s[0x36] == 1) {
				MemUsed += -12 - *(int*) (*(char**) (s + 0x38) + 4);
			}
			else {
				MemUsed += -12 - *(int*) (*(char**) (s + 0x38) + 8);
			}
			m_FreeTracked(*(char**) (s + 0x38));
			*(char**) (s + 0x38) = 0;
		}
		else if (sb_MaxSampleMemory - MemUsed < need) {
			return -1;
		}
	}
	return 0;
}
