extern int cut_SkipMode;
int d3snd_QueueSound(void);

/* ADDRESS: GOLD 0x004e32d0 */
/* ADDRESS: GOLDTL 0x004e4b40 */
/* ADDRESS: GOLDDETL 0x004d14c0 */
/* ADDRESS: GOLDDE 0x004e32d0 */
int d3snd_QueueSoundIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_QueueSound();
}
