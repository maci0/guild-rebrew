int sb_PrepareVoice(int a, int b);

/* ADDRESS: GOLD 0x00410160 */
/* ADDRESS: GOLDTL 0x00411070 */
/* ADDRESS: GOLDDE 0x0040fe70 */
int GetSampleHandle(int* a, int* b)
{
	return sb_PrepareVoice(*a, *b);
}
