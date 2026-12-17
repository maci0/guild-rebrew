/* clang-format off */
#include <string.h>

#include "Develop/Units/d2.v1/d2_win.h"
/* clang-format on */

/* SIZE 0x3cc */

typedef struct {
	int i[0x2f4 / 4];
} d2_AddWindowText_Ent;
/* SIZE 0x2f4 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern Win_1015f40 d2_Windows[0x60];
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char s_67d420[];

/* clang-format off */
#include "Develop/Units/Error/error_message.h"
/* clang-format on */
int d2_MeasureTextWidth(char* s, int font);
void d2_InsertControlAfterWindow(int slot, D2_WIN* parent);

/* ADDRESS: GOLDTL 0x0046fdf0 */
/* ADDRESS: GOLDDETL 0x00463350 */
int d2_AddWindowText(int x, int y, char* text, int win)
{
	D2_WIN* w;
	int id;

	w = &((D2_WIN*) d2_Windows)[win];
	if (w->active == 0) {
		return -1;
	}
	if (w->count >= 0x180) {
		ReportClientMessage(s_67d420);
		return -1;
	}
	id = d2_AllocateElement();
	strcpy(((char*) &((D2_CONTROL_TL*) d2_Controls)[id] + 0x90), text);
	if ((*(int*) &w->pad280[12]) != 0) {
		(*&((D2_CONTROL_TL*) d2_Controls)[id].font) = (*(int*) &w->pad280[12]);
	}
	else {
		(*&((D2_CONTROL_TL*) d2_Controls)[id].font) = d2_DefaultFont;
	}
	(*&((D2_CONTROL_TL*) d2_Controls)[id].kind) = 0x46;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].x) = w->left + x;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].y) = w->top - (*(int*) &w->pad3c[0x21c]) + y;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].width) =
		d2_MeasureTextWidth(text, (*&((D2_CONTROL_TL*) d2_Controls)[id].font)) + 0x60;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].height) = d2_FontHeight;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].mode) = 2;
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].parent) = (int) w;
	(*(int*) &((D2_CONTROL_TL*) d2_Controls)[id].data) = (int) w;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_top) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_bottom) = d2_ScreenHeight;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_left) = 0;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].clip_right) = d2_ViewportWidth;
	(*&((D2_CONTROL_TL*) d2_Controls)[id].value_050) = (*&((D2_CONTROL_TL*) d2_Controls)[w->slot].value_050);
	d2_InsertControlAfterWindow(id, w);
	w->children[w->count] = id;
	w->count++;
	return id;
}
