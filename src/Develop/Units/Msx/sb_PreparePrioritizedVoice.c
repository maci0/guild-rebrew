/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

Voice* sb_AllocVoice(void);
char* sb_FindSampleByName(char* bank, const char* name);
void sb_LoadEntry(char* bank, char* sample);

/* ADDRESS: GOLDDE 0x0041f480 */
/* ADDRESS: GOLD 0x00426190 */
/* ADDRESS: GOLDTL 0x00422600 */
Voice* sb_PreparePrioritizedVoice(char* bank, const char* name, int prio)
{
	Voice* v;

	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	v = sb_AllocVoice();
	if (v != 0) {
		v->sample = sb_FindSampleByName(bank, name);
		if (v->sample != 0) {
			if (bank == 0) {
				bank = sb_FindSampleBank(v->sample);
			}
			if (bank != 0 && v->sample[0x36] == 2) {
				if (*(int**) (v->sample + 0x38) == 0) {
					sb_LoadEntry(bank, v->sample);
				}
				if (*(int**) (v->sample + 0x38) != 0 && prio < **(int**) (v->sample + 0x38)) {
					v->loop_count = 1;
					v->playback_flags |= 4;
					v->pan = 0x3f;
					v->vol = 0x7f;
					v->priority = prio;
					return v;
				}
			}
		}
	}
	return 0;
}
