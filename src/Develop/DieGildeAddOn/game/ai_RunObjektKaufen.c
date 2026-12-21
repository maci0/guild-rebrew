/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

float gm_GetSeasonPrice(int id, unsigned char a);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);

/* ADDRESS: GOLD 0x0049c870 */
/* ADDRESS: GOLDTL 0x0049c2b0 */
/* ADDRESS: GOLDDETL 0x0048acf0 */
/* ADDRESS: GOLDDE 0x0049c880 */
int ai_RunObjektKaufen(int* a, char* e, int* b)
{
	int n;

	if (*e != 2) {
		return 0;
	}
	n = gm_GetSeasonPrice(*(int*) (e + 4), (*(char*) &gm_ActiveTownIndex));
	cm_SendSellObjekt(a[1], b[1], *(int*) (e + 4), *(int*) (e + 8), (*(char*) &gm_ActiveTownIndex), n);
	return 0xc;
}
