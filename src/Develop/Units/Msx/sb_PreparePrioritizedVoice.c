/* SIZE 0x30 */
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE Voice;

Voice* sb_AllocVoice(void);
char* sb_FindSampleByName(char* bank, const char* name);
void sb_LoadEntry(char* bank, char* sample);

/* ADDRESS: GOLDDETL 0x0041f480 */
/* ADDRESS: GOLD 0x00426190 */
/* ADDRESS: GOLDTL 0x00422600 */
/* ADDRESS: GOLDDE 0x00426190 */
Voice* sb_PreparePrioritizedVoice(char* bank, const char* name, int variation_index)
{
	Voice* voice;

	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	voice = sb_AllocVoice();
	if (voice != 0) {
		voice->sample = sb_FindSampleByName(bank, name);
		if (voice->sample != 0) {
			if (bank == 0) {
				bank = sb_FindSampleBank(voice->sample);
			}
			if (bank != 0 && ((SB_BANK_SAMPLE_SLOT*) voice->sample)->sample_type == 2) {
				if (((SB_BANK_SAMPLE_SLOT*) voice->sample)->loaded_payload == 0) {
					sb_LoadEntry(bank, voice->sample);
				}
				if (((SB_BANK_SAMPLE_SLOT*) voice->sample)->loaded_payload != 0 &&
					variation_index <
						((SB_BANK_SAMPLE_SLOT*) voice->sample)->loaded_payload->type_or_variation_count.s32) {
					voice->loop_count = 1;
					voice->playback_flags |= 4;
					voice->pan = 0x3f;
					voice->vol = 0x7f;
					voice->priority = variation_index;
					return voice;
				}
			}
		}
	}
	return 0;
}
