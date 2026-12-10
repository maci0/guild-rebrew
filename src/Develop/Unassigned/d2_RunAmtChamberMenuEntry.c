extern int g_143f030;
extern void d2_RunAmtChamberMenu(void *cb, int arg, int flag);
extern int d3_EndCameraAndUiMode(void);
/* ADDRESS: GOLD 0x005c1f40 */
int d2_RunAmtChamberMenuEntry(void)
{
    d2_RunAmtChamberMenu((void *)0x5c1f60, g_143f030, 1);
    return d3_EndCameraAndUiMode();
}
