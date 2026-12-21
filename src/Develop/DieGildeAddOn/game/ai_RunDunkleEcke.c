#include "Develop/DieGildeAddOn/game/game_data.h"
void cm_RequestChangeBits(int id, int offset, int size, int setMask, int clearMask);

/* ADDRESS: GOLD 0x0049ee20 */
/* ADDRESS: GOLDTL 0x0049e860 */
/* ADDRESS: GOLDDETL 0x0048d290 */
/* ADDRESS: GOLDDE 0x0049ee20 */
int ai_RunDunkleEcke(char* e, char* a, char* b)
{
	if (a[0] == 4 && b[0] == 1) {
		if (ai_DispatchDunkleEcke(e, a, b)) {
			return 0x32;
		}
	}
	else if (a[0] == 0x13 && b[0] == 4) {
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x2000000, 0);
		if (ai_RequestBuyGood(e, a, b)) {
			return 0x32;
		}
	}
	else if (a[0] == 0) {
		cm_RequestChangeBits(*(int*) (e + 4), 0x1cc, 4, 0x2000000, 0);
		return 0x32;
	}
	return 0;
}
