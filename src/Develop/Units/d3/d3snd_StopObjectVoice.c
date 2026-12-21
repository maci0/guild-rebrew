void sb_StopVoice(void*);

/* ADDRESS: GOLDDETL 0x004170b0 */
/* ADDRESS: GOLDDE 0x00417db0 */
void d3snd_StopObjectVoice(char* sound_obj)
{
	void* voice;

	if (sound_obj == 0) {
		return;
	}
	voice = *(void**) (sound_obj + 0x34);
	if (voice == 0) {
		return;
	}
	sb_StopVoice(voice);
}
