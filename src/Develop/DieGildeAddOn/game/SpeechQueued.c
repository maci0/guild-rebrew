#include "Develop/DieGildeAddOn/game/game_data.h"
extern char evt_CurrentScript[];
int* d3snd_QueueSound(int, int, int, int, int);

/* ADDRESS: GOLDTL 0x00411090 */
/* ADDRESS: GOLDDETL 0x0040fe90 */
/* ADDRESS: GOLDDE 0x00410180 */
/* ADDRESS: GOLD 0x00410180 */
int* SpeechQueued(int* code, int* bank, int* sample_name, int* variation, int* delay)
{
	if (*(int*) (*(int*) &evt_CurrentScript + 0x104) != *&evt_ActiveContextId) {
		return 0;
	}
	return d3snd_QueueSound(*code, *bank, *sample_name, *variation, *delay);
}
