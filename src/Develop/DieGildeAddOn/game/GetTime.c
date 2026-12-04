


extern int gm_GameTicks; /* 0x006333cc */
extern int tb_TimerDelay; /* 0x00fe7a88 */

/* ADDRESS: GOLDDE 0x0040b2d0 */
int __cdecl GetTime(void)
{
    return gm_GameTicks * tb_TimerDelay;
}

