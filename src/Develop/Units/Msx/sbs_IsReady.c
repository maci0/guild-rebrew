


extern int sb_WaveDriver; /* 0x0063319c */

/* ADDRESS: GOLDDE 0x004206b0 */
int __cdecl sbs_IsReady(void)
{
    return sb_WaveDriver != 0;
}

