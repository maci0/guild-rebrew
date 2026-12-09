#include "Develop/Units/d2.v1/d2_gui.h"
extern void* tp_d2_SelectedControl;
extern int io_MouseBottomBound, io_MouseTopBound, d2_SavedMouseBottomBound, d2_SavedMouseTopBound;
extern int d2_HoverAnchorY;

/* ADDRESS: GOLD 0x00477520 */
void d2_ResetSelectedControl(void)
{
    int idx;
    char *base;

    if (tp_d2_SelectedControl != 0) {
        idx = *(int *)((char *) tp_d2_SelectedControl + 0x134);
        base = (char*) d2_Controls;
        *(int *)(base + idx * 187 * 4 + 0x2c) = 0;
        tp_d2_SelectedControl = 0;
        if (d2_HoverAnchorY != -1) {
            d2_HoverAnchorY = -1;
            io_MouseBottomBound = d2_SavedMouseBottomBound;
            io_MouseTopBound = d2_SavedMouseTopBound;
        }
    }
}
