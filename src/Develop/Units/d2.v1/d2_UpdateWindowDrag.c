#include "Develop/Units/d2.v1/d2_gui.h"
extern int io_MiddleButtonHeld;
extern short io_ActiveCursorX;
extern short io_ActiveCursorY;
extern short io_PolledCursorState;
extern short io_PolledCursorY;
extern int d2_WindowDragActive;
extern int d2_WindowDragStartMouseX;
extern int d2_WindowDragStartMouseY;
extern int d2_WindowDragAnchorBx;
extern int d2_WindowDragAnchorBp;
extern int d2_WindowDragSavedRightBound;
extern int d2_WindowDragSavedBottomBound;
extern int d2_WindowDragSavedLeftBound;
extern int d2_WindowDragSavedTopBound;
extern int CursorOsBypass;
extern int d2_MouseRightBoundary;
extern int d2_MouseBottomBoundary;
extern int io_MouseLeftBound;
extern int d2_MouseTopBoundary;
extern int d2_CityMapWidth;
extern int d2_CityMapHeight;
extern int d2_MouseX;
extern int d2_MouseY;

void __cdecl io_SetMouseCursorPos(int x, int y);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define io_MiddleButtonHeld (*(int*) 0x14673a8)
#define io_ActiveCursorX io_CursorXGold
#define io_ActiveCursorY io_CursorYGold
#define io_PolledCursorState io_PolledCursorX
#define io_PolledCursorY CursorY1
#define d2_WindowDragActive (*(int*) 0x6f26bc)
#define d2_WindowDragStartMouseX (*(int*) 0x6f26b4)
#define d2_WindowDragStartMouseY (*(int*) 0x6f26b8)
#define d2_WindowDragAnchorBx (*(int*) 0x6f26a4)
#define d2_WindowDragAnchorBp (*(int*) 0x6f26a8)
#define d2_WindowDragSavedRightBound (*(int*) 0x6f2698)
#define d2_WindowDragSavedBottomBound (*(int*) 0x6f268c)
#define d2_WindowDragSavedLeftBound (*(int*) 0x6f269c)
#define d2_WindowDragSavedTopBound (*(int*) 0x6f2690)
#define d2_MouseRightBoundary (*(int*) 0x5f3238)
#define d2_MouseBottomBoundary (*(int*) 0x5f323c)
#define io_MouseLeftBound (*(int*) 0x6310b0)
#define d2_MouseTopBoundary (*(int*) 0x6310b4)
#define d2_CityMapWidth (*(int*) 0x6f4ee8)
#define d2_CityMapHeight (*(int*) 0x6f4ee4)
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
	if (io_MiddleButtonHeld) {
		int y;
		int x;
		int bp;
		int bx;
		int py;
		int px;

		if (d2_WindowDragActive == 0) {
			x = io_ActiveCursorX;
			y = io_ActiveCursorY;
			CursorOsBypass = 0;
			d2_WindowDragActive = 1;
			d2_WindowDragStartMouseX = x;
			d2_WindowDragStartMouseY = y;
			bx = DRAG_SCROLL_X;
			d2_WindowDragAnchorBx = bx;
			bp = DRAG_SCROLL_Y;
			d2_WindowDragSavedRightBound = d2_MouseRightBoundary;
			d2_WindowDragSavedBottomBound = d2_MouseBottomBoundary;
			d2_WindowDragSavedLeftBound = io_MouseLeftBound;
			d2_WindowDragSavedTopBound = d2_MouseTopBoundary;
			io_MouseLeftBound = x - bx;
			d2_WindowDragAnchorBp = bp;
			d2_MouseRightBoundary = d2_CityMapWidth - bx - 0x200 + x;
			d2_MouseTopBoundary = y - bp;
			d2_MouseBottomBoundary = d2_CityMapHeight - bp - 0x168 + y;
		} else {
			x = d2_WindowDragStartMouseX;
			y = d2_WindowDragStartMouseY;
			bx = d2_WindowDragAnchorBx;
			bp = d2_WindowDragAnchorBp;
		}
		px = io_PolledCursorState - x;
		py = io_PolledCursorY - y;
		px = (float) px;
		py = (float) py;
		if (DRAG_SCROLL_X != bx + px || DRAG_SCROLL_Y != bp + py) {
			r = 1;
		}
		DRAG_SCROLL_X = bx + px;
		DRAG_SCROLL_Y = d2_WindowDragAnchorBp + py;
	} else if (d2_WindowDragActive) {
		d2_MouseBottomBoundary = d2_WindowDragSavedBottomBound;
		io_MouseLeftBound = d2_WindowDragSavedLeftBound;
		d2_MouseRightBoundary = d2_WindowDragSavedRightBound;
		d2_WindowDragStartMouseX = 0;
		d2_WindowDragStartMouseY = 0;
		d2_MouseTopBoundary = d2_WindowDragSavedTopBound;
		CursorOsBypass = 1;
		io_SetMouseCursorPos(d2_MouseX, d2_MouseY);
		d2_WindowDragActive = 0;
	}
	return r;
}
