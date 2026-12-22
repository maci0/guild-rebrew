#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* evt_CurrentScript;
void* sb_PrepareVoice(int, int);
#include "Develop/Units/Msx/msx.h"
void sb_StartVoice(void*, int, int);

/* ADDRESS: GOLDTL 0x00410f50 */
/* ADDRESS: GOLDDETL 0x0040fd50 */
/* ADDRESS: GOLDDE 0x00410040 */
/* ADDRESS: GOLD 0x00410040 */
void* PlaySample(int* sampleId, int* playbackControl)
{
	void* h;

	if (*(int*) (evt_CurrentScript + 0x104) != evt_ActiveContextId) {
		return 0;
	}
	h = sb_PrepareVoice(0, *sampleId);
	if (h != 0) {
		sb_SetVoiceLoopCount(h, *playbackControl);
		sb_StartVoice(h, 0, 0);
	}
	else {
		sb_PrepareVoice(0, *sampleId);
	}
	return h;
}
