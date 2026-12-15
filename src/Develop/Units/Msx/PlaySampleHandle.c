#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* evt_CurrentScript;
int sb_PrepareVoice(int a, int b);
int sb_StartVoice(int o, int a, int b);

/* ADDRESS: GOLDDE 0x0040fd10 */
/* ADDRESS: GOLD 0x00410000 */
/* ADDRESS: GOLDTL 0x00410f10 */
int PlaySampleHandle(int* a, int* b)
{
	int o;

	if (*(int*) (evt_CurrentScript + 0x104) != evt_ActiveContextId) {
		return 0;
	}
	o = sb_PrepareVoice(*a, *b);
	if (o == 0) {
		return o;
	}
	return sb_StartVoice(o, 0, 0);
}
