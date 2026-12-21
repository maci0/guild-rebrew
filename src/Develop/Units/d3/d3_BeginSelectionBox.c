/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#define MAX_(a, b) ((a) > (b) ? (a) : (b))
#define MIN_(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDDETL 0x0051ce10 */
/* ADDRESS: GOLDDE 0x0052ee50 */
void d3_BeginSelectionBox(void)
{
	int a;
	int b;

	a = MIN_(MAX_(d3_ViewportLeft, io_ActiveCursorX), d3_ViewportRight - 1);
	b = MIN_(MAX_(d3_ViewportTop, io_ActiveCursorY), d3_ViewportBottom - 1);
	d3_SelectionBoxStartX = a;
	d3_SelectionBoxEndX = a;
	d3_SelectionBoxActive = 1;
	d3_SelectionBoxStartY = b;
	d3_SelectionBoxEndY = b;
}
