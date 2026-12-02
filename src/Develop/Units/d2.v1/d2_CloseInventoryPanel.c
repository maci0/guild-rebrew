#include "Develop/client_types.h"
extern char d2_InventoryPanelWindowId[];

// fcn_005ba750 — ResetDisplayCounters(); d2_CloseWindow([0x6abb00]); [0x6abb00]=-1.


int __cdecl d2_CloseWindow(int);

/* ADDRESS: GOLDDE 0x005a8440 */
void __cdecl d2_CloseInventoryPanel(void)
{
	ResetDisplayCounters();
	d2_CloseWindow(*(int*) &d2_InventoryPanelWindowId);
	*(int*) &d2_InventoryPanelWindowId = 0xffffffff;
}
