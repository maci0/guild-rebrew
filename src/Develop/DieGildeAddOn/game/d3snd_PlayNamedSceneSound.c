#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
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
	void* voice;
	int loop;
	int repeat_interval;
	int range;
	int source;

	if (strncmp(scene_object, "sfx_", 4) != 0) {
		return;
	}
	strcpy(sample_name, scene_object + 4);
	loop = strstr(sample_name, "_l") == 0;
	if (strstr(sample_name, "_r") != 0) {
		repeat_interval = 2000;
		loop = 0;
	}
	else {
		repeat_interval = 0;
	}
	if (d3snd_SoundEnabled != 0) {
		voice = sb_PrepareVoice(0, sample_name);
		if (voice != 0) {
			range = (int) *(float*) (scene_object + 0x68);
			source = d3snd_AttachSoundSource(voice, scene_object, 0x7f, range + 50);
			if (source != 0) {
				d3snd_PlaySource(source, 0, loop, repeat_interval);
			}
		}
	}
	((D3_OBJECT*) scene_object)->pick_mask = 0;
}
