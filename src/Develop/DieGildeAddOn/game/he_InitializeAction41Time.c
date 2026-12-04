
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
/* ADDRESS: GOLDTL 0x00549b50 */
void __cdecl he_InitializeAction41Time(char* dst)
{
	dst += 0x52;
	*(int*) dst = gm_GameTime;
	*(int*) (dst + 4) = gm_GameTimeHour;
	*(int*) (dst + 8) = gm_GameTimeSliceDword;
	*(unsigned short*) (dst + 0xc) = *(unsigned short*) &gm_GameTimeTailWord;
}
