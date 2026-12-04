#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern int g_6b7d70;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDDE 0x0041f790 */
int __cdecl sb_EnsureSampleMemory(int need)
{
	char* s;

	while (g_6b7d70 - MemUsed < need) {
		s = sb_FindOldestUnusedSample();
		if (s != 0) {
			if (*(char**) (s + 0x38) == 0) {
				return -1;
			}
			if (s[0x36] == 1) {
				MemUsed += -12 - *(int*) (*(char**) (s + 0x38) + 4);
			} else {
				MemUsed += -12 - *(int*) (*(char**) (s + 0x38) + 8);
			}
			m_FreeTracked(*(char**) (s + 0x38));
			*(char**) (s + 0x38) = 0;
		} else if (g_6b7d70 - MemUsed < need) {
			return -1;
		}
	}
	return 0;
}
