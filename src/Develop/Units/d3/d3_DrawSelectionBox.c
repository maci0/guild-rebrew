#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"
#include "Develop/Units/dd_vesa/dd_vesa.h"
extern int g_7e4304;
extern int g_7e4308;
extern int g_7e430c;
extern int g_7e4310;


/* ADDRESS: GOLDDE 0x0051d480 */
void __cdecl d3_DrawSelectionBox(void)
{
	if (d3_SelectionBoxActive != 0) {
		dd_BeginLines();
		dd_Line(g_7e4304, g_7e4308, g_7e430c, g_7e4308, -1);
		dd_Line(g_7e430c, g_7e4308, g_7e430c, g_7e4310 + 1, -1);
		dd_Line(g_7e430c, g_7e4310, g_7e4304, g_7e4310, -1);
		dd_Line(g_7e4304, g_7e4310, g_7e4304, g_7e4308, -1);
		dd_EndLines();
	}
}
