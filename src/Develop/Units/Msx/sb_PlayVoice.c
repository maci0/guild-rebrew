/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

Voice* sb_AllocVoice(void);
char* sb_FindSampleByName(char* bank, const char* name);
int sb_StartVoice(Voice* v, int a, int b);

/* ADDRESS: GOLDDETL 0x00420290 */
/* ADDRESS: GOLD 0x00426fa0 */
/* ADDRESS: GOLDTL 0x004234e0 */
/* ADDRESS: GOLDDE 0x00426fa0 */
Voice* sb_PlayVoice(char* bank, const char* name, int loop, int pan, int vol, int fade_in, int repeat_interval)
{
	Voice* voice;

	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	voice = sb_AllocVoice();
	if (voice != 0) {
		voice->sample = sb_FindSampleByName(bank, name);
		if (voice->sample != 0) {
			voice->loop_count = loop;
			voice->pan = pan;
			voice->vol = vol;
			sb_StartVoice(voice, fade_in, repeat_interval);
		}
		else {
			voice = 0;
		}
	}
	return voice;
}
