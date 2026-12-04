


extern int lb_ChatLogWriteIndex; /* 0x009363f4 */
extern int lb_ChatLogCount; /* 0x006f0cd8 */

/* ADDRESS: GOLDDE 0x004bb860 */
void __cdecl d2_ResetTextLog(void)
{
    lb_ChatLogWriteIndex = 0;
    lb_ChatLogCount = 0;
}

