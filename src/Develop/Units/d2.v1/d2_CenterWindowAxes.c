#include "Develop/Units/d2.v1/gold_gui.h"
#include "Develop/Units/d2.v1/gold_window.h"
#ifdef REBREW_GOLD
extern GOLD_GUI_WINDOW d2_Windows[];
#endif
extern int d2_ScreenHalfWidth;
extern int d2_ScreenHalfHeight;
void __cdecl d2_MoveElement(int, int, int);

/* ADDRESS: GOLD 0x004756a0 */
void __cdecl d2_CenterWindowAxes(int index, unsigned char flags)
{
    GOLD_GUI_WINDOW* window;
    int x;
    int y;
    window = &d2_Windows[index];
    if (flags & 1)
        x = d2_ScreenHalfWidth - window->width / 2;
    else
        x = window->x;
    if (flags & 2)
        y = d2_ScreenHalfHeight - window->height / 2;
    else
        y = window->y;
    d2_MoveElement(x, y, window->id);
}
