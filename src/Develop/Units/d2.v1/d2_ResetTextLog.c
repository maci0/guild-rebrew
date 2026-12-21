extern int lb_ChatLogWriteIndex; /* 0x009363f4 */
extern int lb_ChatLogCount;      /* 0x006f0cd8 */

/* ADDRESS: GOLDDETL 0x004bb860 */
/* ADDRESS: GOLDDE 0x004cd500 */
void d2_ResetTextLog(void)
{
	lb_ChatLogWriteIndex = 0;
	lb_ChatLogCount = 0;
}
