extern int g_14ce8e8;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern short io_PolledCursorState;
extern short io_PolledCursorY;
extern int g_774a74;
extern int g_774a6c;
extern int g_774a70;
extern int g_774a5c;
extern int g_774a60;
extern int g_774a50;
extern int g_774a44;
extern int g_774a54;
extern int g_774a48;
extern int g_6772c4;
extern int d2_MouseRightBoundary;
extern int d2_MouseBottomBoundary;
extern int g_6b5c80;
extern int d2_MouseTopBoundary;
extern int g_778d24;
extern int g_778d20;
extern int d2_MouseX;
extern int d2_MouseY;
extern int CursorOsBypass;
extern short io_PolledCursorX;
extern short CursorY1;
extern short io_CursorXGold;
extern short io_CursorYGold;

void __cdecl io_SetMouseCursorPos(int x, int y);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define g_14ce8e8 (*(int*) 0x14673a8)
#define io_ActiveCursorX io_CursorXGold
#define io_ActiveCursorY io_CursorYGold
#define io_PolledCursorState io_PolledCursorX
#define io_PolledCursorY CursorY1
#define g_774a74 (*(int*) 0x6f26bc)
#define g_774a6c (*(int*) 0x6f26b4)
#define g_774a70 (*(int*) 0x6f26b8)
#define g_774a5c (*(int*) 0x6f26a4)
#define g_774a60 (*(int*) 0x6f26a8)
#define g_774a50 (*(int*) 0x6f2698)
#define g_774a44 (*(int*) 0x6f268c)
#define g_774a54 (*(int*) 0x6f269c)
#define g_774a48 (*(int*) 0x6f2690)
#define g_6772c4 CursorOsBypass
#define d2_MouseRightBoundary (*(int*) 0x5f3238)
#define d2_MouseBottomBoundary (*(int*) 0x5f323c)
#define g_6b5c80 (*(int*) 0x6310b0)
#define d2_MouseTopBoundary (*(int*) 0x6310b4)
#define g_778d24 (*(int*) 0x6f4ee8)
#define g_778d20 (*(int*) 0x6f4ee4)
#define d2_MouseX (*(short*) 0xf8a674)
#define d2_MouseY (*(short*) 0xf8a676)
#define DRAG_SCROLL_X (*(int*) &((GOLD_GUI_WINDOW*)w)->unk_24c[0x0c])
#define DRAG_SCROLL_Y (((GOLD_GUI_WINDOW*)w)->scroll)
#else
#define DRAG_SCROLL_X (*(int*) (w + 0x268))
#define DRAG_SCROLL_Y (*(int*) (w + 0x258))
#endif

/* ADDRESS: GOLDTL 0x005b0f00 */
/* ADDRESS: GOLDDE 0x00595900 */
/* ADDRESS: GOLD 0x005a7b30 */
int __cdecl d2_UpdateWindowDrag(char* w)
{
	int r;

	r = 0;
	if (g_14ce8e8) {
		int y;
		int x;
		int bp;
		int bx;
		int py;
		int px;

		if (g_774a74 == 0) {
			x = io_ActiveCursorX;
			y = io_ActiveCursorY;
			g_6772c4 = 0;
			g_774a74 = 1;
			g_774a6c = x;
			g_774a70 = y;
			bx = DRAG_SCROLL_X;
			g_774a5c = bx;
			bp = DRAG_SCROLL_Y;
			g_774a50 = d2_MouseRightBoundary;
			g_774a44 = d2_MouseBottomBoundary;
			g_774a54 = g_6b5c80;
			g_774a48 = d2_MouseTopBoundary;
			g_6b5c80 = x - bx;
			g_774a60 = bp;
			d2_MouseRightBoundary = g_778d24 - bx - 0x200 + x;
			d2_MouseTopBoundary = y - bp;
			d2_MouseBottomBoundary = g_778d20 - bp - 0x168 + y;
		} else {
			x = g_774a6c;
			y = g_774a70;
			bx = g_774a5c;
			bp = g_774a60;
		}
		px = io_PolledCursorState - x;
		py = io_PolledCursorY - y;
		px = (float) px;
		py = (float) py;
		if (DRAG_SCROLL_X != bx + px || DRAG_SCROLL_Y != bp + py) {
			r = 1;
		}
		DRAG_SCROLL_X = bx + px;
		DRAG_SCROLL_Y = g_774a60 + py;
	} else if (g_774a74) {
		d2_MouseBottomBoundary = g_774a44;
		g_6b5c80 = g_774a54;
		d2_MouseRightBoundary = g_774a50;
		g_774a6c = 0;
		g_774a70 = 0;
		d2_MouseTopBoundary = g_774a48;
		g_6772c4 = 1;
		io_SetMouseCursorPos(d2_MouseX, d2_MouseY);
		g_774a74 = 0;
	}
	return r;
}
