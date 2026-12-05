#include "Develop/Units/d3/d3_object.h"
extern short io_ActiveCursorX;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_SelectionBoxStartX;
extern int d3_SelectionBoxStartY;
extern int d3_SelectionBoxEndX;
extern int d3_SelectionBoxEndY;


#define MAX_(a, b) ((a) > (b) ? (a) : (b))
#define MIN_(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDDE 0x0051ce10 */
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
