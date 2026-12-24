extern int cut_SkipMode;
int d3snd_PlaySoundEffect(void);

/* ADDRESS: GOLD 0x004e32b0 */
/* ADDRESS: GOLDTL 0x004e4b20 */
/* ADDRESS: GOLDDETL 0x004d14a0 */
/* ADDRESS: GOLDDE 0x004e32b0 */
int d3snd_PlaySoundEffectIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_PlaySoundEffect();
}
