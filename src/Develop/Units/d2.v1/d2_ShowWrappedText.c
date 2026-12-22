/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x2f4 */
typedef struct {
	char pad0[0x18];
	int f18;
	char pad1[0x54];
	int f70;
	char pad2[0x280];
} Obj;

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_SetElementFont(int, int);

/* ADDRESS: GOLDDETL 0x005ab020 */
/* ADDRESS: GOLD 0x005bd340 */
/* ADDRESS: GOLDDE 0x005bd1f0 */
void d2_ShowWrappedText(int text, int x, int y, int d, int e)
{
	int idx;

	idx = d2_ShowTxt(x, y, (char*) text, *(int*) &d2_CurrentWindowId);
#if defined(REBREW_GOLD)
	*(int*) ((D2_CONTROL_GOLD*) d2_Controls)[idx].unk_060 = 0;
	((D2_CONTROL_GOLD*) d2_Controls)[idx].width = d;
#else
	((D2_CONTROL_TL*) d2_Controls)[idx].value_070 = 0;
	((D2_CONTROL_TL*) d2_Controls)[idx].width = d;
#endif
	d2_SetElementFont(idx, e);
}
