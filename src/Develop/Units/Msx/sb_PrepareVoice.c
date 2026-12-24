#include <stdlib.h>

/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

Voice* sb_AllocVoice(void);
char* sb_FindSampleByName(int bank_address, int sample_name_address);
void msx_SetSampleVolume(int sample_handle, int value);
void msx_SetSamplePan(int sample_handle, int value);
void msx_SetSampleLoopCount(int sample_handle, int value);

/* ADDRESS: GOLDDETL 0x0041f320 */
/* ADDRESS: GOLD 0x00426030 */
/* ADDRESS: GOLDTL 0x00422460 */
/* ADDRESS: GOLDDE 0x00426030 */
Voice* sb_PrepareVoice(int bank_address, int sample_name_address)
{
	Voice* voice;

	if (sb_WaveDriver != 0) {
		voice = sb_AllocVoice();
		if (voice != 0) {
			voice->sample = sb_FindSampleByName(bank_address, sample_name_address);
			if (voice->sample != 0) {
				voice->callback = 0;
				voice->loop_count = 1;
				voice->pan = abs(0x7f) / 2;
				voice->vol = 0x7f;
				msx_SetSampleVolume(voice->sample_handle, 0x7f);
				msx_SetSamplePan(voice->sample_handle, voice->pan);
				msx_SetSampleLoopCount(voice->sample_handle, voice->loop_count);
			}
			else {
				voice = 0;
			}
		}
		return voice;
	}
	return &sb_DummyVoice;
}
