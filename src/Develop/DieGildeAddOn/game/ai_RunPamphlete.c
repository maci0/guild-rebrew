/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void cm_RequestChangeBits(int, int, int, int, int);

/* ADDRESS: GOLD 0x0049d270 */
/* ADDRESS: GOLDTL 0x0049ccb0 */
/* ADDRESS: GOLDDETL 0x0048b6f0 */
/* ADDRESS: GOLDDE 0x0049d280 */
int ai_RunPamphlete(char* a, int b, int c)
{
	if (aip_ExecPamphlet(a, b, c) != 0) {
		cm_RequestChangeBits(*(int*) (a + 4), 0x1e8, 4, 0x100, 0);
		return 0x29;
	}
	return 0;
}
