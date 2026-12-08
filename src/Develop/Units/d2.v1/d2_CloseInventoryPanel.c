#include "Develop/client_types.h"
extern char d2_InventoryPanelWindowId[];

/* d2_CloseInventoryPanel -- ResetDisplayCounters(); d2_CloseWindow([0x6abb00]); [0x6abb00]=-1. */


int d2_CloseWindow(int);

/* ADDRESS: GOLDDE 0x005a8440 */
void d2_CloseInventoryPanel(void)
{
	ResetDisplayCounters();
	d2_CloseWindow(*(int*) &d2_InventoryPanelWindowId);
	*(int*) &d2_InventoryPanelWindowId = 0xffffffff;
}
