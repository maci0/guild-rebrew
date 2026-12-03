extern int g_current_year;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
/* ADDRESS: GOLD 0x0055ce60 */
// fcn_0055ce60: copy 0x770ae0 block into a+0x52.

void __cdecl he_SetActionDeadlineToCurrentTime(char* a)
{
	a += 0x52;
	*(int*) a = g_current_year;
	*(int*) (a + 4) = gm_GameTimeHour;
	*(int*) (a + 8) = gm_GameTimeSliceDword;
	*(short*) (a + 0xc) = gm_GameTimeTailWord;
}
