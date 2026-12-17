/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
int d2_ReturnEmptyLawTargetSelection(char* s);
int d2_RunLawTargetSelectDialog(char* s, int a2, int a3, int a4);
#if defined(REBREW_GOLD)
#endif

/* ADDRESS: GOLDTL 0x005d0460 */
/* ADDRESS: GOLDDETL 0x005b1e70 */
int d2_DispatchLawTargetDialog(char* s, int a2, int a3, int a4)
{
	char* p;
	int r;

	if (s == 0) {
		return 0;
	}
	r = gm_GetBuildingCategorySlot((unsigned char) *s, (int*) &p);
	if (r != 0) {
#if defined(REBREW_GOLD)
		/* The native zero-return helper receives an ignored stack argument. */
		return ((int (*)(char*)) am_RunBuergermeisterUpgrade)(p);
#else
		return d2_ReturnEmptyLawTargetSelection(p);
#endif
	}
	return d2_RunLawTargetSelectDialog(s, a2, a3, a4);
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL) && !defined(REBREW_SERVER)
/* ADDRESS: GOLDTL 0x005d04b0 */
void d2_IgnoreLawTargetEvent(void)
{
}
#endif
