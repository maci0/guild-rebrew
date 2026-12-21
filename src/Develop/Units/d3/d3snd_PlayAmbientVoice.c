extern float d3snd_AmbientVolumeScale;
extern int d3snd_ActiveAmbientVoiceCount;
extern int d3snd_ActiveAmbientVoices[];

int sb_PlayVoice(int, int, int, int, int, int, int);

/* ADDRESS: GOLDDETL 0x005009d0 */
/* ADDRESS: GOLDDE 0x005127f0 */
void d3snd_PlayAmbientVoice(int soundName, int volume, int pitch)
{
	int voice_handle;

	voice_handle = sb_PlayVoice(0, soundName, 0, 0x3f, (volume * d3snd_AmbientVolumeScale), 1, pitch);
	if (d3snd_ActiveAmbientVoiceCount < 0x10) {
		d3snd_ActiveAmbientVoices[d3snd_ActiveAmbientVoiceCount] = voice_handle;
		d3snd_ActiveAmbientVoiceCount++;
	}
}
