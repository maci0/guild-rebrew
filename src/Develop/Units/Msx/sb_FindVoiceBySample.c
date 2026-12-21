#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE VOICE_ENTRY;

extern char* sb_Voices;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004262f0 */
/* ADDRESS: GOLDTL 0x00422760 */
/* ADDRESS: GOLDDETL 0x0041f5e0 */
/* ADDRESS: GOLDDE 0x004262f0 */
VOICE_ENTRY* sb_FindVoiceBySample(int sample_slot_address, int* voice_index_inout)
{
	VOICE_ENTRY* result = 0;
	VOICE_ENTRY* voices;
	int voice_index;
	int voice_count;

	if (sb_WaveDriver == 0) {
		return &(*(VOICE_ENTRY*) &sb_DummyVoice);
	}
	voices = ((VOICE_ENTRY*) sb_Voices);
	if (voices != 0) {
		voice_count = sb_VoiceCount;
		for (voice_index = *voice_index_inout; voice_index < voice_count; voice_index++) {
			if ((int) voices[voice_index].sample == sample_slot_address) {
				*voice_index_inout = voice_index;
				result = &voices[voice_index];
				break;
			}
		}
	}
	return result;
}

#if defined(REBREW_GOLD)
#define SB_UNUSED_FALLBACK ((char*) 0x01460a60)
#elif defined(REBREW_GOLDDETL)
#define SB_UNUSED_FALLBACK ((char*) 0x01470b20)
#else
#define SB_UNUSED_FALLBACK ((char*) 0x014cbc20)
#endif

/* ADDRESS: GOLDTL 0x004227c0 */
/* ADDRESS: GOLDDETL 0x0041f640 */
/* ADDRESS: GOLD 0x00426350 */
/* ADDRESS: GOLDDE 0x00426350 */
char* sb_FindOldestUnusedSample(void)
{
	SB_SAMPLE_BANK* sample_bank;
	SB_BANK_SAMPLE_SLOT* selected_sample_slot;
	SB_BANK_SAMPLE_SLOT* sample_cursor;
	VOICE_ENTRY* voice;
	int slot_index;
	int remaining_slots;
	int voice_index;

	sample_bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	selected_sample_slot = 0;
	if (sb_WaveDriver == 0) {
		return SB_UNUSED_FALLBACK;
	}
	while (sample_bank != 0) {
		slot_index = 0;
		if (selected_sample_slot == 0 && sample_bank->sample_count > 0) {
			sample_cursor = sample_bank->sample_slots;
			do {
				if (sample_cursor->loaded_payload != 0) {
					selected_sample_slot = sample_bank->sample_slots + slot_index;
					break;
				}
				slot_index++;
				sample_cursor++;
			} while (slot_index < sample_bank->sample_count);
		}
		remaining_slots = sample_bank->sample_count;
		if (slot_index < remaining_slots) {
			sample_cursor = sample_bank->sample_slots + slot_index;
			remaining_slots -= slot_index;
			do {
				if (selected_sample_slot->last_play_tick > sample_cursor->last_play_tick &&
					sample_cursor->loaded_payload != 0) {
					selected_sample_slot = sample_cursor;
				}
				sample_cursor++;
				remaining_slots--;
			} while (remaining_slots != 0);
		}
		sample_bank = sample_bank->next_bank;
	}
	if (selected_sample_slot != 0) {
		voice_index = 0;
		voice = sb_FindVoiceBySample((int) selected_sample_slot, &voice_index);
		if (voice != 0) {
			do {
				if (msx_GetSampleStatus(voice->sample_handle) == 4 ||
					/* NOLINTNEXTLINE(misc-redundant-expression): native OR and branch. */
					(voice->playback_flags | 0x10) != 0) {
					selected_sample_slot = 0;
					break;
				}
				voice->sample = 0;
				voice_index++;
				voice = sb_FindVoiceBySample((int) selected_sample_slot, &voice_index);
			} while (voice != 0);
		}
	}
	return (char*) selected_sample_slot;
}

void m_FreeTracked(int);
void sb_StopVoice(void*, int);

#include <stdio.h>
#define SB_LOG_BUF sb_LogBuffer

#ifdef REBREW_GOLD
#define STR_UNLOAD_BEFORE "Unloading Samplebank %s ... MemUsed before unloading %d bytes."
#define STR_UNLOAD_AFTER "Finished unloading Samplebank %s ... MemUsed after unloading %d bytes."
#else
extern char str_Unloading_Samplebank_s_MemUsed_before_unloading
	[]; /* Unloading Samplebank %s ... MemUsed before unloading %d bytes. */
extern char str_Finished_unloading_Samplebank_s_MemUsed_after_un
	[]; /* Finished unloading Samplebank %s ... MemUsed after unloading %d bytes. */

#define STR_UNLOAD_BEFORE str_Unloading_Samplebank_s_MemUsed_before_unloading
#define STR_UNLOAD_AFTER str_Finished_unloading_Samplebank_s_MemUsed_after_un
#endif

/* ADDRESS: GOLD 0x00426ba0 */
/* ADDRESS: GOLDTL 0x004230e0 */
/* ADDRESS: GOLDDETL 0x0041fe90 */
/* ADDRESS: GOLDDE 0x00426ba0 */
int sb_ReleaseSampleBank(char* bank_to_release)
{
	struct {
		int sample_index;
		char* file_path;
	} release;
	SB_SAMPLE_BANK* bank;
	SB_SAMPLE_BANK* previous_bank;
	SB_BANK_SAMPLE_SLOT* sample_slot;
	VOICE_ENTRY* voice;
	int result;
	int references_left;
	int voice_index;
	SB_SAMPLE_BLOCK_HEADER* loaded_payload;

	result = 0;
	previous_bank = 0;
	if (sb_WaveDriver == 0) {
		return 1;
	}
	if (MemUsed == 0 || bank_to_release == 0) {
		result = -1;
		goto done;
	}
	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	if (bank == 0) {
		goto done;
	}
	do {
		if ((char*) bank == bank_to_release) {
			goto found;
		}
		previous_bank = bank;
		bank = bank->next_bank;
	} while (bank != 0);
	goto done;
found:
	references_left = --(bank->reference_count);
	if (references_left > 0) {
		goto done;
	}
	if (previous_bank != 0) {
		previous_bank->next_bank = bank->next_bank;
	}
	else {
		sb_BankListHead = (char*) bank->next_bank;
	}
	release.file_path = ((SB_SAMPLE_BANK*) bank_to_release)->file_path;
	sprintf(SB_LOG_BUF, STR_UNLOAD_BEFORE, release.file_path, MemUsed);
	release.sample_index = 0;
	if (bank->sample_count > 0) {
		do {
			loaded_payload = bank->sample_slots[release.sample_index].loaded_payload;
			sample_slot = &bank->sample_slots[release.sample_index];
			if (loaded_payload != 0) {
				voice_index = 0;
				voice = sb_FindVoiceBySample((int) sample_slot, &voice_index);
				while (voice != 0) {
					sb_StopVoice(voice, 0);
					voice->sample = 0;
					voice_index++;
					voice = sb_FindVoiceBySample((int) &bank->sample_slots[release.sample_index], &voice_index);
				}
				if (bank->sample_slots[release.sample_index].sample_type == 1) {
					MemUsed += -(int) sizeof(SB_SAMPLE_BLOCK_HEADER) -
							   bank->sample_slots[release.sample_index].loaded_payload->sample_size_or_entries.s32;
				}
				else {
					MemUsed += -(int) sizeof(SB_SAMPLE_BLOCK_HEADER) -
							   bank->sample_slots[release.sample_index].loaded_payload->sample_data_or_group_size.s32;
				}
				m_FreeTracked((int) bank->sample_slots[release.sample_index].loaded_payload);
				bank->sample_slots[release.sample_index].loaded_payload = 0;
				bank->sample_slots[release.sample_index].loaded_payload = 0;
			}
			release.sample_index++;
		} while (release.sample_index < bank->sample_count);
	}
	MemUsed -= (int) sizeof(SB_SAMPLE_BANK) + bank->sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT);
	sprintf(SB_LOG_BUF, STR_UNLOAD_AFTER, release.file_path, MemUsed);
	m_FreeTracked((int) bank);
done:
	return result;
}

/* ADDRESS: GOLDTL 0x004232f0 */
/* ADDRESS: GOLDDETL 0x004200a0 */
/* ADDRESS: GOLD 0x00426db0 */
/* ADDRESS: GOLDDE 0x00426db0 */
void snd_ReleaseAllSampleBanks(void)
{
	SB_SAMPLE_BANK* bank;
	SB_BANK_SAMPLE_SLOT* sample_slot;
	VOICE_ENTRY* voice;
	SB_SAMPLE_BANK* next_bank;
	int sample_index;
	int voice_index;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (MemUsed == 0) {
		return;
	}
	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	while (bank != 0) {
		bank->reference_count = 0;
		sample_index = 0;
		if (bank->sample_count > 0) {
			do {
				sample_slot = &bank->sample_slots[sample_index];
				if (sample_slot->loaded_payload != 0) {
					voice_index = 0;
					voice = sb_FindVoiceBySample((int) sample_slot, &voice_index);
					while (voice != 0) {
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
						MemUsed += -(int) sizeof(SB_SAMPLE_BLOCK_HEADER) -
								   bank->sample_slots[sample_index].loaded_payload->sample_data_or_group_size.s32;
					}
					m_FreeTracked((int) bank->sample_slots[sample_index].loaded_payload);
					bank->sample_slots[sample_index].loaded_payload = 0;
					bank->sample_slots[sample_index].loaded_payload = 0;
				}
				sample_index++;
			} while (sample_index < bank->sample_count);
		}
		next_bank = bank->next_bank;
		MemUsed += -(int) sizeof(SB_SAMPLE_BANK) - bank->sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT);
		m_FreeTracked((int) bank);
		bank = next_bank;
	}
	sb_BankListHead = 0;
}
