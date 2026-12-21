/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"

#include "Develop/Units/d3/client_lighting.h"
/* clang-format on */
SOUND_VOICE* sb_PrepareVoice(int a, int b);

/* ADDRESS: GOLDDETL 0x0040bc90 */
/* ADDRESS: GOLDDE 0x0040bf60 */
void PlayEntitySound(char* cmd)
{
	char* e;
	SOUND_VOICE* r;

	e = *(char**) (cmd + 0x14);
	r = sb_PrepareVoice(0, (int) (cmd + 0x130));
	if (r != 0) {
		if (d3_CurrentFloor != 0) {
			d3snd_PlayObjectSound((char*) r, *(void**) (e + 0x34), 0x7f, 3000.0f);
		}
		else {
			d3snd_PlayObjectSound((char*) r, *(void**) (e + 0x34), 0x7f, 1000.0f);
		}
	}
}
