#include "Develop/Units/Msx/msx.h"
#include "Develop/client_types.h"
typedef SOUND_VOICE VOICE_ENTRY;

extern char* sb_Voices;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004262f0 */
/* ADDRESS: GOLDTL 0x00422760 */
/* ADDRESS: GOLDDE 0x0041f5e0 */
VOICE_ENTRY* sb_FindVoiceBySample(int key, int* idx)
{
	VOICE_ENTRY* result = 0;
	VOICE_ENTRY* voices;
	int i;
	int count;

	if (sb_WaveDriver == 0) {
		return &(*(VOICE_ENTRY*) &sb_DummyVoice);
	}
	voices = ((VOICE_ENTRY*) sb_Voices);
	if (voices != 0) {
		count = sb_VoiceCount;
		for (i = *idx; i < count; i++) {
			if ((int) voices[i].sample == key) {
				*idx = i;
				result = &voices[i];
				break;
			}
		}
	}
	return result;
}

#if defined(REBREW_GOLD)
#define SB_UNUSED_FALLBACK ((char*) 0x01460a60)
#elif defined(REBREW_GOLDDE)
#define SB_UNUSED_FALLBACK ((char*) 0x01470b20)
#else
#define SB_UNUSED_FALLBACK ((char*) 0x014cbc20)
#endif

/* ADDRESS: GOLDTL 0x004227c0 */
/* ADDRESS: GOLDDE 0x0041f640 */
/* ADDRESS: GOLD 0x00426350 */
char* sb_FindOldestUnusedSample(void)
{
	char* sample_bank;
	char* selected_sample_slot;
	char* sample_cursor;
	char* p;
	int slot_index;
	int remaining_slots;
	int voice_index;

	sample_bank = sb_BankListHead;
	selected_sample_slot = 0;
	if (sb_WaveDriver == 0) {
		return SB_UNUSED_FALLBACK;
	}
	while (sample_bank != 0) {
		slot_index = 0;
		if (selected_sample_slot == 0 && *(int*) (sample_bank + 0x134) > 0) {
			sample_cursor = (char*) (*(int*) (sample_bank + 0x138) + 0x38);
			do {
				if (*(int*) sample_cursor != 0) {
					selected_sample_slot = (char*) (*(int*) (sample_bank + 0x138) + slot_index * 0x40);
					break;
				}
				slot_index++;
				sample_cursor += 0x40;
			} while (slot_index < *(int*) (sample_bank + 0x134));
		}
		remaining_slots = *(int*) (sample_bank + 0x134);
		if (slot_index < remaining_slots) {
			sample_cursor = (char*) (*(int*) (sample_bank + 0x138) + slot_index * 0x40);
			remaining_slots -= slot_index;
			do {
				if (*(int*) (selected_sample_slot + 0x3c) > *(int*) (sample_cursor + 0x3c) &&
					*(int*) (sample_cursor + 0x38) != 0) {
					selected_sample_slot = sample_cursor;
				}
				sample_cursor += 0x40;
				remaining_slots--;
			} while (remaining_slots != 0);
		}
		sample_bank = *(char**) (sample_bank + 0x13c);
	}
	if (selected_sample_slot != 0) {
		voice_index = 0;
		p = (char*) sb_FindVoiceBySample((int) selected_sample_slot, &voice_index);
		if (p != 0) {
			do {
				if (msx_GetSampleStatus(*(int*) p) == 4 || (*(int*) (p + 0x14) | 0x10) != 0) {
					selected_sample_slot = 0;
					break;
				}
				*(void**) (p + 4) = 0;
				voice_index++;
				p = (char*) sb_FindVoiceBySample((int) selected_sample_slot, &voice_index);
			} while (p != 0);
		}
	}
	return selected_sample_slot;
}

/* SIZE 0x40 */
typedef struct SB_BANK_SAMPLE_SLOT {
	unsigned int bank_file_offset;
	char sample_name[0x32];
	unsigned char sample_type;
	char pad_37;
	int* loaded_payload;
	int last_play_tick;
} SB_BANK_SAMPLE_SLOT;

typedef struct SB_SAMPLE_BANK SB_SAMPLE_BANK;

/* SIZE 0x144 */
struct SB_SAMPLE_BANK {
	char bank_name[0x32];
	char file_path[0x100];
	char pad132[2];
	int sample_count;
	SB_BANK_SAMPLE_SLOT* sample_slots;
	SB_SAMPLE_BANK* next_bank;
	int reference_count;
};

void m_FreeTracked(int);
void sb_StopVoice(void*, int);

#ifndef REBREW_GOLD
#include <stdio.h>
extern char sb_LogBuffer[256];
extern char str_Unloading_Samplebank_s_MemUsed_before_unloading
	[]; /* Unloading Samplebank %s ... MemUsed before unloading %d bytes. */
extern char str_Finished_unloading_Samplebank_s_MemUsed_after_un
	[]; /* Finished unloading Samplebank %s ... MemUsed after unloading %d bytes. */

#define SB_LOG_BUF sb_LogBuffer
#define STR_UNLOAD_BEFORE str_Unloading_Samplebank_s_MemUsed_before_unloading
#define STR_UNLOAD_AFTER str_Finished_unloading_Samplebank_s_MemUsed_after_un

/* ADDRESS: GOLDTL 0x004230e0 */
/* ADDRESS: GOLDDE 0x0041fe90 */
int sb_ReleaseSampleBank(char* bankToRelease)
{
	int sample_index;
	char* bank;
	char* prev;
	char* file_path;
	char* voice;
	int result;
	int references_left;
	int voice_index;
	char* loaded_payload;

	result = 0;
	prev = 0;
	if (sb_WaveDriver == 0) {
		return 1;
	}
	if (MemUsed == 0 || bankToRelease == 0) {
		result = -1;
		goto done;
	}
	bank = sb_BankListHead;
	if (bank == 0) {
		goto done;
	}
	do {
		if (bank == bankToRelease) {
			goto found;
		}
		prev = bank;
		bank = *(char**) (bank + 0x13c);
	} while (bank != 0);
	goto done;
found:
	references_left = --(*(int*) (bank + 0x140));
	if (references_left > 0) {
		goto done;
	}
	if (prev != 0) {
		*(char**) (prev + 0x13c) = *(char**) (bank + 0x13c);
	}
	else {
		sb_BankListHead = *(char**) (bank + 0x13c);
	}
	file_path = ((SB_SAMPLE_BANK*) bankToRelease)->file_path;
	sprintf(SB_LOG_BUF, STR_UNLOAD_BEFORE, file_path, MemUsed);
	sample_index = 0;
	if (*(int*) (bank + 0x134) > 0) {
		do {
			loaded_payload = *(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38);
			prev = *(char**) (bank + 0x138) + sample_index * 0x40;
			if (loaded_payload != 0) {
				voice_index = 0;
				voice = (char*) sb_FindVoiceBySample((int) prev, &voice_index);
				while (voice != 0) {
					sb_StopVoice(voice, 0);
					*(int*) (voice + 4) = 0;
					voice = (char*) sb_FindVoiceBySample(
						(int) (*(char**) (bank + 0x138) + sample_index * 0x40 + (voice_index++, 0)),
						&voice_index
					);
				}
				if (*(*(char**) (bank + 0x138) + sample_index * 0x40 + 0x36) == 1) {
					MemUsed += -12 - *(int*) (*(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) + 4);
				}
				else {
					MemUsed += -12 - *(int*) (*(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) + 8);
				}
				m_FreeTracked((int) *(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38));
				*(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) = 0;
				*(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) = 0;
			}
			sample_index++;
		} while (sample_index < *(int*) (bank + 0x134));
	}
	MemUsed -= 0x144 + *(int*) (bank + 0x134) * 0x40;
	sprintf(SB_LOG_BUF, STR_UNLOAD_AFTER, file_path, MemUsed);
	m_FreeTracked((int) bank);
done:
	return result;
}
#endif

/* ADDRESS: GOLDTL 0x004232f0 */
/* ADDRESS: GOLDDE 0x004200a0 */
/* ADDRESS: GOLD 0x00426db0 */
void snd_ReleaseAllSampleBanks(void)
{
	SB_SAMPLE_BANK* bank;
	SB_BANK_SAMPLE_SLOT* sample_slot;
	char* p;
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
					p = (char*) sb_FindVoiceBySample((int) sample_slot, &voice_index);
					while (p != 0) {
						sb_StopVoice(p, 0);
						voice_index++;
						*(int*) (p + 4) = 0;
						p = (char*) sb_FindVoiceBySample((int) &bank->sample_slots[sample_index], &voice_index);
					}
					if (bank->sample_slots[sample_index].sample_type == 1) {
						MemUsed += -12 - *(int*) ((char*) bank->sample_slots[sample_index].loaded_payload + 4);
					}
					else {
						MemUsed += -12 - *(int*) ((char*) bank->sample_slots[sample_index].loaded_payload + 8);
					}
					m_FreeTracked((int) bank->sample_slots[sample_index].loaded_payload);
					bank->sample_slots[sample_index].loaded_payload = 0;
					bank->sample_slots[sample_index].loaded_payload = 0;
				}
				sample_index++;
			} while (sample_index < bank->sample_count);
		}
		p = (char*) bank->next_bank;
		MemUsed += -0x144 - bank->sample_count * 0x40;
		m_FreeTracked((int) bank);
		bank = (SB_SAMPLE_BANK*) p;
	}
	sb_BankListHead = 0;
}
