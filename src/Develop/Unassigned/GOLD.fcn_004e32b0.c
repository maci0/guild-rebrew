int __cdecl d3snd_PlaySoundEffect(void);

/* ADDRESS: GOLD 0x004e32b0 */
int __cdecl cut_PlaySoundEffect(void)
{
	if (*(int*) 0x6f0d8c != 0)
		return 0;
	return d3snd_PlaySoundEffect();
}
