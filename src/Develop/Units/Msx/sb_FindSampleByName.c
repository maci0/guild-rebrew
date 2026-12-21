#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"

#include <string.h>

extern char sb_VoicePoolBase[];

/* ADDRESS: GOLDDETL 0x0041f3b0 */
/* ADDRESS: GOLD 0x004260c0 */
/* ADDRESS: GOLDTL 0x00422530 */
/* ADDRESS: GOLDDE 0x004260c0 */
SB_BANK_SAMPLE_SLOT* sb_FindSampleByName(SB_SAMPLE_BANK* bank, const char* name)
{
	SB_BANK_SAMPLE_SLOT* sample_slot;
	int sample_index;
	SB_SAMPLE_BANK* current_bank;
	int sample_count;

	sample_slot = 0;
	sample_index = 0;
	if (sb_WaveDriver == 0) {
		return &(*(SB_BANK_SAMPLE_SLOT*) sb_VoicePoolBase);
	}
	if (bank != 0) {
		sample_count = bank->sample_count;
		for (; sample_index < sample_count; sample_index++) {
			if (_strnicmp(
					bank->sample_slots[sample_index].sample_name,
					name,
					sizeof(bank->sample_slots[sample_index].sample_name)
				) == 0) {
				sample_slot = &bank->sample_slots[sample_index];
				break;
			}
		}
	}
	else {
		for (current_bank = ((SB_SAMPLE_BANK*) sb_BankListHead); current_bank != 0;
			 current_bank = current_bank->next_bank) {
			sample_slot = sb_FindSampleByName(current_bank, name);
			if (sample_slot != 0) {
				break;
			}
		}
	}
	return sample_slot;
}
