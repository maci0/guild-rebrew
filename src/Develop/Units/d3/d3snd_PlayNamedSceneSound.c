#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern char str_l[3];
extern char str_r[3];
extern char str_sfx[5];
void* sb_PrepareVoice(int, char*);
int d3snd_AttachSoundSource(void*, void*, int, float);
int d3snd_PlaySource(int, int, int, int);
/* ADDRESS: GOLD 0x005126d0 */
/* ADDRESS: GOLDTL 0x00515e10 */
/* ADDRESS: GOLDDETL 0x00500880 */
/* ADDRESS: GOLDDE 0x005126a0 */
void d3snd_PlayNamedSceneSound(char* scene_object)
{
	char sample_name[0x100];
	char* name_cursor;
	char* sample_name_cursor;
	int prepared_voice;
	char* loop_marker;
	int loop_count;
	int repeat_interval;
	int playback_range;
	int sound_source_handle;

	if (strncmp(scene_object, str_sfx, 4) != 0) {
		return;
	}

	name_cursor = scene_object + 4;
	sample_name_cursor = sample_name;
	do {
		*sample_name_cursor = *name_cursor;
		sample_name_cursor++;
	} while (*name_cursor++ != 0);

	loop_marker = strstr(sample_name, str_l);
	/* name_cursor is dead here; MSVC reuses its register for the repeat marker */
	name_cursor = strstr(sample_name, str_r);
	loop_count = (loop_marker == 0);
	if (name_cursor != 0) {
		repeat_interval = 0x7d0;
		loop_count = 0;
	}
	else {
		repeat_interval = 0;
	}

	if (d3snd_SoundEnabled != 0) {
		prepared_voice = (int) sb_PrepareVoice(0, sample_name);
		if (prepared_voice != 0) {
			playback_range = (int) (*(float*) (scene_object + 0x68)) + 0x32;
			sound_source_handle = d3snd_AttachSoundSource((void*) prepared_voice, scene_object, 0x7f, playback_range);
			if (sound_source_handle != 0) {
				d3snd_PlaySource(sound_source_handle, 0, loop_count, repeat_interval);
			}
		}
	}

	((D3_OBJECT*) scene_object)->pick_mask = 0;
}
