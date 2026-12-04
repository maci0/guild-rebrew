

extern int g_14a5550;

void d2_RunAmtChamberMenu(void*, int, int);
void d3_EndCameraAndUiMode(void);
void d2_RunAmtCandidatesDialog(void);

/* ADDRESS: GOLDDE 0x005af8c0 */
void d2_RunAmtCandidatesMenu(void)
{
	d2_RunAmtChamberMenu((void*) d2_RunAmtCandidatesDialog, g_14a5550, 1);
	d3_EndCameraAndUiMode();
}
