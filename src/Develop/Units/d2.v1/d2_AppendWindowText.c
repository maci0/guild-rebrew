/* clang-format off */
#include <string.h>

#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void ReportMessage(const char* msg);
int d2_MeasureTextWidth(char* s, int font);
void d2_ReorderControlInWindow(int slot, GuiWin* parent);

/* ADDRESS: GOLDDE 0x00473980 */
int d2_AppendWindowText(int x, int y, char* text, int win)
{
	GOLD_GUI_WINDOW* w;
	int id;

	w = &d2_Windows[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportMessage("Too many objects on window!");
		return -1;
	}
	id = d2_AllocGuiElement();
	strcpy(d2_Controls[id].u.text, text);
	if (w->font != 0) {
		d2_Controls[id].font = w->font;
	}
	else {
		d2_Controls[id].font = d2_DefaultFontId;
	}
	d2_Controls[id].kind = 0x46;
	d2_Controls[id].x = w->x + x;
	d2_Controls[id].y = w->y - (short) w->scroll + y;
	d2_Controls[id].w = d2_MeasureTextWidth(text, d2_Controls[id].font) + 0x60;
	d2_Controls[id].f16 = d2_FontHeight;
	d2_Controls[id].f1c = 2;
	d2_Controls[id].parent = (void*) w;
	d2_Controls[id].data = (char*) w;
	d2_Controls[id].f22 = 0;
	d2_Controls[id].f24 = d2_ScreenHeight;
	d2_Controls[id].f1e = 0;
	d2_Controls[id].f20 = d2_ViewportWidth;
	d2_Controls[id].f40 = d2_Controls[w->id].f40;
	d2_ReorderControlInWindow(id, (void*) w);
	w->list[w->count] = id;
	w->count++;
	return id;
}
