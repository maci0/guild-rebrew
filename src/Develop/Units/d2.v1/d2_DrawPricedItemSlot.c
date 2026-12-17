#include "Develop/DieGildeAddOn/game/game_data.h"

int d2_AddElementToWindow(int, int, int, int);
float gm_GetSeasonPrice(int id, unsigned char a);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
#include "Develop/Units/d2.v1/d2_gui.h"

/* ADDRESS: GOLDDETL 0x00587f40 */
int d2_DrawPricedItemSlot(int x, int y, int layer, int itemId, int priceMode)
{
	char text[0x40];
	int r;
	int w;
	float f;

	d2_AddElementToWindow(x, y, 0x525, layer);
	r = d2_AddElementToWindow(x + 2, y + 2, itemId + 0xdf, layer);
	d2_AddElementToWindow(x + 3, y + 0x35, 0x746, layer);
	((D2_CONTROL_TL*) (d2_Controls))[r].value_05c = 1;
	f = gm_GetSeasonPrice(itemId, priceMode);
	d2_FormatCurrencyString(f, priceMode, text);
	w = d2_ShowTxt(x + 7, y + 0x3a, text, d2_CurrentWindowId);
	((D2_CONTROL_TL*) (d2_Controls))[w].width = 0x24;
	((D2_CONTROL_TL*) (d2_Controls))[w].font = 0x54;
	((D2_CONTROL_TL*) (d2_Controls))[w].value_070 = 1;
	return r;
}
