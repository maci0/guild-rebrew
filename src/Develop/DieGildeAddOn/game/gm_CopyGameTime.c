
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
/* ADDRESS: GOLDTL 0x00500c80 */
void __cdecl gm_CopyGameTime(char* p)
{
	char* q;

	q = p;
	*(int*) q = gm_GameTime;
	*(int*) (q + 4) = gm_GameTimeHour;
	*(int*) (q + 8) = gm_GameTimeSliceDword;
	*(unsigned short*) (q + 0xc) = *(unsigned short*) &gm_GameTimeTailWord;
}
