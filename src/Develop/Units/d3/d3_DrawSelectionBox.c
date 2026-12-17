/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
/* clang-format on */
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;

/* ADDRESS: GOLDDETL 0x0051d480 */
void d3_DrawSelectionBox(void)
{
	if (d3_SelectionBoxActive != 0) {
		dd_BeginLines();
		dd_Line(d3_SelectionBoxStartX, d3_SelectionBoxStartY, d3_SelectionBoxEndX, d3_SelectionBoxStartY, -1);
		dd_Line(d3_SelectionBoxEndX, d3_SelectionBoxStartY, d3_SelectionBoxEndX, d3_SelectionBoxEndY + 1, -1);
		dd_Line(d3_SelectionBoxEndX, d3_SelectionBoxEndY, d3_SelectionBoxStartX, d3_SelectionBoxEndY, -1);
		dd_Line(d3_SelectionBoxStartX, d3_SelectionBoxEndY, d3_SelectionBoxStartX, d3_SelectionBoxStartY, -1);
		dd_EndLines();
	}
}
