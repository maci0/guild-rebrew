


void* sb_CheckVoicePlaying(void*);

/* ADDRESS: GOLDDE 0x00417110 */
void* d3snd_GetObjectVoiceStatus(char* sound_obj)
{
	void* voice;

	if (sound_obj == 0) {
		return 0;
	}
	voice = *(void**) (sound_obj + 0x34);
	if (voice == 0) {
		return 0;
	}
	return sb_CheckVoicePlaying(voice);
}
