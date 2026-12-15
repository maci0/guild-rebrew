int sb_StopVoice(int, int);

/* ADDRESS: GOLDDE 0x0040fe40 */
/* ADDRESS: GOLD 0x00410130 */
/* ADDRESS: GOLDTL 0x00411040 */
int StopSample(int* p)
{
	sb_StopVoice(*p, 0);
	return 0;
}
