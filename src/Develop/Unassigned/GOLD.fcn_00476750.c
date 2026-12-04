extern char g_1015f40[];
void __cdecl ReportClientMessage(char* a);
extern void __cdecl fcn_004797c0(int, int, int, int, int);
/* ADDRESS: GOLD 0x00476750 */
void __cdecl fcn_00476750(int a, int b, int c, int d)
{
    char *window;
    int paintbox;
    window = g_1015f40 + *(int *)0x6ed938 * 0x3c4;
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
