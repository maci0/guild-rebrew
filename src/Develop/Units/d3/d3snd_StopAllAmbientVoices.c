extern int d3snd_ActiveAmbientVoiceCount;
extern int d3snd_ActiveAmbientVoices[];



void __cdecl sb_StopVoice(int, int);

/* ADDRESS: GOLDDE 0x00500a70 */
void __cdecl d3snd_StopAllAmbientVoices(void)
{
	int i;

	for (i = 0; i < d3snd_ActiveAmbientVoiceCount; i++) {
		sb_StopVoice(d3snd_ActiveAmbientVoices[i], 1);
		d3snd_ActiveAmbientVoices[i] = 0;
	}
	d3snd_ActiveAmbientVoiceCount = 0;
}
