#include "Develop/DieGildeAddOn/game/game_data.h"
extern int* g_6b7ed0[16];


/* ADDRESS: GOLD 0x0042c340 */
int __cdecl fcn_0042c340(int id)
{
	int i;
	int j;

	for (i = 0; i < 16; i++) {
		if (g_6b7ed0[i] != 0) {
			for (j = 0; j < g_6b7ed0[i][6]; j++) {
				if (msx_StreamHandles[i][j] == id) {
					return i;
				}
			}
		}
	}
	return -1;
}
