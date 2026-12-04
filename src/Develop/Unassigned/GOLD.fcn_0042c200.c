#include "Develop/DieGildeAddOn/game/game_data.h"
int __cdecl msx_FindWaveDriverIndex(char*);

/* ADDRESS: GOLD 0x0042c200 */
int __cdecl fcn_0042c200(char* a1)
{
	int i;
	int j;

	i = msx_FindWaveDriverIndex(a1);
	if (i >= 0 && *(int*) (a1 + 0x14) < *(int*) (a1 + 0x18)) {
		for (j = 0; j < *(int*) (a1 + 0x18); j++) {
			if (msx_SampleHandles[i][j] == 0) {
				return j;
			}
		}
	}
	return -1;
}
