
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
/* ADDRESS: GOLDTL 0x005650d0 */
void __cdecl he_InitMeisterpruefungNotice(char* action)
{
	action += 0x52;
	*(int*) action = gm_GameTime;
	*(int*) (action + 4) = gm_GameTimeHour;
	*(int*) (action + 8) = gm_GameTimeSliceDword;
	*(unsigned short*) (action + 0xc) = *(unsigned short*) &gm_GameTimeTailWord;
}
