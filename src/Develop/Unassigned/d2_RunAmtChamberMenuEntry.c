extern int g_143f030;
extern void d2_RunAmtChamberMenu(void (*cb)(void), int arg, int flag);
extern int d3_EndCameraAndUiMode(void);

/* ADDRESS: GOLD 0x005c1f40 */
int d2_RunAmtChamberMenuEntry(void)
{
    d2_RunAmtChamberMenu((void (*)(void)) 0x005c1f60, g_143f030, 1);
    return d3_EndCameraAndUiMode();
}
