int d3snd_QueueSound(void);

extern int cut_SkipMode;
/* ADDRESS: GOLD 0x004e32d0 */
/* ADDRESS: GOLDDE 0x004e32d0 */
int d3snd_QueueSoundIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_QueueSound();
}
