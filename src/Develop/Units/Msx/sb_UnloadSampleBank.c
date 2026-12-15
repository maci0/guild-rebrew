#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
SOUND_VOICE* sb_FindVoiceBySample(int, int*);
void sb_StopVoice(void*, int);
/* ADDRESS: GOLD 0x00426ba0 */
int sb_UnloadSampleBank(char* target)
{
	SB_SAMPLE_BANK* previous_bank;
	SB_SAMPLE_BANK* bank;
	SOUND_VOICE* voice;
	SB_BANK_SAMPLE_SLOT* sample_slot;
	char* file_path;
	int sample_index;
	int result;
	int voice_index;
	result = 0;
	previous_bank = 0;
	if (!sb_WaveDriver) {
		return 1;
	}
	if (!MemUsed || !target) {
		result = -1;
	}
	else {
		bank = (SB_SAMPLE_BANK*) sb_BankListHead;
		while (bank) {
			if ((char*) bank == target) {
				if (--bank->reference_count <= 0) {
					if (previous_bank) {
						previous_bank->next_bank = bank->next_bank;
					}
					else {
						sb_BankListHead = (char*) bank->next_bank;
					}
					file_path = ((SB_SAMPLE_BANK*) target)->file_path;
					sprintf(
						sb_LogBuffer,
						"Unloading Samplebank %s ... MemUsed before unloading %d bytes.",
						file_path,
						MemUsed
					);
					for (sample_index = 0; sample_index < bank->sample_count; sample_index++) {
						sample_slot = &bank->sample_slots[sample_index];
						if (bank->sample_slots[sample_index].loaded_payload) {
							voice_index = 0;
							voice = sb_FindVoiceBySample((int) sample_slot, &voice_index);
							while (voice) {
								sb_StopVoice(voice, 0);
								voice_index++;
								voice->sample = 0;
								voice = sb_FindVoiceBySample((int) &bank->sample_slots[sample_index], &voice_index);
							}
							if (bank->sample_slots[sample_index].sample_type == 1) {
								MemUsed += -(int) sizeof(SB_SAMPLE_BLOCK_HEADER) -
										   bank->sample_slots[sample_index].loaded_payload->sample_size_or_entries.s32;
							}
							else {
								MemUsed +=
									-(int) sizeof(SB_SAMPLE_BLOCK_HEADER) -
									bank->sample_slots[sample_index].loaded_payload->sample_data_or_group_size.s32;
							}
							m_FreeTracked(bank->sample_slots[sample_index].loaded_payload);
							bank->sample_slots[sample_index].loaded_payload = 0;
							bank->sample_slots[sample_index].loaded_payload = 0;
						}
					}
					MemUsed += -(int) sizeof(SB_SAMPLE_BANK) - bank->sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT);
					sprintf(
						sb_LogBuffer,
						"Finished unloading Samplebank %s ... MemUsed after unloading %d bytes.",
						file_path,
						MemUsed
					);
					m_FreeTracked(bank);
				}
				break;
			}
			previous_bank = bank;
			bank = bank->next_bank;
		}
	}
	return result;
}
