/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/control_kinds.h"
/* clang-format on */
void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* The DirectDraw clients keep the pixels in memory instead of a surface. */
/* ADDRESS: GOLD 0x0046c280 */
/* ADDRESS: GOLDDE 0x0046c290 */
int d2_CreateBitmapElement(int x, int y, int w, int h, char* src)
{
	int idx;
	int size;

	idx = d2_AllocGuiElement();
	((D2_GUI_CONTROL*) d2_Controls)[idx].kind = d2_CONTROL_BITMAP_ELEMENT;
	((D2_GUI_CONTROL*) d2_Controls)[idx].x = x;
	((D2_GUI_CONTROL*) d2_Controls)[idx].y = y;
	((D2_GUI_CONTROL*) d2_Controls)[idx].height = h;
	((D2_GUI_CONTROL*) d2_Controls)[idx].width = w;
	((D2_GUI_CONTROL*) d2_Controls)[idx].value_008 = -1;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_top = 0;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_bottom = d2_ScreenHeight;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_left = 0;
	((D2_GUI_CONTROL*) d2_Controls)[idx].clip_right = d2_ViewportWidth;
	size = w * h * 2;
	((D2_GUI_CONTROL*) d2_Controls)[idx].payload.fields.value_08c = (int) m_alloc(size, "d2:raw");
	if (src != 0) {
		memcpy((char*) ((D2_GUI_CONTROL*) d2_Controls)[idx].payload.fields.value_08c, src, size);
	}
	return idx;
}
