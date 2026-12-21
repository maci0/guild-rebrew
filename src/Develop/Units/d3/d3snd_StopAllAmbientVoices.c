extern int d3snd_ActiveAmbientVoiceCount;
extern int d3snd_ActiveAmbientVoices[];

void sb_StopVoice(int, int);

/* ADDRESS: GOLDDETL 0x00500a70 */
/* ADDRESS: GOLDDE 0x00512890 */
void d3snd_StopAllAmbientVoices(void)
{
	int voice_index;

	for (voice_index = 0; voice_index < d3snd_ActiveAmbientVoiceCount; voice_index++) {
		sb_StopVoice(d3snd_ActiveAmbientVoices[voice_index], 1);
		d3snd_ActiveAmbientVoices[voice_index] = 0;
	}
	d3snd_ActiveAmbientVoiceCount = 0;
}
