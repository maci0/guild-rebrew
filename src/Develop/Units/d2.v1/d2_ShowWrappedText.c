#include "Develop/DieGildeAddOn/game/game_data.h"
extern char g_772514[];


// SIZE 0x2f4
typedef struct {
	char pad0[0x18];
	int f18;
	char pad1[0x54];
	int f70;
	char pad2[0x280];
} Obj;


#include "Develop/Units/d2.v1/d2_gui.h"
void __cdecl d2_SetElementFont(int, int);

/* ADDRESS: GOLDDE 0x005ab020 */
void __cdecl d2_ShowWrappedText(int text, int x, int y, int d, int e)
{
	int idx;

	idx = d2_ShowTxt(x, y, (char*) text, *(int*) &g_772514);
#if defined(REBREW_GOLD)
	*(int*) ((D2_CONTROL_GOLD*)g_00f8f080)[idx].unk_060 = 0;
	((D2_CONTROL_GOLD*)g_00f8f080)[idx].width = d;
#else
	((D2_CONTROL_TL*)d2_Controls)[idx].value_070 = 0;
	((D2_CONTROL_TL*)d2_Controls)[idx].width = d;
#endif
	d2_SetElementFont(idx, e);
}
