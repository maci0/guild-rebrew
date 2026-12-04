extern int d3snd_VoiceQueuePaused;

/* ADDRESS: GOLDTL 0x004c0b30 */
void __cdecl d3snd_SetVoiceQueuePaused(int value)
{
	d3snd_VoiceQueuePaused = value;
}
