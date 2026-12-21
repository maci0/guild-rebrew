/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char* evt_CurrentScript;
int sb_PrepareVoice(int a, int b);
int sb_StartVoice(int o, int a, int b);
/* clang-format off */
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/client_sound.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0040fdc0 */
/* ADDRESS: GOLDDE 0x004100b0 */
int PlaySample3D(int* a, int* b, int* c, int* d)
{
	int o;

	if (*(int*) (evt_CurrentScript + 0x104) != evt_ActiveContextId) {
		return 0;
	}
	o = sb_PrepareVoice(0, *c);
	if (o != 0) {
		if (*d == 1) {
			d3snd_PlayObjectSound((char*) o, (void*) *a, 0x3c, *b);
		}
		else {
			sb_SetVoiceLoopCount(o, *d);
			sb_StartVoice(o, 0, 0);
		}
	}
	return o;
}
