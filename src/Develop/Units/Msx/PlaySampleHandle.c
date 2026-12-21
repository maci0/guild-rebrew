#include "Develop/DieGildeAddOn/game/game_data.h"
extern char* evt_CurrentScript;
int sb_PrepareVoice(int a, int b);
int sb_StartVoice(int o, int a, int b);

/* ADDRESS: GOLDDETL 0x0040fd10 */
/* ADDRESS: GOLD 0x00410000 */
/* ADDRESS: GOLDTL 0x00410f10 */
/* ADDRESS: GOLDDE 0x00410000 */
int PlaySampleHandle(int* bank_address, int* sample_name_address)
{
	int voice_handle;

	if (*(int*) (evt_CurrentScript + 0x104) != evt_ActiveContextId) {
		return 0;
	}
	voice_handle = sb_PrepareVoice(*bank_address, *sample_name_address);
	if (voice_handle == 0) {
		return voice_handle;
	}
	return sb_StartVoice(voice_handle, 0, 0);
}
