extern float d3snd_AmbientVolumeScale;
extern int d3snd_ActiveAmbientVoiceCount;
extern int d3snd_ActiveAmbientVoices[];



int __cdecl sb_PlayVoice(int, int, int, int, int, int, int);

/* ADDRESS: GOLDDE 0x005009d0 */
void __cdecl d3snd_PlayAmbientVoice(int soundName, int volume, int pitch)
{
	int h;

	h = sb_PlayVoice(0, soundName, 0, 0x3f, (volume * d3snd_AmbientVolumeScale), 1, pitch);
	if (d3snd_ActiveAmbientVoiceCount < 0x10) {
		d3snd_ActiveAmbientVoices[d3snd_ActiveAmbientVoiceCount] = h;
		d3snd_ActiveAmbientVoiceCount++;
	}
}
