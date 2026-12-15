/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

Voice* sb_AllocVoice(void);
char* sb_FindSampleByName(char* bank, const char* name);
void sb_LoadEntry(char* bank, char* sample);
int sb_StartVoice(Voice* v, int a, int b);

/* ADDRESS: GOLDDE 0x00420340 */
/* ADDRESS: GOLD 0x00427050 */
/* ADDRESS: GOLDTL 0x004235b0 */
Voice* sb_PlayPrioritizedVoice(char* bank, const char* name, int prio, int loop, int pan, int vol, int a)
{
	Voice* v;
	char* s;

	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	v = sb_AllocVoice();
	if (v != 0) {
		s = sb_FindSampleByName(bank, name);
		v->sample = s;
		if (s != 0 && bank == 0) {
			bank = sb_FindSampleBank(s);
		}
		if (s == 0 || bank == 0 || s[0x36] != 2) {
			v = 0;
		}
		else {
			if (*(int**) (s + 0x38) == 0) {
				sb_LoadEntry(bank, s);
			}
			if (*(int**) (v->sample + 0x38) != 0 && prio < **(int**) (v->sample + 0x38)) {
				v->loop_count = loop;
				v->pan = pan;
				v->vol = vol;
				v->playback_flags |= 4;
				v->priority = prio;
				sb_StartVoice(v, a, 0);
			}
			else {
				v = 0;
			}
		}
	}
	return v;
}
