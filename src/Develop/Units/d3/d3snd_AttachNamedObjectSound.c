void* d3_FindSceneObject(int rootObj, int flags, int matchPtr, int matchName);
void* sb_PrepareVoice(int a, int b);
int d3snd_AttachSoundSource(void* a, void* b, int c, int d);

int d3snd_AttachNamedObjectSound(int sample_name, int object_name, int volume, int range_bits)
{
	void* scene_object;
	void* voice;
	int sound_source_handle;

	sound_source_handle = 0;
	scene_object = d3_FindSceneObject(0, 0x140, 0, object_name);
	if (scene_object != 0) {
		voice = sb_PrepareVoice(0, sample_name);
		if (voice != 0) {
			sound_source_handle = d3snd_AttachSoundSource(voice, scene_object, volume, range_bits);
		}
	}
	return sound_source_handle;
}
