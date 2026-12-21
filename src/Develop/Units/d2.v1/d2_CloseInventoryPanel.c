/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern int d2_InventoryPanelWindowId;

/* d2_CloseInventoryPanel -- ResetDisplayCounters(); d2_CloseWindow([0x6abb00]); [0x6abb00]=-1. */

int d2_CloseWindow(int);

/* ADDRESS: GOLDDETL 0x005a8440 */
/* ADDRESS: GOLDDE 0x005ba600 */
void d2_CloseInventoryPanel(void)
{
	ResetDisplayCounters();
	d2_CloseWindow(d2_InventoryPanelWindowId);
	d2_InventoryPanelWindowId = 0xffffffff;
}
