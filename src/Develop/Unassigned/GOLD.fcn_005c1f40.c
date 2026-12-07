extern int g_143f030;
extern void d2_RunAmtChamberMenu(void (*cb)(void), int arg, int flag);
extern int d3_EndCameraAndUiMode(void);
extern void fcn_005c1f60(void);

/* ADDRESS: GOLD 0x005c1f40 */
int __cdecl d2_RunAmtChamberMenuEntry(void)
{
    d2_RunAmtChamberMenu(fcn_005c1f60, g_143f030, 1);
    return d3_EndCameraAndUiMode();
}
