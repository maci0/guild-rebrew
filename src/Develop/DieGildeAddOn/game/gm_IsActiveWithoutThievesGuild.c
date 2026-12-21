/* clang-format off */
extern unsigned char* lpGebaeudeINST;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* clang-format on */

/* ADDRESS: GOLD 0x0050ccd0 */
/* ADDRESS: GOLDTL 0x00510170 */
/* ADDRESS: GOLDDETL 0x004fae40 */
/* ADDRESS: GOLDDE 0x0050ccd0 */
int gm_IsActiveWithoutThievesGuild(char* a)
{
	char* p;
	int i;

	if (a[0x1b1] == 0) {
		return 0;
	}
	p = ((char*) lpGebaeudeINST);
	for (i = 0; i < 0x100; i++) {
		if (*p != 0 && ((char) ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) *p].category) == 4 &&
			*(int*) (p + 0x65) == *(int*) (a + 4)) {
			return 0;
		}
		p += 0xa9;
	}
	return 1;
}
