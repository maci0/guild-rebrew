#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_InventoryPanelWindowId;
extern int* d2_InventoryPanelEntity;
extern unsigned char g_slot_table[];
extern char* d2_CurrentWindow;
extern short g_f8f39c[];
extern int g_6f3844;
extern int g_6f3874;

int d2_CreateChildWindow(short x, short y, short width, short height, unsigned int flags, int parent);
int d2_AddElementToWindow(short x, short y, int image, int window);
void io_AppendText(int text);
/* ADDRESS: GOLD 0x005ba310 */
/* ADDRESS: GOLDDE 0x005ba1c0 */
void d2_OpenEntityQuickSlots(int parent, short x, short y, unsigned int index, int text)
{
	int* p;

	if (d2_InventoryPanelWindowId == -1) {
		p = &g_6f3844;
		do {
			p[-1] = -1;
			p[0] = 0;
			p += 2;
		} while ((int) p < (int) &g_6f3874);

		d2_InventoryPanelEntity = (int*) &g_slot_table[(index & 0xffff) * 135 * 4];
		d2_InventoryPanelWindowId = d2_CreateChildWindow(x, y, 0xcd, 0xc4, 0x10, parent);
		d2_AddElementToWindow(0, 0, 0x587, d2_InventoryPanelWindowId);
		d2_CreateChildWindow(0, 0x2c, *(short*) (d2_CurrentWindow + 8), 0x1e, 0x110, d2_CurrentWindowId);
		g_f8f39c[d2_CurrentWindowId * 482] = 0x54;
		io_AppendText(text);
	}
}
