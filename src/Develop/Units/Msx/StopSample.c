int sb_StopVoice(int, int);

/* ADDRESS: GOLDDETL 0x0040fe40 */
/* ADDRESS: GOLD 0x00410130 */
/* ADDRESS: GOLDTL 0x00411040 */
/* ADDRESS: GOLDDE 0x00410130 */
int StopSample(int* voice_handle)
{
	sb_StopVoice(*voice_handle, 0);
	return 0;
}
