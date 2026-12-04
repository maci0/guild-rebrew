#include "Develop/DieGildeAddOn/game/game_data.h"
extern char evt_CurrentScript[];
void* __cdecl sb_PrepareVoice(int, int);
#include "Develop/Units/Msx/msx.h"
void __cdecl sb_StartVoice(void*, int, int);

/* ADDRESS: GOLDTL 0x00410f50 */
/* ADDRESS: GOLDDE 0x0040fd50 */
void* __cdecl PlaySample(int* sampleId, int* playbackControl)
{
	void* h;

	if (*(int*) ((char*) *(void**) &evt_CurrentScript + 0x104) != *&evt_ActiveContextId)
		return 0;
	h = sb_PrepareVoice(0, *sampleId);
	if (h != 0) {
		sb_SetVoiceLoopCount(h, *playbackControl);
		sb_StartVoice(h, 0, 0);
	} else {
		sb_PrepareVoice(0, *sampleId);
	}
	return h;
}
