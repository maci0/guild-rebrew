#include "Develop/DieGildeAddOn/game/game_data.h"
#ifndef REBREW_GOLD
extern char* d2_Controls;
#endif

int d2_AddElementToWindow(int, int, int, int);
float gm_GetSeasonPrice(int, int);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
#include "Develop/Units/d2.v1/d2_gui.h"

int d2_AddTradeGoodPriceTile(int x, int y, int layer, int a4, int a5)
{
	char text[0x40];
	int r;
	int w;
	float f;

	d2_AddElementToWindow(x, y, 0x525, layer);
	r = d2_AddElementToWindow(x + 2, y + 2, a4 + 0xdf, layer);
	d2_AddElementToWindow(x + 3, y + 0x35, 0x746, layer);
	*(int*) ((char*) d2_Controls + r * 748 + 0x4c) = 1;
	f = gm_GetSeasonPrice(a4, a5);
	d2_FormatCurrencyString(f, a5, text);
	w = d2_ShowTxt(x + 7, y + 0x3a, text, d2_CurrentWindowId);
	*(short*) ((char*) d2_Controls + w * 748 + 0x14) = 0x24;
	*(short*) ((char*) d2_Controls + w * 748 + 0x74) = 0x54;
	*(int*) ((char*) d2_Controls + w * 748 + 0x60) = 1;
	return r;
}
