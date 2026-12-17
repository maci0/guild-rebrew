/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int g_1015f78[];
extern int d2_LastTextWidth;
extern int d2_LastTextHeight;
extern int d2_LastTextMinX;
extern int d2_LastTextMinY;

void d2_SelectFont(int);
void d2_DrawWordWrappedText(int, int, int, int, int, int, int);
void d2_ClearPaintboxRect(int, int, int, int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
void d2_SetElementFont(int, int);

/* ADDRESS: GOLDDETL 0x005aaef0 */
void d2_ShowCenteredText(int text, int x, int y, int w, int font)
{
	int r;

	d2_SelectFont(font);
	if (g_1015f78[d2_CurrentWindowId * 243] != 0) {
		d2_DrawWordWrappedText(x - w / 2, y, w, 0x140, 0, text, 8);
		d2_ClearPaintboxRect(d2_LastTextMinX, d2_LastTextMinY, d2_LastTextWidth, d2_LastTextHeight);
	}
	r = d2_ShowTxt(x - w / 2, y, (char*) text, d2_CurrentWindowId);
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[r].value_06c)) = 1;
	*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[r].width)) = w;
	d2_SetElementFont(r, font);
}
