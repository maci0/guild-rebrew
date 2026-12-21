#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#ifndef REBREW_GOLD
#endif

int d2_AddWindowTextButton(char* offsetX, int offsetY, int resourceId, int text, int windowId);
void d2_SetElementFont(int, int);

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"
#else
#include "Develop/Units/d2.v1/d2_gui.h"
#endif

/* ADDRESS: GOLD 0x00528840 */
/* ADDRESS: GOLDDETL 0x00516870 */
/* ADDRESS: GOLDDE 0x00528800 */
int d2_CreateWindowTextButton(int a, int b, int c)
{
	int h;

	h = d2_AddWindowTextButton((char*) a + 3, b, 0xc5, c, d2_CurrentWindowId);
	d2_SetElementFont(h, 0x54);
#ifdef REBREW_GOLD
	*(int*) ((char*) &d2_Controls[h] + 0x5c) = 1;
#else
	((D2_CONTROL_TL*) (d2_Controls))[h].value_06c = 1;
#endif
	d2_SetElementWidth(h, 0x60);
	return h;
}
