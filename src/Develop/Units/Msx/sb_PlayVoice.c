/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

Voice* sb_AllocVoice(void);
char* sb_FindSampleByName(char* bank, const char* name);
int sb_StartVoice(Voice* v, int a, int b);

/* ADDRESS: GOLDDE 0x00420290 */
/* ADDRESS: GOLD 0x00426fa0 */
/* ADDRESS: GOLDTL 0x004234e0 */
Voice* sb_PlayVoice(char* bank, const char* name, int loop, int pan, int vol, int a, int b)
{
	Voice* v;

	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	v = sb_AllocVoice();
	if (v != 0) {
		v->sample = sb_FindSampleByName(bank, name);
		if (v->sample != 0) {
			v->loop_count = loop;
			v->pan = pan;
			v->vol = vol;
			sb_StartVoice(v, a, b);
		}
		else {
			v = 0;
		}
	}
	return v;
}
