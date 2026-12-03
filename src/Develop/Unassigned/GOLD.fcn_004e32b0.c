int __cdecl d3snd_PlaySoundEffect(void);

extern int cut_SkipMode;
/* ADDRESS: GOLD 0x004e32b0 */
int __cdecl cut_PlaySoundEffect(void)
{
	if (cut_SkipMode != 0)
		return 0;
	return d3snd_PlaySoundEffect();
}
