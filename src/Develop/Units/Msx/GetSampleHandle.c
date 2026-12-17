int sb_PrepareVoice(int a, int b);

/* ADDRESS: GOLDTL 0x00411070 */
/* ADDRESS: GOLDDETL 0x0040fe70 */
int GetSampleHandle(int* bank_address, int* sample_name_address)
{
	return sb_PrepareVoice(*bank_address, *sample_name_address);
}
