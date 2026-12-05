#include "Develop/DieGildeAddOn/game/game_data.h"
void ReportClientMessage(char* a);
int __cdecl fcn_004797c0(int param_1, int param_2, int param_3, int param_4, char *param_5);
extern int d2_Windows[96];
/* ADDRESS: GOLD 0x00476750 */
void fcn_00476750(int a, int b, int c, int d)
{
    char *window;
    int paintbox;
    window = (char *) d2_Windows + d2_CurrentWindowId * 0x3c4;
    if (!*(int *)(window + 0x280)) {
        ReportClientMessage("d2_ClearPaintbox:Invalidate window!");
        return;
    }
    paintbox = *(int *)(window + 0x28);
    if (!paintbox) {
        ReportClientMessage("d2_ClearPaintbox:Window has no paintbox!");
        return;
    }
    fcn_004797c0(a, b, c, d, paintbox);
}
