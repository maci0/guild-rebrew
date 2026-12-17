/* ADDRESS: GOLDTL 0x004c2db0 */
/* ADDRESS: GOLDDETL 0x004b0860 */
int d3snd_SelectVoiceCode(unsigned value, int mode)
{
	if (mode == 1) {
		return (value & 1) - 2;
	}
	return (int) (value % 3) - 5;
}
