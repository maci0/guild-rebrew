int __cdecl d3snd_QueueSound(void);

/* ADDRESS: GOLD 0x004e32d0 */
int __cdecl cut_QueueSound(void)
{
	if (*(int*) 0x6f0d8c != 0)
		return 0;
	return d3snd_QueueSound();
}
