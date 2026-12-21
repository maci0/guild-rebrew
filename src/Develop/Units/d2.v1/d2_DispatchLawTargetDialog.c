/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int d2_RunLawTargetSelectDialog(char* s, int a2, int a3, int a4);

/* Sibling arm of d2_RunLawTargetSelectDialog with the same signature. MSVC
 * tail-jumps to it from d2_DispatchLawTargetDialog only when it is defined
 * earlier in this file. GOLD and GOLDDETL fold it into another zero-return
 * body (GOLD 0x49dee0, GOLDDETL 0x402da0). */
/* ADDRESS: GOLDTL 0x005cff10 */
int d2_ReturnEmptyLawTargetSelection(char* s, int a2, int a3, int a4)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x005d0460 */
/* ADDRESS: GOLDDETL 0x005b1e70 */
/* ADDRESS: GOLDDE 0x005c4100 */
int d2_DispatchLawTargetDialog(char* s, int a2, int a3, int a4)
{
	char* p;
	int r;

	if (s == 0) {
		return 0;
	}
	r = gm_GetBuildingCategorySlot((unsigned char) *s, (int*) &p);
	if (r != 0) {
		return d2_ReturnEmptyLawTargetSelection(p, a2, a3, a4);
	}
	return d2_RunLawTargetSelectDialog(s, a2, a3, a4);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL) && !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x005d04b0 */
void d2_IgnoreLawTargetEvent(void)
{
}
#endif
