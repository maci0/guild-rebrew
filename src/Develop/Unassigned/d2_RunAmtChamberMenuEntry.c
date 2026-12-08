extern int g_143f030;
extern void d2_RunAmtChamberMenu(void*, int, int);
extern void d3_EndCameraAndUiMode(void);
/* ADDRESS: GOLD 0x005c1f40 */
void d2_RunAmtChamberMenuEntry(void)
{
	d2_RunAmtChamberMenu((void*) 0x5c1f60, g_143f030, 1);
	d3_EndCameraAndUiMode();
}
