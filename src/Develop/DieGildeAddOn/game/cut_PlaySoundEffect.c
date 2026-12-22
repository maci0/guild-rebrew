int d3snd_PlaySoundEffect(void);

extern int cut_SkipMode;
/* ADDRESS: GOLD 0x004e32b0 */
/* ADDRESS: GOLDDE 0x004e32b0 */
int d3snd_PlaySoundEffectIfAllowed(void)
{
	if (cut_SkipMode != 0) {
		return 0;
	}
	return d3snd_PlaySoundEffect();
}
