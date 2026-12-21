/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

Voice* sb_AllocVoice(void);
char* sb_FindSampleByName(char* bank, const char* name);
void sb_LoadEntry(char* bank, char* sample);
int sb_StartVoice(Voice* voice, int fade_in, int loop_limit);

/* ADDRESS: GOLDDETL 0x00420340 */
/* ADDRESS: GOLD 0x00427050 */
/* ADDRESS: GOLDTL 0x004235b0 */
/* ADDRESS: GOLDDE 0x00427050 */
Voice* sb_PlayPrioritizedVoice(
	char* bank,
	const char* name,
	int variation_index,
	int loop,
	int pan,
	int vol,
	int fade_in
)
{
	Voice* voice;
	SB_BANK_SAMPLE_SLOT* sample_slot;

	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	voice = sb_AllocVoice();
	if (voice != 0) {
		sample_slot = (SB_BANK_SAMPLE_SLOT*) sb_FindSampleByName(bank, name);
		voice->sample = (char*) sample_slot;
		if (sample_slot != 0 && bank == 0) {
			bank = sb_FindSampleBank((char*) sample_slot);
		}
		if (sample_slot == 0 || bank == 0 || sample_slot->sample_type != 2) {
			voice = 0;
		}
		else {
			if (sample_slot->loaded_payload == 0) {
				sb_LoadEntry(bank, (char*) sample_slot);
			}
			if (((SB_BANK_SAMPLE_SLOT*) voice->sample)->loaded_payload != 0 &&
				variation_index < ((SB_BANK_SAMPLE_SLOT*) voice->sample)->loaded_payload->type_or_variation_count.s32) {
				voice->loop_count = loop;
				voice->pan = pan;
				voice->vol = vol;
				voice->playback_flags |= 4;
				voice->priority = variation_index;
				sb_StartVoice(voice, fade_in, 0);
			}
			else {
				voice = 0;
			}
		}
	}
	return voice;
}
