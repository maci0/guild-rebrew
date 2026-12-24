#ifdef REBREW_GOLD
typedef struct {
	char pad_000[0x14];
	short width;
	char pad_016[0x46];
	int value_5c;
	char pad_060[0x28c];
} D2_CONTROL_T;

extern int d2_CurrentWindowId;
extern int g_6ed968;
extern int g_6ed96c;
extern int g_6ed970;
extern int g_6ed974;
extern int g_f8f148[];
extern char* d2_Controls;

void d2_SelectFont(int font);
void d2_DrawWordWrappedText(int x, int y, int w, int h, int zero, int text, int flags);
void d2_ClearPaintboxRect(int x, int y, int width, int height);
int d2_ShowTxt(int x, int y, char* text, int window);
void d2_SetElementFont(int elem, int font);

/* ADDRESS: GOLD 0x005bd210 */
/* ADDRESS: GOLDDE 0x005bd0c0 */
void d2_ShowCenteredText(int text, int x, int y, int w, int font)
{
	int r;

	d2_SelectFont(font);
	if (g_f8f148[d2_CurrentWindowId * 241] != 0) {
		d2_DrawWordWrappedText(x - w / 2, y, w, 0x140, 0, text, 8);
		d2_ClearPaintboxRect(g_6ed970, g_6ed974, g_6ed968, g_6ed96c);
	}
	r = d2_ShowTxt(x - w / 2, y, (char*) text, d2_CurrentWindowId);
	((D2_CONTROL_T*) d2_Controls)[r].value_5c = 1;
	((D2_CONTROL_T*) d2_Controls)[r].width = (short) w;
	d2_SetElementFont(r, font);
}
#else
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
#endif
