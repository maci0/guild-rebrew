/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"
#include "Develop/Units/Msx/sb_sample_bank.h"
#include "Develop/Units/Msx/sb_sample_bank_path.h"

#if defined(REBREW_GOLD)
#include "Develop/Units/Msx/msx_handle_ops.h"
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include "Develop/Units/Msx/sbs_sample_entry.h"
#include "Develop/Units/Msx/sbs_set_record.h"
#endif
#include "Develop/Units/m_alloc/m_alloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "Develop/client_types.h"
/* clang-format on */

#define SB_UNUSED_FALLBACK ((char*) sb_UnusedVoice)
#define SB_LOG_BUF sb_LogBuffer
#define STR_UNLOAD_BEFORE "Unloading Samplebank %s ... MemUsed before unloading %d bytes."
#define STR_UNLOAD_AFTER "Finished unloading Samplebank %s ... MemUsed after unloading %d bytes."

typedef SOUND_VOICE VOICE_FADE_STATE;

typedef SOUND_VOICE Voice;

typedef SOUND_VOICE VOICE_ENTRY;

extern char* sb_DummyVoice_sample;
extern char sb_VoicePoolBase[];
int msx_AllocateSampleHandle(int h, char* slot);

#if !defined(REBREW_GOLD)
extern void msx_SetSampleVolume(int sampleHandle, int volume);
#endif
Voice* sb_AllocVoice(void);

#if !defined(REBREW_GOLD)
void msx_SetSamplePan(int sample_handle, int value);
void msx_SetSampleLoopCount(int sample_handle, int value);
#endif
extern char sb_UnusedVoice[64];

#if !defined(REBREW_GOLD)
void msx_InitSample(int sample_handle);
#endif

#if defined(REBREW_GOLD)
void msx_StartSamplePlayback(int sampleHandle);
#endif

#if !defined(REBREW_GOLD)
void msx_StartSample(int sampleHandle);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char* sbs_FindRootSample(char* sample_name);
int sbs_DestroySB(void);
char* sbs_FindSet(char*);
long sbs_GetFileSize(char* path);
int* sbs_GetLastRootSample(void);
int sbs_GetAudioFormat(char*);
int sbs_FreeSampleBank(char* set_name);
int sbs_UnloadSoundBanks(char* sample_name);
#endif
SB_BANK_SAMPLE_SLOT* sb_FindSampleByName(SB_SAMPLE_BANK* bank, const char* name);
int sb_LoadEntry(char* sample_bank, SB_BANK_SAMPLE_SLOT* sample_slot);
int sb_StartVoice(int* voice, int fadeIn, int loopLimit);
void sb_StopVoice(int* voice, int fade);

int sb_SampleFadeDuration = 3000;
int sb_StopAllFadeDuration = 3000;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char* sbs_BankManager = 0;
int sbs_BankCount = 0;
#endif
int sb_MaxSampleMemory = 0;
int MemUsed = 0;
char* sb_BankListHead = 0;
int sb_WaveDriver = 0;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void* sbs_ActivePreviewSample = 0;
void* sbs_PreviewSampleData = 0;
#endif
char sb_SampleBasePath[256] = {0};
char* sb_Voices = 0;
int sb_VoiceCount = 0;
int sb_VoicesFadingOut = 0;
char sb_NullSampleBank[324];
char sb_LogBuffer[256];
SOUND_VOICE sb_DummyVoice;
char* sb_DummyVoice_sample;
char sb_UnusedVoice[64];

/* ADDRESS: GOLD 0x00425bc0 */
/* ADDRESS: GOLDTL 0x00421fe0 */
/* ADDRESS: GOLDDETL 0x0041eeb0 */
/* ADDRESS: GOLDDE 0x00425bc0 */
int sb_Init(int id, int count, int channels, int bits, int rate)
{
	int r;
	int i;
	int n;

	r = 0;
	if (sb_WaveDriver != 0) {
		goto fail;
	}
	sb_DummyVoice_sample = sb_VoicePoolBase;
	if (msx_OpenDigOutput(&sb_WaveDriver, channels, bits, rate) != 0) {
		goto fail;
	}
	sb_MaxSampleMemory = id;
	if (id == 0) {
		sb_MaxSampleMemory = 0x1fffcc;
	}
	sb_VoiceCount = count;
	sb_Voices = m_alloc(count * 0x30, "sb_Init");
	if (sb_Voices != 0) {
		n = sb_VoiceCount * 0x30;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (sb_Voices);
			int fill_len_ = (int) (n);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, sb_Voices   ; edi = destination
			mov ebx, n           ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		for (i = 0; i < sb_VoiceCount; i++) {
			if (msx_AllocateSampleHandle(sb_WaveDriver, sb_Voices + i * 0x30) == -1) {
				r = -1;
			}
		}
		srand(time(0));
		sprintf(sb_LogBuffer, "sblib successfully initialzied ! May use %d bytes of memory", id);
		return r;
	}
fail:
	return -1;
}

/* ADDRESS: GOLDDETL 0x0041efd0 */
/* ADDRESS: GOLDDE 0x00425ce0 */
void d3snd_Shutdown(void)
{
	snd_ReleaseAllSampleBanks();
	if ((*(int*) &sb_Voices) != 0) {
		m_FreeTracked((*(int*) &sb_Voices));
		(*(int*) &sb_Voices) = 0;
	}
	if (sb_WaveDriver != 0) {
		msx_ReleaseWaveDriver((int*) sb_WaveDriver);
		sb_WaveDriver = 0;
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00422140 */
void msx_SetSampleFadeDuration(int value)
{
	sb_SampleFadeDuration = value;
}

#endif
#if defined(REBREW_GOLD)
#define msx_SetSampleVolume ((void (*)(int, int)) msx_SetSampleVolume)
#endif
/* ADDRESS: GOLDTL 0x00422150 */
/* ADDRESS: GOLDDETL 0x0041f010 */
/* ADDRESS: GOLD 0x00425d20 */
/* ADDRESS: GOLDDE 0x00425d20 */
void sb_UpdateVoices(void)
{
	int current_tick;
	VOICE_FADE_STATE* voice_state;
	int voice_index;
	unsigned int value;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (sb_VoicesFadingOut == 0) {
		if (sb_SampleFadeDuration == 0) {
			return;
		}
		current_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		voice_index = 0;
		if (sb_VoiceCount <= 0) {
			return;
		}
		do {
			voice_state = &((VOICE_FADE_STATE*) sb_Voices)[voice_index];
			if (voice_state->sample != 0) {
				if (voice_state->playback_flags & 0x10) {
					((SB_BANK_SAMPLE_SLOT*) voice_state->sample)->last_play_tick = current_tick;
					voice_state->last_start_tick = current_tick;
				}
				if (msx_GetSampleStatus(voice_state->sample_handle) == 4) {
					if (voice_state->playback_flags & 3) {
						if ((unsigned int) (current_tick - voice_state->fade_start_tick) <
							(unsigned int) sb_SampleFadeDuration) {
							if (voice_state->playback_flags & 1) {
								msx_SetSampleVolume(
									voice_state->sample_handle,
									((float) (unsigned int) (current_tick - voice_state->fade_start_tick) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voice_state->vol)
								);
							}
							else {
								msx_SetSampleVolume(
									voice_state->sample_handle,
									((float) (unsigned int) (voice_state->fade_start_tick - current_tick +
															 sb_SampleFadeDuration) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voice_state->vol)
								);
							}
						}
						else if (voice_state->playback_flags & 2) {
							msx_EndSample(voice_state->sample_handle);
							value = voice_state->playback_flags | 8;
							*(volatile int*) &voice_state->playback_flags = value;
							voice_state->fade_start_tick = 0;
							voice_state->playback_flags = voice_state->playback_flags & ~3;
						}
						else {
							msx_SetSampleVolume(voice_state->sample_handle, voice_state->vol);
							voice_state->playback_flags = voice_state->playback_flags & ~3;
							voice_state->fade_start_tick = 0;
						}
					}
				}
				else if (
					voice_state->repeat_interval != 0 && voice_state->loop_count != 1 &&
					(voice_state->playback_flags & 0xe) == 0
				) {
					if (voice_state->repeat_start_tick != 0) {
						if ((unsigned int) (voice_state->repeat_start_tick + voice_state->repeat_interval) <
							(unsigned int) (gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks)) {
							if (voice_state->loop_count != 0) {
								voice_state->loop_count--;
							}
							sb_StartVoice(voice_state, 0, voice_state->repeat_interval);
						}
					}
					else {
						voice_state->repeat_start_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					}
				}
				else if (voice_state->callback != 0) {
					voice_state->callback(voice_state);
					voice_state->callback = 0;
				}
			}
			voice_index++;
		} while (voice_index < sb_VoiceCount);
	}
	else {
		current_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		voice_index = 0;
		value = 1;
		if (sb_VoiceCount > 0) {
			do {
				voice_state = &((VOICE_FADE_STATE*) sb_Voices)[voice_index];
				if (voice_state->sample != 0 && msx_GetSampleStatus(voice_state->sample_handle) == 4) {
					value = 0;
					current_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					if ((unsigned int) (current_tick - voice_state->fade_start_tick) <
						(unsigned int) sb_StopAllFadeDuration) {
						msx_SetSampleVolume(
							voice_state->sample_handle,
							((float) (unsigned int) (current_tick - voice_state->fade_start_tick) /
							 (unsigned int) sb_StopAllFadeDuration * (unsigned int) voice_state->vol)
						);
					}
					else {
						sb_StopVoice(voice_state, 0);
					}
				}
				voice_index++;
			} while (voice_index < sb_VoiceCount);
		}
		sb_VoicesFadingOut = value == 0 ? 1 : 0;
	}
}
#if defined(REBREW_GOLD)
#undef msx_SetSampleVolume
#endif

#if defined(REBREW_GOLD)
#define msx_SetSampleVolume ((void (*)(int, int)) msx_SetSampleVolume)
#endif
#if defined(REBREW_GOLD)
#define msx_SetSamplePan ((void (*)(int, int)) msx_SetSamplePan)
#endif
#if defined(REBREW_GOLD)
#define msx_SetSampleLoopCount ((void (*)(int, int)) msx_SetSampleLoopCount)
#endif
/* ADDRESS: GOLDDETL 0x0041f320 */
/* ADDRESS: GOLD 0x00426030 */
/* ADDRESS: GOLDTL 0x00422460 */
/* ADDRESS: GOLDDE 0x00426030 */
Voice* sb_PrepareVoice(int bank_address, int sample_name_address)
{
	Voice* voice;

	if (sb_WaveDriver != 0) {
		voice = sb_AllocVoice();
		if (voice != 0) {
			voice->sample = sb_FindSampleByName(bank_address, sample_name_address);
			if (voice->sample != 0) {
				voice->callback = 0;
				voice->loop_count = 1;
				voice->pan = abs(0x7f) / 2;
				voice->vol = 0x7f;
				msx_SetSampleVolume(voice->sample_handle, 0x7f);
				msx_SetSamplePan(voice->sample_handle, voice->pan);
				msx_SetSampleLoopCount(voice->sample_handle, voice->loop_count);
			}
			else {
				voice = 0;
			}
		}
		return voice;
	}
	return &sb_DummyVoice;
}
#if defined(REBREW_GOLD)
#undef msx_SetSampleLoopCount
#endif
#if defined(REBREW_GOLD)
#undef msx_SetSamplePan
#endif
#if defined(REBREW_GOLD)
#undef msx_SetSampleVolume
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x004224f0 */
void sb_ResetVoice(int* voice)
{
	SOUND_VOICE* voice_state;
	if (sb_WaveDriver != 0 && voice != 0) {
		voice_state = (SOUND_VOICE*) voice;
		msx_StopSample(voice_state->sample_handle);
		voice_state->last_start_tick = 0;
		voice_state->vol = 0x7f;
		voice_state->pan = 0x3f;
	}
}

#endif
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
			if (strnicmp(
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

/* d3snd_SetVoiceFlag0x10 -- if(b) a[5] |= 0x10; else a[5] &= ~0x10. */
/* ADDRESS: GOLDTL 0x004225e0 */
/* ADDRESS: GOLDDETL 0x0041f460 */
/* ADDRESS: GOLDDE 0x00426170 */
void d3snd_SetVoiceFlag0x10(int* a, int b)
{
	if (b != 0) {
		a[5] |= 0x10;
	}
	else {
		a[5] &= ~0x10;
	}
}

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

/* ADDRESS: GOLDDETL 0x0041f530 */
/* ADDRESS: GOLD 0x00426240 */
/* ADDRESS: GOLDTL 0x004226b0 */
/* ADDRESS: GOLDDE 0x00426240 */
void sb_SetSampleBasePath(char* path)
{
	if (path != 0) {
		strcpy(sb_SampleBasePath, path);
		if (path[strlen(path) - 1] != '\\') {
			strcat(sb_SampleBasePath, "\\");
		}
	}
}

/* ADDRESS: GOLDDETL 0x0041f580 */
/* ADDRESS: GOLD 0x00426290 */
/* ADDRESS: GOLDTL 0x00422700 */
/* ADDRESS: GOLDDE 0x00426290 */
int* sb_FindBankByName(int bank_name)
{
	SB_SAMPLE_BANK* bank;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	while (bank != 0) {
		if (strnicmp(bank->bank_name, (const char*) bank_name, sizeof(bank->bank_name)) == 0) {
			break;
		}
		bank = bank->next_bank;
	}
	return (int*) bank;
}

/* ADDRESS: GOLDDETL 0x0041f5b0 */
/* ADDRESS: GOLD 0x004262c0 */
/* ADDRESS: GOLDTL 0x00422730 */
/* ADDRESS: GOLDDE 0x004262c0 */
int* sb_FindBankByPath(int path_fragment)
{
	SB_SAMPLE_BANK* bank;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	while (bank != 0) {
		if (strstr(bank->file_path, (char*) path_fragment) != 0) {
			break;
		}
		bank = bank->next_bank;
	}
	return (int*) bank;
}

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

/* ADDRESS: GOLDDETL 0x0041f740 */
/* ADDRESS: GOLD 0x00426450 */
/* ADDRESS: GOLDTL 0x004228c0 */
/* ADDRESS: GOLDDE 0x00426450 */
char* sb_FindSampleBank(char* sample_slot)
{
	SB_SAMPLE_BANK* bank;
	int sample_index;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	if (sb_WaveDriver == 0) {
		return sb_NullSampleBank;
	}
	for (; bank != 0; bank = bank->next_bank) {
		for (sample_index = 0; sample_index < bank->sample_count; sample_index++) {
			if ((char*) &bank->sample_slots[sample_index] == sample_slot) {
				return (char*) bank;
			}
		}
	}
	return (char*) bank;
}

/* ADDRESS: GOLDDETL 0x0041f790 */
/* ADDRESS: GOLD 0x004264a0 */
/* ADDRESS: GOLDTL 0x00422910 */
/* ADDRESS: GOLDDE 0x004264a0 */
int sb_EnsureSampleMemory(int required_bytes)
{
	SB_BANK_SAMPLE_SLOT* sample_slot;

	while (sb_MaxSampleMemory - MemUsed < required_bytes) {
		sample_slot = (SB_BANK_SAMPLE_SLOT*) sb_FindOldestUnusedSample();
		if (sample_slot != 0) {
			if (sample_slot->loaded_payload == 0) {
				return -1;
			}
			if (sample_slot->sample_type == 1) {
				MemUsed +=
					-(int) sizeof(SB_SAMPLE_BLOCK_HEADER) - sample_slot->loaded_payload->sample_size_or_entries.s32;
			}
			else {
				MemUsed +=
					-(int) sizeof(SB_SAMPLE_BLOCK_HEADER) - sample_slot->loaded_payload->sample_data_or_group_size.s32;
			}
			m_FreeTracked(sample_slot->loaded_payload);
			sample_slot->loaded_payload = 0;
		}
		else if (sb_MaxSampleMemory - MemUsed < required_bytes) {
			return -1;
		}
	}
	return 0;
}

#if defined(REBREW_GOLD)
#define msx_InitSample ((void (*)(int)) msx_InitSample)
#endif
/* ADDRESS: GOLDDETL 0x0041f830 */
/* ADDRESS: GOLD 0x00426540 */
/* ADDRESS: GOLDTL 0x004229b0 */
/* ADDRESS: GOLDDE 0x00426540 */
Voice* sb_AllocVoice(void)
{
	Voice* oldest_available_voice;
	int voice_index;

	oldest_available_voice = 0;
	if (sb_WaveDriver == 0) {
		return &sb_DummyVoice;
	}
	if (((Voice*) sb_Voices) != 0) {
		for (voice_index = 0; voice_index < sb_VoiceCount; voice_index++) {
			if (msx_GetSampleStatus(((Voice*) sb_Voices)[voice_index].sample_handle) != 4 &&
				(((Voice*) sb_Voices)[voice_index].playback_flags & 0x10) == 0) {
				oldest_available_voice = &((Voice*) sb_Voices)[voice_index++];
				break;
			}
		}
		if (oldest_available_voice != 0) {
			for (; voice_index < sb_VoiceCount; voice_index++) {
				if (((Voice*) sb_Voices)[voice_index].last_start_tick < oldest_available_voice->last_start_tick &&
					msx_GetSampleStatus(((Voice*) sb_Voices)[voice_index].sample_handle) != 4 &&
					(((Voice*) sb_Voices)[voice_index].playback_flags & 0x10) == 0) {
					oldest_available_voice = &((Voice*) sb_Voices)[voice_index];
				}
			}
			msx_InitSample(oldest_available_voice->sample_handle);
			oldest_available_voice->playback_flags = 0;
			oldest_available_voice->repeat_interval = 0;
			oldest_available_voice->loop_count = 1;
		}
	}
	return oldest_available_voice;
}
#if defined(REBREW_GOLD)
#undef msx_InitSample
#endif

/* ADDRESS: GOLD 0x00426630 */
/* ADDRESS: GOLDTL 0x00422aa0 */
/* ADDRESS: GOLDDETL 0x0041f920 */
/* ADDRESS: GOLDDE 0x00426630 */
char* sb_GetLastBank(void)
{
	SB_SAMPLE_BANK* bank;

	bank = (SB_SAMPLE_BANK*) sb_BankListHead;
	if (sb_WaveDriver == 0) {
		return sb_NullSampleBank;
	}
	if (bank != 0) {
		while (bank->next_bank != 0) {
			bank = bank->next_bank;
		}
	}
	return (char*) bank;
}

#if defined(REBREW_GOLD)
/* DATA TODO: 0x633190 (sample mem limit), 0x633194 (MemUsed), 0x1460920 (log buffer) */
/* ADDRESS: GOLD 0x00426660 */
/* ADDRESS: GOLDDE 0x00426660 */
int sb_LoadEntry(char* sample_bank, SB_BANK_SAMPLE_SLOT* sample_slot)
{
	FILE* bank_file;
	SB_SAMPLE_BLOCK_HEADER single_sample_header;
	SB_SAMPLE_BLOCK_HEADER variation_group_header;
	SB_SAMPLE_BLOCK_HEADER* loaded_block;
	int result;
	int variation_index;
	int payload_offset;

	loaded_block = 0;
	payload_offset = 0;
	result = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	if (sample_slot->loaded_payload == 0 && sample_bank != 0) {
		bank_file = fopen(((SB_SAMPLE_BANK_PATH_VIEW*) sample_bank)->file_path, "rb");
		if (bank_file != 0) {
			if (fseek(bank_file, sample_slot->bank_file_offset, 0) == 0) {
				if (sample_slot->sample_type == 1) {
					if (fread(&single_sample_header, sizeof(single_sample_header), 1, bank_file) == 1) {
						if (sb_MaxSampleMemory - MemUsed <
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
							sb_EnsureSampleMemory(
								single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
							);
						}
						loaded_block = m_alloc(
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
							"sb_LoadEntry"
						);
						if (loaded_block != 0) {
							loaded_block->type_or_variation_count.u8 = single_sample_header.type_or_variation_count.u8;
							loaded_block->sample_size_or_entries.s32 = single_sample_header.sample_size_or_entries.s32;
							loaded_block->sample_data_or_group_size.vp =
								(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							if (fread(
									loaded_block->sample_data_or_group_size.vp,
									loaded_block->sample_size_or_entries.s32,
									1,
									bank_file
								) == 1) {
								sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += single_sample_header.sample_size_or_entries.s32 +
										   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							}
							else {
								m_FreeTracked(loaded_block);
								loaded_block = 0;
								result = -1;
							}
						}
						else {
							sprintf(
								sb_LogBuffer,
								"sb_LoadEntry: m_alloc schlug fehl f\xfcr %s",
								sample_slot->sample_name
							);
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else if (
					sample_slot->sample_type == 2 &&
					fread(&variation_group_header, sizeof(variation_group_header), 1, bank_file) == 1
				) {
					if (sb_MaxSampleMemory - MemUsed <
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
						result = sb_EnsureSampleMemory(
							variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
						);
					}
					loaded_block = m_alloc(
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
						"sb_LoadEntry"
					);
					if (loaded_block != 0) {
						loaded_block->type_or_variation_count.s32 = variation_group_header.type_or_variation_count.s32;
						loaded_block->sample_data_or_group_size.s32 =
							variation_group_header.sample_data_or_group_size.s32;
						loaded_block->sample_size_or_entries.vp =
							(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
						if (fread(
								loaded_block->sample_size_or_entries.vp,
								loaded_block->sample_data_or_group_size.s32,
								1,
								bank_file
							) == 1) {
							for (variation_index = 0; variation_index < loaded_block->type_or_variation_count.s32;
								 variation_index++) {
								((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
									.sample_data_or_group_size.s32 =
									loaded_block->sample_size_or_entries.s32 +
									loaded_block->type_or_variation_count.s32 * (int) sizeof(SB_SAMPLE_BLOCK_HEADER) +
									payload_offset;
								payload_offset +=
									((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
										.sample_size_or_entries.s32;
							}
							MemUsed += variation_group_header.sample_data_or_group_size.s32 +
									   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
							sprintf(
								sb_LogBuffer,
								"Variation %s loaded ! MemUsed is now %d bytes.",
								sample_slot->sample_name,
								MemUsed
							);
						}
						else {
							m_FreeTracked(loaded_block);
							loaded_block = 0;
							result = -1;
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else {
					result = -1;
				}
			}
			else {
				result = -1;
			}
			fclose(bank_file);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00422ad0 */
/* ADDRESS: GOLDDETL 0x0041f950 */
int sb_LoadEntry(char* sample_bank, SB_BANK_SAMPLE_SLOT* sample_slot)
{
	FILE* bank_file;
	SB_SAMPLE_BLOCK_HEADER single_sample_header;
	SB_SAMPLE_BLOCK_HEADER variation_group_header;
	SB_SAMPLE_BLOCK_HEADER* loaded_block;
	int result;
	int variation_index;
	int payload_offset;

	loaded_block = 0;
	payload_offset = 0;
	result = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	if (sample_slot->loaded_payload == 0 && sample_bank != 0) {
		bank_file = fopen(((SB_SAMPLE_BANK_PATH_VIEW*) sample_bank)->file_path, "rb");
		if (bank_file != 0) {
			if (fseek(bank_file, sample_slot->bank_file_offset, 0) == 0) {
				if (sample_slot->sample_type == 1) {
					if (fread(&single_sample_header, sizeof(single_sample_header), 1, bank_file) == 1) {
						if (sb_MaxSampleMemory - MemUsed <
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
							sb_EnsureSampleMemory(
								single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
							);
						}
						loaded_block = m_alloc(
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
							"sb_LoadEntry"
						);
						if (loaded_block != 0) {
							loaded_block->type_or_variation_count.u8 = single_sample_header.type_or_variation_count.u8;
							loaded_block->sample_size_or_entries.s32 = single_sample_header.sample_size_or_entries.s32;
							loaded_block->sample_data_or_group_size.vp =
								(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							if (fread(
									loaded_block->sample_data_or_group_size.vp,
									loaded_block->sample_size_or_entries.s32,
									1,
									bank_file
								) == 1) {
								sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += single_sample_header.sample_size_or_entries.s32 +
										   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							}
							else {
								m_FreeTracked(loaded_block);
								loaded_block = 0;
								result = -1;
							}
						}
						else {
							sprintf(
								sb_LogBuffer,
								"sb_LoadEntry: m_alloc schlug fehl f\xfcr %s",
								sample_slot->sample_name
							);
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else if (
					sample_slot->sample_type == 2 &&
					fread(&variation_group_header, sizeof(variation_group_header), 1, bank_file) == 1
				) {
					if (sb_MaxSampleMemory - MemUsed <
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
						result = sb_EnsureSampleMemory(
							variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
						);
					}
					loaded_block = m_alloc(
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
						"sb_LoadEntry"
					);
					if (loaded_block != 0) {
						loaded_block->type_or_variation_count.s32 = variation_group_header.type_or_variation_count.s32;
						loaded_block->sample_data_or_group_size.s32 =
							variation_group_header.sample_data_or_group_size.s32;
						loaded_block->sample_size_or_entries.vp =
							(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
						if (fread(
								loaded_block->sample_size_or_entries.vp,
								loaded_block->sample_data_or_group_size.s32,
								1,
								bank_file
							) == 1) {
							for (variation_index = 0; variation_index < loaded_block->type_or_variation_count.s32;
								 variation_index++) {
								((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
									.sample_data_or_group_size.s32 =
									loaded_block->sample_size_or_entries.s32 +
									loaded_block->type_or_variation_count.s32 * (int) sizeof(SB_SAMPLE_BLOCK_HEADER) +
									payload_offset;
								payload_offset +=
									((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
										.sample_size_or_entries.s32;
							}
							MemUsed += variation_group_header.sample_data_or_group_size.s32 +
									   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
							sprintf(
								sb_LogBuffer,
								"Variation %s loaded ! MemUsed is now %d bytes.",
								sample_slot->sample_name,
								MemUsed
							);
						}
						else {
							m_FreeTracked(loaded_block);
							loaded_block = 0;
							result = -1;
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else {
					result = -1;
				}
			}
			else {
				result = -1;
			}
			fclose(bank_file);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#endif
/* ADDRESS: GOLD 0x00426950 */
/* ADDRESS: GOLDTL 0x00422dc0 */
/* ADDRESS: GOLDDETL 0x0041fc40 */
/* ADDRESS: GOLDDE 0x00426950 */
SB_SAMPLE_BANK* sb_LoadSampleBank(char* bank_name, int preload_samples)
{
	SB_SAMPLE_BANK* bank;
	SB_SAMPLE_BANK* last_bank;
	FILE* bank_file;
	SB_BANK_FILE_HEADER file_header;
	char bank_path[0x100];
	char error_message[0x200];
	int sample_index;

	if (sb_WaveDriver == 0) {
		return (SB_SAMPLE_BANK*) sb_NullSampleBank;
	}
	bank = (SB_SAMPLE_BANK*) sb_FindBankByPath((int) bank_name);
	if (bank == 0) {
		strcpy(bank_path, sb_SampleBasePath);
		strcat(bank_path, bank_name);
		bank_file = fopen(bank_path, "rb");
		if (bank_file != 0) {
			if (fread(&file_header, sizeof(file_header), 1, bank_file) == 1) {
				bank = m_alloc(
					file_header.sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT) + (int) sizeof(SB_SAMPLE_BANK),
					"sb_LoadSampleBank"
				);
				if (bank != 0) {
					strncpy(bank->bank_name, file_header.bank_name, sizeof(bank->bank_name));
					strncpy(bank->file_path, bank_path, sizeof(bank->file_path));
					bank->sample_count = file_header.sample_count;
					bank->next_bank = 0;
					bank->sample_slots = (SB_BANK_SAMPLE_SLOT*) (bank + 1);
					if (fread(bank->sample_slots, sizeof(*bank->sample_slots), bank->sample_count, bank_file) ==
						bank->sample_count) {
						last_bank = (SB_SAMPLE_BANK*) sb_GetLastBank();
						if (last_bank != 0) {
							last_bank->next_bank = bank;
						}
						else {
							sb_BankListHead = (char*) bank;
						}
						MemUsed = MemUsed + file_header.sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT) +
								  (int) sizeof(SB_SAMPLE_BANK);
						sprintf(sb_LogBuffer, "Samplebank %s loaded. MemUsed is now %d bytes.", bank_name, MemUsed);
						bank->reference_count = 1;
						if (preload_samples != 0) {
							for (sample_index = 0; sample_index < file_header.sample_count; sample_index++) {
								sb_LoadEntry(bank, &bank->sample_slots[sample_index]);
							}
						}
					}
					else {
						m_FreeTracked(bank);
						bank = 0;
					}
				}
			}
			fclose(bank_file);
		}
		else {
			sprintf(error_message, "sb_LoadSampleBank: Samplebank %s konnte nicht geladen werden!", bank_path);
		}
	}
	else {
		bank->reference_count++;
	}
	return bank;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00423010 */
void sb_StopAllVoices(int fade_duration)
{
	int voice_index;
	int fade_start_tick;
	Voice* voice;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (fade_duration == 0) {
		for (voice_index = 0; voice_index < sb_VoiceCount; voice_index++) {
			voice = &((Voice*) sb_Voices)[voice_index];
			if (voice->sample != 0 && msx_GetSampleStatus(voice->sample_handle) == 4) {
				sb_StopVoice(voice, 0);
			}
		}
		return;
	}
	fade_start_tick = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
	sb_StopAllFadeDuration = fade_duration;
	sb_VoicesFadingOut = 1;
	for (voice_index = 0; voice_index < sb_VoiceCount; voice_index++) {
		voice = &((Voice*) sb_Voices)[voice_index];
		if (voice->sample != 0 && msx_GetSampleStatus(voice->sample_handle) == 4) {
			voice->fade_start_tick = fade_start_tick;
		}
	}
}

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

/* ADDRESS: GOLDDETL 0x00420210 */
/* ADDRESS: GOLD 0x00426f20 */
/* ADDRESS: GOLDTL 0x00423460 */
/* ADDRESS: GOLDDE 0x00426f20 */
int sb_CheckVoicePlaying(int* voice)
{
	SOUND_VOICE* voice_state;
	int playing_result;

	playing_result = 0;
	voice_state = (SOUND_VOICE*) voice;
	if (sb_WaveDriver == 0) {
		return 1;
	}
	if (voice_state != 0 && voice_state->sample_handle != 0 && msx_GetSampleStatus(voice_state->sample_handle) == 4) {
		playing_result = -1;
	}
	return playing_result;
}

/* ADDRESS: GOLDDETL 0x00420250 */
/* ADDRESS: GOLD 0x00426f60 */
/* ADDRESS: GOLDTL 0x004234a0 */
/* ADDRESS: GOLDDE 0x00426f60 */
int sb_IsSampleType2(int bank, int name)
{
	SB_BANK_SAMPLE_SLOT* sample_slot;

	if (sb_WaveDriver == 0) {
		return 1;
	}
	sample_slot = (SB_BANK_SAMPLE_SLOT*) sb_FindSampleByName(bank, name);
	if (sample_slot != 0 && sample_slot->sample_type == 2) {
		return 1;
	}
	return 0;
}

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

/* ADDRESS: GOLDDETL 0x00420300 */
/* ADDRESS: GOLD 0x00427010 */
/* ADDRESS: GOLDTL 0x00423550 */
/* ADDRESS: GOLDDE 0x00427010 */
void sb_ResumeOrStartVoice(int* voice)
{
	SOUND_VOICE* voiceState;
	voiceState = (SOUND_VOICE*) voice;
	if (sb_WaveDriver != 0 && voiceState->sample_handle != 0) {
		if (((SB_BANK_SAMPLE_SLOT*) voiceState->sample)->loaded_payload == 0) {
			sb_StartVoice(voice, 0, 0);
			return;
		}
		msx_ResumeSample(voiceState->sample_handle);
	}
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00423590 */
void sb_SetVoiceCallback(int voice_address, int callback_address)
{
	SOUND_VOICE* voice_state;
	if (sb_WaveDriver != 0 && voice_address != 0) {
		voice_state = (SOUND_VOICE*) voice_address;
		voice_state->callback = (void (*)(void*)) callback_address;
	}
}

#endif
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

#if defined(REBREW_GOLD)
#define msx_StartSample msx_StartSamplePlayback
#endif
#if defined(REBREW_GOLD)
#define msx_StartSamplePlayback ((int (*)(int)) msx_StartSamplePlayback)
#endif
/* Inferred name: configures and starts an allocated voice. */
/* ADDRESS: GOLD 0x00427110 */
/* ADDRESS: GOLDDE 0x00427110 */
/* ADDRESS: GOLDTL 0x00423670 */
/* ADDRESS: GOLDDETL 0x00420400 */
int sb_StartVoice(int* voice, int fadeIn, int loopLimit)
{
	SOUND_VOICE* voiceState;
	int result;
	SB_BANK_SAMPLE_SLOT* sample_slot;
	SB_SAMPLE_BLOCK_HEADER* variation_group;
	SB_SAMPLE_BLOCK_HEADER* sample_entry;
	unsigned char sampleType;
	int bankHandle;
	int fileExtension;
	int sampleIndex;
	int startTick;

	result = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	voiceState = (SOUND_VOICE*) voice;
	sample_slot = (SB_BANK_SAMPLE_SLOT*) voiceState->sample;
	if (sample_slot->loaded_payload == 0) {
		bankHandle = (int) sb_FindSampleBank((char*) sample_slot);
		if (bankHandle != 0) {
			result = sb_LoadEntry(bankHandle, (int*) sample_slot);
		}
		else {
			result = -1;
		}
	}
	if (result == 0) {
		sample_slot = (SB_BANK_SAMPLE_SLOT*) voiceState->sample;
		sampleType = sample_slot->sample_type;
		if (sampleType == 1) {
			sample_entry = sample_slot->loaded_payload;
		}
		else if (sampleType == 2) {
			variation_group = sample_slot->loaded_payload;
			if ((voiceState->playback_flags & 4) != 0) {
				sampleIndex = voiceState->priority;
			}
			else {
				sampleIndex = rand() % variation_group->type_or_variation_count.s32;
			}
			sample_entry = (SB_SAMPLE_BLOCK_HEADER*) variation_group->sample_size_or_entries.p + sampleIndex;
		}
		else {
			result = -1;
		}
		if (result == 0) {
			sampleType = sample_entry->type_or_variation_count.u8;
			if (sampleType == 1) {
				fileExtension = (int) ".wav";
			}
			else if (sampleType == 2) {
				fileExtension = (int) ".mp3";
			}
			else {
				result = -1;
			}
			if (result == 0) {
				if (msx_SetSampleData(
						voiceState->sample_handle,
						fileExtension,
						sample_entry->sample_data_or_group_size.s32,
						sample_entry->sample_size_or_entries.s32
					) == -1) {
					result = -1;
				}
				else {
					if (fadeIn != 0) {
						voiceState->fade_start_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
						voiceState->playback_flags |= 1;
						msx_SetSampleVolume(voiceState->sample_handle, 0);
					}
					else {
						msx_SetSampleVolume(voiceState->sample_handle, voiceState->vol);
					}
					msx_SetSamplePan(voiceState->sample_handle, voiceState->pan);
					if ((voiceState->playback_flags & 4) == 0 && loopLimit != 0) {
						msx_SetSampleLoopCount(voiceState->sample_handle, 1);
						voiceState->repeat_start_tick = 0;
						voiceState->repeat_interval = loopLimit;
					}
					else {
						msx_SetSampleLoopCount(voiceState->sample_handle, voiceState->loop_count);
						voiceState->repeat_interval = 0;
					}
					startTick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
					((SB_BANK_SAMPLE_SLOT*) voiceState->sample)->last_play_tick = voiceState->last_start_tick =
						startTick;
					voiceState->playback_flags &= ~8;
					msx_StartSample(voiceState->sample_handle);
				}
			}
		}
	}
	return result;
}
#if defined(REBREW_GOLD)
#undef msx_StartSamplePlayback
#endif
#if defined(REBREW_GOLD)
#undef msx_StartSample
#endif

/* ADDRESS: GOLDDETL 0x00420580 */
/* ADDRESS: GOLD 0x00427290 */
/* ADDRESS: GOLDTL 0x004237f0 */
/* ADDRESS: GOLDDE 0x00427290 */
void sb_StopVoice(int* voice, int fade)
{
	SOUND_VOICE* voiceState;
	if (sb_WaveDriver != 0 && voice != 0) {
		voiceState = (SOUND_VOICE*) voice;
		if (fade != 0) {
			voiceState->playback_flags |= 2;
			voiceState->fade_start_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
			return;
		}
		msx_EndSample(voiceState->sample_handle);
		voiceState->playback_flags |= 8;
	}
}

#if !defined(REBREW_GOLD)
#define msx_SetSamplePan ((int (*)(int, int)) msx_SetSamplePan)
#endif
/* ADDRESS: GOLDDETL 0x004205e0 */
/* ADDRESS: GOLD 0x004272f0 */
/* ADDRESS: GOLDTL 0x00423850 */
/* ADDRESS: GOLDDE 0x004272f0 */
int sb_SetVoicePan(int* voice, int pan)
{
	SOUND_VOICE* voiceState;
	int driverStatus;

	driverStatus = sb_WaveDriver;
	if (driverStatus != 0) {
		if (voice != 0) {
			voiceState = (SOUND_VOICE*) voice;
			if (pan >= 0 && pan <= 0x7f) {
				if (voiceState->pan != pan) {
					voiceState->pan = pan;
					return msx_SetSamplePan(voiceState->sample_handle, pan);
				}
				return pan;
			}
			return pan;
		}
	}
	return driverStatus;
}
#if !defined(REBREW_GOLD)
#undef msx_SetSamplePan
#endif

#if !defined(REBREW_GOLD)
#define msx_SetSampleVolume ((int (*)(int, int)) msx_SetSampleVolume)
#endif
/* ADDRESS: GOLDDETL 0x00420620 */
/* ADDRESS: GOLD 0x00427330 */
/* ADDRESS: GOLDTL 0x00423890 */
/* ADDRESS: GOLDDE 0x00427330 */
int sb_SetVoiceVolume(int* voice, int volume)
{
	SOUND_VOICE* voiceState;
	int driverStatus;

	driverStatus = sb_WaveDriver;
	if (driverStatus != 0) {
		if (voice != 0) {
			voiceState = (SOUND_VOICE*) voice;
			if (volume >= 0 && volume <= 0x7f) {
				if (voiceState->vol != volume) {
					voiceState->vol = volume;
					return msx_SetSampleVolume(voiceState->sample_handle, volume);
				}
				return volume;
			}
			return volume;
		}
	}
	return driverStatus;
}
#if !defined(REBREW_GOLD)
#undef msx_SetSampleVolume
#endif

/* ADDRESS: GOLDDETL 0x00420660 */
/* ADDRESS: GOLD 0x00427370 */
/* ADDRESS: GOLDTL 0x004238d0 */
/* ADDRESS: GOLDDE 0x00427370 */
void sb_SetMasterVolume(int volume)
{
	int driver_handle;
	driver_handle = *&sb_WaveDriver;
	if (driver_handle != 0) {
		msx_SetMasterVolume(driver_handle, volume);
	}
}

#if defined(REBREW_GOLD)
#define msx_SetSampleLoopCount ((void (*)(int, int)) msx_SetSampleLoopCount)
#endif
/* ADDRESS: GOLDDETL 0x00420680 */
/* ADDRESS: GOLD 0x00427390 */
/* ADDRESS: GOLDTL 0x004238f0 */
/* ADDRESS: GOLDDE 0x00427390 */
void sb_SetVoiceLoopCount(int* voice, int loopCount)
{
	SOUND_VOICE* voiceState;
	if (*(int*) ((char*) &sb_WaveDriver) == 0) {
		return;
	}
	if (voice == 0) {
		return;
	}
	voiceState = (SOUND_VOICE*) voice;
	voiceState->loop_count = loopCount;
	msx_SetSampleLoopCount(voiceState->sample_handle, loopCount);
}
#if defined(REBREW_GOLD)
#undef msx_SetSampleLoopCount
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00423920 */
long sbs_GetFileSize(char* path)
{
	FILE* sample_file;
	long file_size;

	file_size = 0;
	sample_file = fopen(path, "rb");
	if (sample_file != 0) {
		fseek(sample_file, 0, 2);
		file_size = ftell(sample_file);
		fclose(sample_file);
	}
	return file_size;
}

/* ADDRESS: GOLDTL 0x00423960 */
int sbs_CalcCompiledSize(void)
{
	int compiled_size = 0;
	int root_sample_count;
	int set_count;
	int set_sample_entry_count;

	if ((int) sbs_BankManager != 0) {
		root_sample_count = sbs_CountRootSamples();
		set_count = sbs_CountSets();
		set_sample_entry_count = sbs_CountSetEntries(0);
		compiled_size = (root_sample_count + set_count) * 64 +
						(set_sample_entry_count + set_count + root_sample_count + 0x1b) * 12 +
						((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes;
	}
	return compiled_size;
}

/* ADDRESS: GOLDTL 0x004239b0 */
void* sbs_GetLastSet(void)
{
	char* bank_manager;
	void* last_set;

	last_set = 0;
	bank_manager = (char*) sbs_BankManager;
	if (bank_manager != 0) {
		last_set = ((SBS_SET_RECORD*) bank_manager)->next_set.vp;
		if (last_set != 0) {
			while (((SBS_SET_RECORD*) last_set)->next_set.vp != 0) {
				last_set = ((SBS_SET_RECORD*) last_set)->next_set.vp;
			}
		}
	}
	return last_set;
}

/* ADDRESS: GOLDTL 0x004239e0 */
int* sbs_GetLastRootSample(void)
{
	int* bank_manager;
	int* last_sample;

	last_sample = 0;
	bank_manager = (int*) sbs_BankManager;
	if (bank_manager != 0) {
		last_sample = (int*) ((SBS_SET_RECORD*) bank_manager)->first_sample.p;
		if (last_sample != 0) {
			while (((SBS_SAMPLE_ENTRY*) last_sample)->next_sample != 0) {
				last_sample = (int*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample;
			}
		}
	}
	return last_sample;
}

/* ADDRESS: GOLDTL 0x00423a10 */
char* sbs_GetLastSetSample(int setNameAddress)
{
	char* setRecord;
	char* sampleEntry;

	sampleEntry = 0;
	setRecord = sbs_FindSet(setNameAddress);
	if (setRecord != 0) {
		sampleEntry = ((SBS_SET_RECORD*) setRecord)->first_sample.p;
		if (sampleEntry != 0) {
			while (((SBS_SAMPLE_ENTRY*) sampleEntry)->next_sample != 0) {
				sampleEntry = ((SBS_SAMPLE_ENTRY*) sampleEntry)->next_sample;
			}
		}
	}
	return sampleEntry;
}

/* ADDRESS: GOLDTL 0x00423a50 */
char* sbs_FindRootSample(char* sample_name)
{
	char* bank_manager;
	char* sample_entry;

	sample_entry = 0;
	bank_manager = (char*) sbs_BankManager;
	if (bank_manager != 0) {
		for (sample_entry = ((SBS_SET_RECORD*) bank_manager)->first_sample.p; sample_entry != 0;
			 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
			if (strcmp(((SBS_SAMPLE_ENTRY*) sample_entry)->sample_name, sample_name) == 0) {
				break;
			}
		}
	}
	return sample_entry;
}

/* ADDRESS: GOLDTL 0x00423ac0 */
char* sbs_FindSet(char* set_name)
{
	char* bank_manager;
	char* sample_set;

	sample_set = 0;
	bank_manager = (char*) sbs_BankManager;
	if (bank_manager != 0) {
		for (sample_set = ((SBS_SET_RECORD*) bank_manager)->next_set.p; sample_set != 0;
			 sample_set = ((SBS_SET_RECORD*) sample_set)->next_set.p) {
			if (strcmp(((SBS_SET_RECORD*) sample_set)->set_name, set_name) == 0) {
				break;
			}
		}
	}
	return sample_set;
}

/* ADDRESS: GOLDTL 0x00423b20 */
int sbs_ExtractBaseName(char* path, char* out, int n)
{
	int r = 0;
	char* s;
	char* e;

	if (path != 0 && out != 0) {
		s = strrchr(path, '\\');
		e = strrchr(s, '.');
		if (e != 0 && s != 0) {
			s++;
			if (e - s < n) {
				strncpy(out, s, e - s);
			}
			else {
				r = -1;
			}
		}
		else {
			r = -1;
		}
	}
	else {
		r = -1;
	}
	return r;
}

/* ADDRESS: GOLDTL 0x00423b80 */
int sbs_GetAudioFormat(const char* name)
{
	int audio_format;

	audio_format = 0;
	if (name != 0) {
		if (strstr(name, ".wav") || strstr(name, ".WAV")) {
			audio_format = 1;
		}
		else if (strstr(name, ".mp3") || strstr(name, ".MP3")) {
			audio_format = 2;
		}
	}
	return audio_format;
}

/* ADDRESS: GOLDTL 0x00423bf0 */
int sbs_ReadSampleFile(char* path, int* d)
{
	int r;
	FILE* f;

	r = 0;
	f = fopen(path, "rb");
	if (d[1] != 0 && f != 0) {
		if (fread((void*) d[2], d[1], 1, f) != 1) {
			r = -1;
		}
		fclose(f);
		return r;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x00423c50 */
char* sbs_FindSetSample(int set_name_address, const char* sample_name)
{
	char* sample_entry;
	char* sample_set;

	sample_entry = 0;
	sample_set = sbs_FindSet(set_name_address);
	if (sample_set != 0) {
		for (sample_entry = ((SBS_SET_RECORD*) sample_set)->first_sample.p; sample_entry != 0;
			 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
			if (strcmp(sample_entry, sample_name) == 0) {
				break;
			}
		}
	}
	return sample_entry;
}

/* ADDRESS: GOLDTL 0x00423cc0 */
int sbs_GetSetFileSize(char* sample_name)
{
	int file_size = 0;
	SBS_SAMPLE_ENTRY* sample_entry;

	sample_entry = (SBS_SAMPLE_ENTRY*) sbs_FindRootSample(sample_name);
	if (sample_entry != 0) {
		file_size = sample_entry->file_size_bytes;
	}
	return file_size;
}

/* ADDRESS: GOLDTL 0x00423ce0 */
int sbs_CalcSetDataSize(int set_id)
{
	SBS_SET_RECORD* set_record;
	int result;

	result = 0;
	set_record = sbs_FindSet(set_id);
	if (set_record != 0) {
		result = set_record->total_sample_file_bytes + sbs_CountSetEntries(set_id) * 12;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00423d20 */
int sbs_GetSetSampleSize(int set_name_address, int sample_name_address)
{
	int file_size;
	SBS_SAMPLE_ENTRY* sample_entry;

	file_size = 0;
	sample_entry = (SBS_SAMPLE_ENTRY*) sbs_FindSetSample(set_name_address, (const char*) sample_name_address);
	if (sample_entry != 0) {
		file_size = sample_entry->file_size_bytes;
	}
	return file_size;
}

/* ADDRESS: GOLDTL 0x00423d50 */
int sbs_CreateSB(char* root_set_name)
{
	int clear_bytes;

	sbs_DestroySB();
	if (sbs_BankManager == 0 && root_set_name != 0) {
		sbs_BankManager = m_alloc(sizeof(SBS_SET_RECORD), "sbs:CreateSB");
		if (sbs_BankManager != 0) {
			clear_bytes = sizeof(SBS_SET_RECORD);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (sbs_BankManager);
				int fill_len_ = (int) (clear_bytes);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, sbs_BankManager ; edi = destination
				mov ebx, clear_bytes     ; ebx = byte count
				xor eax, eax             ; fill value 0
				lea ecx, [edi+edi*2]     ; ecx = 3 * destination
				and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx             ; bytes left after the head
				jle short L1             ; too short for the aligned path: do it all bytewise
				rep stosb                ; fill one byte at a time
				mov ecx, ebx             ; ecx = bytes after the head
				and ebx, 3               ; ebx = tail bytes
				shr ecx, 2               ; ecx = whole dwords
				rep stosd                ; fill four bytes at a time
			L1:
				add ecx, ebx             ; ecx = remaining bytes
				rep stosb                ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(
				((SBS_SET_RECORD*) sbs_BankManager)->set_name,
				root_set_name,
				sizeof(((SBS_SET_RECORD*) sbs_BankManager)->set_name)
			);
			sbs_BankCount++;
			return 0;
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x00423de0 */
int sbs_RenameCurrentSet(char* newSetName)
{
	int result = 0;

	if (sbs_BankManager != 0) {
		strncpy(sbs_BankManager, newSetName, 0x32);
		sbs_BankCount++;
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00423e10 */
int sbs_CreateSet(char* set_name)
{
	SBS_SET_RECORD* last_set;
	char* new_set;

	if (sbs_BankManager == 0 || sbs_FindSet(set_name) != 0) {
		return -1;
	}
	last_set = sbs_GetLastSet();
	if (last_set != 0) {
		new_set = m_alloc(sizeof(SBS_SET_RECORD), "sbs_AddVar");
		last_set->next_set.p = new_set;
		if (new_set != 0) {
			int zero_byte_count = sizeof(SBS_SET_RECORD);
			char* zero_destination = new_set;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (zero_destination);
				int fill_len_ = (int) (zero_byte_count);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, zero_destination ; edi = destination
				mov ebx, zero_byte_count  ; ebx = byte count
				xor eax, eax              ; fill value 0
				lea ecx, [edi+edi*2]      ; ecx = 3 * destination
				and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx              ; bytes left after the head
				jle short L34             ; too short for the aligned path: do it all bytewise
				rep stosb                 ; fill one byte at a time
				mov ecx, ebx              ; ecx = bytes after the head
				and ebx, 3                ; ebx = tail bytes
				shr ecx, 2                ; ecx = whole dwords
				rep stosd                 ; fill four bytes at a time
			L34:
				add ecx, ebx              ; ecx = remaining bytes
				rep stosb                 ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(last_set->next_set.p, set_name, sizeof(last_set->set_name));
			sbs_BankCount++;
			return 0;
		}
	}
	else {
		char* zero_destination;
		new_set = m_alloc(sizeof(SBS_SET_RECORD), "sbs_AddVar");
		zero_destination = new_set;
		if (new_set != 0) {
			int zero_byte_count = sizeof(SBS_SET_RECORD);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (zero_destination);
				int fill_len_ = (int) (zero_byte_count);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, zero_destination ; edi = destination
				mov ebx, zero_byte_count  ; ebx = byte count
				xor eax, eax              ; fill value 0
				lea ecx, [edi+edi*2]      ; ecx = 3 * destination
				and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx              ; bytes left after the head
				jle short L44             ; too short for the aligned path: do it all bytewise
				rep stosb                 ; fill one byte at a time
				mov ecx, ebx              ; ecx = bytes after the head
				and ebx, 3                ; ebx = tail bytes
				shr ecx, 2                ; ecx = whole dwords
				rep stosd                 ; fill four bytes at a time
			L44:
				add ecx, ebx              ; ecx = remaining bytes
				rep stosb                 ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(new_set, set_name, sizeof(last_set->set_name));
			((SBS_SET_RECORD*) sbs_BankManager)->next_set.p = new_set;
			sbs_BankCount++;
			return 0;
		}
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x00423f20 */
int sbs_RenameNamedSet(char* setName, char* newSetName)
{
	int result = 0;
	char* sample_set;

	sample_set = sbs_FindSet(setName);
	if (sample_set != 0) {
		strncpy(sample_set, newSetName, 0x32);
		sbs_BankCount++;
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00423f60 */
int sbs_RenameRootSample(int sampleNameAddress, char* new_sample_name)
{
	char* dest;

	dest = sbs_FindRootSample(sampleNameAddress);
	if (dest != 0) {
		strcpy(dest, new_sample_name);
		return 0;
	}
	return -1;
}

/* ADDRESS: GOLDTL 0x00423f90 */
int sbs_RenameSetSample(char* set_name, const char* sample_name, const char* new_sample_name)
{
	char name_buffer[0x100];
	char* sample_entry;
	int result;

	result = -1;
	sample_entry = sbs_GetFirstSetSample(set_name, name_buffer, 0x100);
	while (sample_entry != 0) {
		if (strcmp(sample_entry, sample_name) == 0) {
			strcpy(sample_entry, new_sample_name);
			result = 0;
			break;
		}
		sample_entry = sbs_GetNextSample(sample_entry, name_buffer, 0x100);
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00424040 */
int sbs_FreeSampleBank(char* set_name)
{
	int result;
	char* previous_set;
	char* sample_set;

	result = 0;
	previous_set = 0;
	if (set_name != 0) {
		result = sbs_RemoveSetSamples(set_name, 0);
		if (result == 0) {
			sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p;
			if (sample_set != 0) {
				do {
					if (strcmp(((SBS_SET_RECORD*) sample_set)->set_name, set_name) == 0) {
						if (previous_set != 0) {
							((SBS_SET_RECORD*) previous_set)->next_set.p = ((SBS_SET_RECORD*) sample_set)->next_set.p;
						}
						else {
							((SBS_SET_RECORD*) sbs_BankManager)->next_set.p =
								((SBS_SET_RECORD*) sample_set)->next_set.p;
						}
						m_FreeTracked(sample_set);
						sbs_BankCount++;
						break;
					}
					previous_set = sample_set;
					sample_set = ((SBS_SET_RECORD*) sample_set)->next_set.p;
				} while (sample_set != 0);
			}
		}
	}
	else {
		sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p;
		while (sample_set != 0) {
			if (sbs_FreeSampleBank(sample_set) != 0) {
				result = -1;
				break;
			}
			sample_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p;
			sbs_BankCount++;
		}
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00424130 */
int sbs_RemoveSetSamples(char* set_name, char* sample_name)
{
	SBS_SET_RECORD* sample_set;
	SBS_SAMPLE_ENTRY* sample_entry;
	SBS_SAMPLE_ENTRY* previous_sample;
	char* next_sample;
	int result;

	result = 0;
	previous_sample = 0;
	sample_set = (SBS_SET_RECORD*) sbs_FindSet(set_name);
	if (sample_set != 0) {
		if (sample_name != 0) {
			for (sample_entry = (SBS_SAMPLE_ENTRY*) sample_set->first_sample.p; sample_entry != 0;
				 sample_entry = (SBS_SAMPLE_ENTRY*) sample_entry->next_sample) {
				if (strcmp(sample_entry->sample_name, sample_name) == 0) {
					if (previous_sample != 0) {
						previous_sample->next_sample = sample_entry->next_sample;
					}
					else {
						sample_set->first_sample.p = sample_entry->next_sample;
					}
					sample_set->total_sample_file_bytes -= sample_entry->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -= sample_entry->file_size_bytes;
					m_FreeTracked(sample_entry);
					sbs_BankCount++;
					break;
				}
				previous_sample = sample_entry;
			}
		}
		else {
			sample_entry = (SBS_SAMPLE_ENTRY*) sample_set->first_sample.p;
			while (sample_entry != 0) {
				next_sample = sample_entry->next_sample;
				sample_set->total_sample_file_bytes -= sample_entry->file_size_bytes;
				((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -= sample_entry->file_size_bytes;
				m_FreeTracked(sample_entry);
				sbs_BankCount++;
				sample_entry = (SBS_SAMPLE_ENTRY*) next_sample;
			}
			sample_set->first_sample.p = 0;
		}
	}
	else {
		result = -1;
	}
	return result;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00424270 */
unsigned int sbs_AddSampleToSet(unsigned int set_name_address, char* sample_path)
{
	char* new_sample;
	char* last_sample;
	char* sample_set;

	sample_set = sbs_FindSet(set_name_address);
	if (sample_set) {
		if (!sbs_FindSetSample(set_name_address, (const char*) sample_path)) {
			last_sample = sbs_GetLastSetSample(set_name_address);

			if (last_sample) {
				new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), "sbs_AddSampleToV");
				((SBS_SAMPLE_ENTRY*) last_sample)->next_sample = new_sample;
				if (((SBS_SAMPLE_ENTRY*) last_sample)->next_sample) {
					int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
					char* clear_target = new_sample;
					/* Native fill core at 0x4242e4-0x424304. */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (clear_target);
						int fill_len_ = (int) (clear_bytes);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
			mov edi, clear_target ; edi = destination
			mov ebx, clear_bytes  ; ebx = byte count
			xor eax, eax          ; fill value 0
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L1          ; too short for the aligned path: do it all bytewise
			rep stosb             ; fill one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep stosd             ; fill four bytes at a time
		L1:
			add ecx, ebx          ; ecx = remaining bytes
			rep stosb             ; fill one byte at a time
					}
					/* clang-format on */
#endif
					strncpy(
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->sample_name,
						sample_path,
						0x100
					);
					((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes =
						sbs_GetFileSize(sample_path);
					((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SAMPLE_ENTRY*) last_sample)->next_sample)->file_size_bytes;
					sbs_BankCount++;
					return 0;
				}
			}
			else {
				new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), "sbs_AddSampleToV");
				((SBS_SET_RECORD*) sample_set)->first_sample.p = new_sample;
				if (((SBS_SET_RECORD*) sample_set)->first_sample.p) {
					int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
					char* clear_target = new_sample;
					/* Native fill core at 0x424389-0x4243a9. */
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (clear_target);
						int fill_len_ = (int) (clear_bytes);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
			mov edi, clear_target ; edi = destination
			mov ebx, clear_bytes  ; ebx = byte count
			xor eax, eax          ; fill value 0
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L2          ; too short for the aligned path: do it all bytewise
			rep stosb             ; fill one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep stosd             ; fill four bytes at a time
		L2:
			add ecx, ebx          ; ecx = remaining bytes
			rep stosb             ; fill one byte at a time
					}
					/* clang-format on */
#endif
					strncpy(
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->sample_name,
						sample_path,
						0x100
					);
					((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes =
						sbs_GetFileSize(sample_path);
					((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes;
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
						((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sample_set)->first_sample.p)->file_size_bytes;
					sbs_BankCount++;
					return 0;
				}
			}
		}
	}
	return 0xffffffff;
}
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x00424420 */
unsigned int sbs_AddSample(char* sample_path)
{
	SBS_SAMPLE_ENTRY* last_sample;
	char* new_sample;
	long file_size;

	if (sbs_BankManager == 0) {
		return 0xffffffff;
	}
	if (sbs_FindRootSample(sample_path) != 0) {
		return 0xffffffff;
	}
	last_sample = (SBS_SAMPLE_ENTRY*) sbs_GetLastRootSample();
	if (last_sample != 0) {
		new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), "sbs_AddSample");
		last_sample->next_sample = new_sample;
		if (new_sample != 0) {
			int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
			char* clear_target = new_sample;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (clear_target);
				int fill_len_ = (int) (clear_bytes);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, clear_target ; edi = destination
				mov ebx, clear_bytes  ; ebx = byte count
				xor eax, eax          ; fill value 0
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short Fill0       ; too short for the aligned path: do it all bytewise
				rep stosb             ; fill one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep stosd             ; fill four bytes at a time
			Fill0:
				add ecx, ebx          ; ecx = remaining bytes
				rep stosb             ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(
				((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->sample_name,
				sample_path,
				sizeof(last_sample->sample_name)
			);
			file_size = sbs_GetFileSize(sample_path);
			((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->file_size_bytes = file_size;
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) last_sample->next_sample)->file_size_bytes;
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	else {
		new_sample = m_alloc(sizeof(SBS_SAMPLE_ENTRY), "sbs_AddSample");
		((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p = new_sample;
		new_sample = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p;
		if (new_sample != 0) {
			int clear_bytes = sizeof(SBS_SAMPLE_ENTRY);
			char* clear_target = new_sample;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (clear_target);
				int fill_len_ = (int) (clear_bytes);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, clear_target ; edi = destination
				mov ebx, clear_bytes  ; ebx = byte count
				xor eax, eax          ; fill value 0
				lea ecx, [edi+edi*2]  ; ecx = 3 * destination
				and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx          ; bytes left after the head
				jle short Fill1       ; too short for the aligned path: do it all bytewise
				rep stosb             ; fill one byte at a time
				mov ecx, ebx          ; ecx = bytes after the head
				and ebx, 3            ; ebx = tail bytes
				shr ecx, 2            ; ecx = whole dwords
				rep stosd             ; fill four bytes at a time
			Fill1:
				add ecx, ebx          ; ecx = remaining bytes
				rep stosb             ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(
				((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->sample_name,
				sample_path,
				sizeof(last_sample->sample_name)
			);
			file_size = sbs_GetFileSize(sample_path);
			((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->file_size_bytes = file_size;
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p)->file_size_bytes;
			sbs_BankCount = sbs_BankCount + 1;
			return 0;
		}
	}
	return 0xffffffff;
}

/* ADDRESS: GOLDTL 0x004245b0 */
int sbs_UnloadSoundBanks(char* sample_name)
{
	char* sample_entry;
	char* previous_sample;
	char* next_sample;
	int result;

	result = 0;
	previous_sample = 0;
	if (sbs_BankManager != 0) {
		if (sample_name != 0) {
			for (sample_entry = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p; sample_entry != 0;
				 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
				if (strcmp(((SBS_SAMPLE_ENTRY*) sample_entry)->sample_name, sample_name) == 0) {
					if (previous_sample != 0) {
						((SBS_SAMPLE_ENTRY*) previous_sample)->next_sample =
							((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample;
					}
					else {
						((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p =
							((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample;
					}
					((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -=
						((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
					m_FreeTracked(sample_entry);
					sbs_BankCount++;
					break;
				}
				previous_sample = sample_entry;
			}
		}
		else {
			sample_entry = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p;
			while (sample_entry != 0) {
				next_sample = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample;
				((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes -=
					((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
				m_FreeTracked(sample_entry);
				sbs_BankCount++;
				sample_entry = next_sample;
			}
		}
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x004246c0 */
int sbs_CountRootSamples(void)
{
	char* entry;
	int sample_count;

	sample_count = 0;
	entry = (char*) sbs_BankManager;
	entry = ((SBS_SET_RECORD*) entry)->first_sample.p;
	while (entry != 0) {
		entry = ((SBS_SAMPLE_ENTRY*) entry)->next_sample;
		sample_count++;
	}
	return sample_count;
}

/* ADDRESS: GOLDTL 0x004246e0 */
int sbs_CountSets(void)
{
	char* set;
	int set_count;

	set_count = 0;
	set = (char*) sbs_BankManager;
	set = ((SBS_SET_RECORD*) set)->next_set.p;
	while (set != 0) {
		set = ((SBS_SET_RECORD*) set)->next_set.p;
		set_count++;
	}
	return set_count;
}

/* ADDRESS: GOLDTL 0x00424700 */
int sbs_CountSetEntries(char* setName)
{
	int entryCount;
	SBS_SET_RECORD* setRecord;
	char* currentNode;

	entryCount = 0;
	if (setName != 0) {
		setRecord = sbs_FindSet(setName);
		if (setRecord != 0) {
			for (currentNode = setRecord->first_sample.p; currentNode != 0;
				 currentNode = ((SBS_SAMPLE_ENTRY*) currentNode)->next_sample) {
				entryCount++;
			}
		}
	}
	else {
		for (currentNode = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p; currentNode != 0;
			 currentNode = ((SBS_SET_RECORD*) currentNode)->next_set.p) {
			entryCount += sbs_CountSetEntries(currentNode);
		}
	}
	return entryCount;
}

/* ADDRESS: GOLDTL 0x00424760 */
int* sbs_GetFirstRootSample(int outputNameBuffer, int bufferSize)
{
	int* bankManager;
	int* firstSample;
	int* result;

	result = 0;
	bankManager = (int*) sbs_BankManager;
	if (bankManager != 0) {
		firstSample = (int*) ((SBS_SET_RECORD*) bankManager)->first_sample.p;
		if (firstSample != 0) {
			strncpy(outputNameBuffer, (int) firstSample, bufferSize);
			result = firstSample;
		}
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00424790 */
char* sbs_GetNextSample(char* sample, char* name_buffer, int buffer_size)
{
	if (sample != 0) {
		sample = ((SBS_SAMPLE_ENTRY*) sample)->next_sample;
		if (sample != 0) {
			strncpy(name_buffer, sample, buffer_size);
		}
	}
	return sample;
}

/* ADDRESS: GOLDTL 0x004247c0 */
char* sbs_GetFirstSetSample(char* setName, char* outputBuffer, int bufferSize)
{
	char* firstSample = 0;
	SBS_SET_RECORD* setRecord;
	char* sampleEntry;

	if (sbs_BankManager != 0) {
		setRecord = sbs_FindSet(setName);
		if (setRecord != 0) {
			sampleEntry = setRecord->first_sample.p;
			if (sampleEntry != 0) {
				strncpy(outputBuffer, sampleEntry, bufferSize);
				firstSample = sampleEntry;
			}
		}
	}
	return firstSample;
}

/* ADDRESS: GOLDTL 0x00424810 */
int* sbs_GetFirstSet(int outputNameBuffer, int bufferSize)
{
	int* bankManager;
	int* firstSet;
	int* result;

	result = 0;
	bankManager = (int*) sbs_BankManager;
	if (bankManager != 0) {
		firstSet = (int*) ((SBS_SET_RECORD*) bankManager)->next_set.p;
		if (firstSet != 0) {
			strncpy(outputNameBuffer, (int) firstSet, bufferSize);
			result = firstSet;
		}
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00424840 */
char* sbs_GetNextSet(char* set, char* name_buffer, int buffer_size)
{
	if (set != 0) {
		set = ((SBS_SET_RECORD*) set)->next_set.p;
		if (set != 0) {
			strncpy(name_buffer, set, buffer_size);
		}
	}
	return set;
}

/* ADDRESS: GOLDTL 0x00424870 */
int sbs_GetRootSetName(int name_buffer, int buffer_size)
{
	int result = 0;

	if ((int) sbs_BankManager != 0) {
		strncpy(name_buffer, (int) sbs_BankManager, buffer_size);
	}
	else {
		result = -1;
	}
	return result;
}

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x004248a0 */
int sbs_Compile(char* name)
{
	char buf[0x100];
	SB_SAMPLE_BLOCK_HEADER* p;
	SB_SAMPLE_BLOCK_HEADER* group;
	char* node;
	char* set;
	char* text;
	char* m;
	char* root;
	int result;
	int n1;
	int step;
	int offset;
	int count;
	int n2;
	int sum;
	int index;

	result = 0;
	count = 0;
	offset = 0;
	sum = 0;
	sb_ReleaseSampleBank(0);
	if (sbs_BankManager != 0) {
		n1 = sbs_CountRootSamples();
		n2 = sbs_CountSets();
		if (sbs_UpdateSampleSizes(name) == -1) {
			return -1;
		}
		text = sbs_CalcCompiledSize();
		root = m_alloc(text, "sbs_Compile");
		if (root != 0) {
			sb_BankListHead = root;
			MemUsed += (int) text;
			step = 0x144;
			/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (sb_BankListHead);
				int fill_len_ = (int) (step);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, sb_BankListHead ; edi = destination
				mov ebx, step            ; ebx = byte count
				xor eax, eax             ; fill value 0
				lea ecx, [edi+edi*2]     ; ecx = 3 * destination
				and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx             ; bytes left after the head
				jle short L1             ; too short for the aligned path: do it all bytewise
				rep stosb                ; fill one byte at a time
				mov ecx, ebx             ; ecx = bytes after the head
				and ebx, 3               ; ebx = tail bytes
				shr ecx, 2               ; ecx = whole dwords
				rep stosd                ; fill four bytes at a time
			L1:
				add ecx, ebx             ; ecx = remaining bytes
				rep stosb                ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(sb_BankListHead, sbs_BankManager, 0x32);
			((SB_SAMPLE_BANK*) sb_BankListHead)->sample_count = n2 + n1;
			((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots = (SB_BANK_SAMPLE_SLOT*) (root + 0x144);
			offset = (n2 + n1) * 0x40 + 0x144;
			if (n1 != 0) {
				node = *(char**) (sbs_BankManager + 0x38);
				while (node != 0 && result == 0) {
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_type = 1;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].bank_file_offset = offset;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].loaded_payload = 0;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].last_play_tick = 0;
					p = (SB_SAMPLE_BLOCK_HEADER*) (root + offset);
					result = sbs_ExtractBaseName(
						node,
						((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_name,
						0x32
					);
					if (result == 0) {
						p->sample_size_or_entries.s32 = *(int*) (node + 0x100);
						p->type_or_variation_count.u8 = sbs_GetAudioFormat(node);
						if (p->type_or_variation_count.u8 != 0) {
							p->sample_data_or_group_size.vp = root + offset + 0xc;
							strcpy(buf, node);
							if ((m = strstr(buf, "%lang")) != 0) {
								*m = 0;
								strcat(buf, name);
								strcat(buf, node + (m - buf) + 5);
							}
							result = sbs_ReadSampleFile(buf, (char*) p);
							if (result == 0) {
								offset += *(int*) (node + 0x100) + 0xc;
							}
						}
						else {
							result = -1;
						}
					}
					count++;
					node = *(char**) (node + 0x104);
				}
			}
			if (n2 != 0) {
				set = *(char**) (sbs_BankManager + 0x3c);
				while (set != 0 && result == 0) {
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_type = 2;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].bank_file_offset = offset;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].loaded_payload = 0;
					((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].last_play_tick = 0;
					group = (SB_SAMPLE_BLOCK_HEADER*) (root + offset);
					group->type_or_variation_count.s32 = sbs_CountSetEntries(set);
					group->sample_data_or_group_size.s32 = sbs_CalcSetDataSize(set);
					strncpy(((SB_SAMPLE_BANK*) sb_BankListHead)->sample_slots[count].sample_name, set, 0x32);
					offset += 0xc;
					if (group->type_or_variation_count.s32 != 0) {
						sum = 0;
						index = 0;
						group->sample_size_or_entries.p = root + offset;
						node = *(char**) (set + 0x38);
						while (node != 0 && result == 0) {
							((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
								.type_or_variation_count.u8 = sbs_GetAudioFormat(node);
							if (((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
									.type_or_variation_count.u8 != 0) {
								((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
									.sample_size_or_entries.s32 = *(int*) (node + 0x100);
								((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
									.sample_data_or_group_size.vp =
									root + group->type_or_variation_count.s32 * 12 + sum + offset;
								sum += *(int*) (node + 0x100);
								strcpy(buf, node);
								if ((m = strstr(buf, "%lang")) != 0) {
									*m = 0;
									strcat(buf, name);
									strcat(buf, node + (m - buf) + 5);
								}
								result = sbs_ReadSampleFile(
									buf,
									(char*) &((SB_SAMPLE_BLOCK_HEADER*) group->sample_size_or_entries.p)[index]
								);
							}
							else {
								result = -1;
							}
							index++;
							node = *(char**) (node + 0x104);
						}
						offset += sum + group->type_or_variation_count.s32 * 12;
					}
					count++;
					set = *(char**) (set + 0x3c);
				}
			}
			if (result == -1) {
				sb_ReleaseSampleBank(0);
			}
		}
	}
	else {
		result = -1;
	}
	if (result != -1) {
		result = 0;
	}
	return result;
}
#pragma optimize("", on)

#pragma optimize("y", off)
/* ADDRESS: GOLDTL 0x00424de0 */
int sbs_LoadSampleBanks(char* sampleListPath, char* languageSuffix)
{
	void* list_file;
	char token_buffer[0x100];
	int result;
	void* last_sample;
	SBS_SET_RECORD* last_set;
	void* sample_set;
	char* token_cursor;

	result = 0;
	last_sample = 0;
	if (sbs_BankManager == 0) {
		list_file = fopen(sampleListPath, "rt");
		if (list_file != 0) {
			sbs_BankManager = m_alloc(0x40, "sbs_Load");

			if (sbs_BankManager != 0) {
				{
					int zero_byte_count = 0x40;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (sbs_BankManager);
						int fill_len_ = (int) (zero_byte_count);

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte
					 * of eax), bytewise up to a 4-byte boundary, then dwords, then the tail.
					 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees
					 * used. Asm because the original likely used an inline asm fill macro, and no
					 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
	__asm {
		mov edi, sbs_BankManager ; edi = destination
		mov ebx, zero_byte_count ; ebx = byte count
		xor eax, eax             ; fill value 0
		lea ecx, [edi+edi*2]     ; ecx = 3 * destination
		and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx             ; bytes left after the head
		jle short L49            ; too short for the aligned path: do it all bytewise
		rep stosb                ; fill one byte at a time
		mov ecx, ebx             ; ecx = bytes after the head
		and ebx, 3               ; ebx = tail bytes
		shr ecx, 2               ; ecx = whole dwords
		rep stosd                ; fill four bytes at a time
	L49:
		add ecx, ebx             ; ecx = remaining bytes
		rep stosb                ; fill one byte at a time
	}
	/* clang-format on */
#endif
				}
				if (fscanf(list_file, "%s", sbs_BankManager) != -1) {
					for (token_cursor = strstr(sbs_BankManager, "~"); token_cursor != 0;
						 token_cursor = strstr(token_cursor + 1, "~")) {
						*token_cursor = 0x20;
					}
					while (result == 0) {
						if (fscanf(list_file, "%s", token_buffer) != -1) {
							if (strcmp(token_buffer, "{EndOfSamples}") == 0) {
								break;
							}
							if (last_sample != 0) {
								*(void**) ((char*) last_sample + 0x104) = m_alloc(0x108, "sbs_Load");
								last_sample = *(void**) ((char*) last_sample + 0x104);
							}
							else {
								last_sample = m_alloc(0x108, "sbs_Load");
								*(void**) (sbs_BankManager + 0x38) = last_sample;
							}
							if (last_sample != 0) {
								{
									int zero_byte_count = 0x108;
#ifdef NOASM
									{
										char* fill_dst_ = (char*) (last_sample);
										int fill_len_ = (int) (zero_byte_count);

										while (fill_len_-- > 0) {
											*fill_dst_++ = 0;
										}
									}
#else
									/* Block fill: sets the ebx bytes at edi to zero (value variant:
									 * to the low byte of eax), bytewise up to a 4-byte boundary,
									 * then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
									 * the compiler saves the ebx and edi it sees used. Asm because
									 * the original likely used an inline asm fill macro, and no
									 * MSVC 6 memset spelling emits this sequence
									 * (docs/handwritten-asm.md). */
									/* clang-format off */
		__asm {
			mov edi, last_sample     ; edi = destination
			mov ebx, zero_byte_count ; ebx = byte count
			xor eax, eax             ; fill value 0
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short L77            ; too short for the aligned path: do it all bytewise
			rep stosb                ; fill one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep stosd                ; fill four bytes at a time
		L77:
			add ecx, ebx             ; ecx = remaining bytes
			rep stosb                ; fill one byte at a time
		}
		/* clang-format on */
#endif
								}
								for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0;
									 token_cursor = strstr(token_cursor + 1, "~")) {
									*token_cursor = 0x20;
								}
								strncpy(last_sample, token_buffer, 0x100);
								token_cursor = strstr(token_buffer, "%lang");
								if (token_cursor != 0) {
									*token_cursor = 0;
									strcat(token_buffer, languageSuffix);
									strcat(token_buffer, (char*) last_sample + (token_cursor - token_buffer) + 5);
								}
								*(int*) ((char*) last_sample + 0x100) = sbs_GetFileSize(token_buffer);
							}
							else {
								result = -1;
								break;
							}
						}
						else {
							result = -1;
							break;
						}
					}
				}
				else {
					result = -1;
				}
				last_set = 0;
				while (result == 0) {
					last_sample = 0;
					if (fscanf(list_file, "%s", token_buffer) != -1) {
						if (strcmp(token_buffer, "{EndOfSampleBank}") == 0) {
							break;
						}
						if (last_set != 0) {
							last_set->next_set.vp = m_alloc(0x40, "sbs_Load");
							sample_set = last_set->next_set.vp;
						}
						else {
							sample_set = m_alloc(0x40, "sbs_Load");
							*(void**) (sbs_BankManager + 0x3c) = sample_set;
						}
						if (sample_set != 0) {
							{
								int zero_byte_count = 0x40;
#ifdef NOASM
								{
									char* fill_dst_ = (char*) (sample_set);
									int fill_len_ = (int) (zero_byte_count);

									while (fill_len_-- > 0) {
										*fill_dst_++ = 0;
									}
								}
#else
								/* Block fill: sets the ebx bytes at edi to zero (value variant: to
								 * the low byte of eax), bytewise up to a 4-byte boundary, then
								 * dwords, then the tail. Clobbers eax, ebx, ecx and edi; the
								 * compiler saves the ebx and edi it sees used. Asm because the
								 * original likely used an inline asm fill macro, and no MSVC 6
								 * memset spelling emits this sequence (docs/handwritten-asm.md). */
								/* clang-format off */
		__asm {
			mov edi, sample_set      ; edi = destination
			mov ebx, zero_byte_count ; ebx = byte count
			xor eax, eax             ; fill value 0
			lea ecx, [edi+edi*2]     ; ecx = 3 * destination
			and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx             ; bytes left after the head
			jle short L116           ; too short for the aligned path: do it all bytewise
			rep stosb                ; fill one byte at a time
			mov ecx, ebx             ; ecx = bytes after the head
			and ebx, 3               ; ebx = tail bytes
			shr ecx, 2               ; ecx = whole dwords
			rep stosd                ; fill four bytes at a time
		L116:
			add ecx, ebx             ; ecx = remaining bytes
			rep stosb                ; fill one byte at a time
		}
		/* clang-format on */
#endif
							}
							for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0;
								 token_cursor = strstr(token_cursor + 1, "~")) {
								*token_cursor = 0x20;
							}
							strncpy(sample_set, token_buffer, 0x32);
							for (;;) {
								if (fscanf(list_file, "%s", token_buffer) != -1) {
									if (strcmp(token_buffer, "{EndOfVariation}") == 0) {
										break;
									}
									if (last_sample != 0) {
										*(void**) ((char*) last_sample + 0x104) = m_alloc(0x108, "sbs_Load");
										last_sample = *(void**) ((char*) last_sample + 0x104);
									}
									else {
										*(void**) ((char*) sample_set + 0x38) = m_alloc(0x108, "sbs_Load");
										last_sample = *(void**) ((char*) sample_set + 0x38);
									}
									if (last_sample != 0) {
										{
											int zero_byte_count = 0x108;
#ifdef NOASM
											{
												char* fill_dst_ = (char*) (last_sample);
												int fill_len_ = (int) (zero_byte_count);

												while (fill_len_-- > 0) {
													*fill_dst_++ = 0;
												}
											}
#else
											/* Block fill: zero (or, for the value variant, fill with the low
			 * byte of eax) the ebx bytes at edi: bytewise up to a 4-byte
			 * boundary, then dwords, then the tail. Inputs: edi destination,
			 * ebx byte count. Clobbers eax, ebx, ecx and edi; the compiler
			 * saves the ebx and edi it sees used. Asm because the original
			 * likely used an inline asm fill macro, and no MSVC 6 memset
			 * spelling emits this sequence (docs/handwritten-asm.md). */
											/* clang-format off */
			__asm {
				mov edi, last_sample     ; edi = destination
				mov ebx, zero_byte_count ; ebx = byte count
				xor eax, eax             ; fill value 0
				lea ecx, [edi+edi*2]     ; ecx = 3 * destination
				and ecx, 3               ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx             ; bytes left after the head
				jle short L141           ; too short for the aligned path: do it all bytewise
				rep stosb                ; fill one byte at a time
				mov ecx, ebx             ; ecx = bytes after the head
				and ebx, 3               ; ebx = tail bytes
				shr ecx, 2               ; ecx = whole dwords
				rep stosd                ; fill four bytes at a time
			L141:
				add ecx, ebx             ; ecx = remaining bytes
				rep stosb                ; fill one byte at a time
			}
			/* clang-format on */
#endif
										}
										for (token_cursor = strstr(token_buffer, "~"); token_cursor != 0;
											 token_cursor = strstr(token_cursor + 1, "~")) {
											*token_cursor = 0x20;
										}
										strncpy(last_sample, token_buffer, 0x100);
										token_cursor = strstr(token_buffer, "%lang");
										if (token_cursor != 0) {
											*token_cursor = 0;
											strcat(token_buffer, languageSuffix);
											strcat(
												token_buffer,
												(char*) last_sample + (token_cursor - token_buffer) + 5
											);
										}
										*(int*) ((char*) last_sample + 0x100) = sbs_GetFileSize(token_buffer);
										if (*(int*) ((char*) last_sample + 0x100) != 0) {
											*(int*) (sbs_BankManager + 0x34) += *(int*) ((char*) last_sample + 0x100);
											*(int*) ((char*) sample_set + 0x34) +=
												*(int*) ((char*) last_sample + 0x100);
										}
									}
									else {
										result = -1;
										goto done;
									}
								}
								else {
									result = -1;
									goto done;
								}
							}
							last_set = sample_set;
						}
						else {
							result = -1;
							break;
						}
					}
					else {
						result = -1;
						break;
					}
				}
			}
			else {
				result = -1;
			}
		done:
			fclose(list_file);
			return result;
		}
	}
	return -1;
}
#pragma optimize("", on)

/* Writes the sample bank as text, blanks in names replaced by '~'. */
/* ADDRESS: GOLDTL 0x00425310 */
int sbs_WriteSampleBank(const char* output_path)
{
	int result;
	FILE* output_file;
	char* space;
	char* sample_entry;
	char* variation_set;

	result = 0;
	if (sbs_BankManager != 0 && (output_file = fopen(output_path, "wt")) != 0) {
		for (space = strstr(sbs_BankManager, " "); space != 0; space = strstr(space, " ")) {
			*space++ = '~';
		}
		fprintf(output_file, "%s\n", sbs_BankManager);
		for (sample_entry = ((SBS_SET_RECORD*) sbs_BankManager)->first_sample.p; sample_entry != 0;
			 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
			for (space = strstr(sample_entry, " "); space != 0; space = strstr(space, " ")) {
				*space++ = '~';
			}
			fprintf(output_file, "%s\n", sample_entry);
		}
		fprintf(output_file, "{EndOfSamples}\n");
		for (variation_set = ((SBS_SET_RECORD*) sbs_BankManager)->next_set.p; variation_set != 0;
			 variation_set = ((SBS_SET_RECORD*) variation_set)->next_set.p) {
			for (space = strstr(variation_set, " "); space != 0; space = strstr(space, " ")) {
				*space++ = '~';
			}
			fprintf(output_file, "%s\n", variation_set);
			for (sample_entry = ((SBS_SET_RECORD*) variation_set)->first_sample.p; sample_entry != 0;
				 sample_entry = ((SBS_SAMPLE_ENTRY*) sample_entry)->next_sample) {
				for (space = strstr(sample_entry, " "); space != 0; space = strstr(space, " ")) {
					*space++ = '~';
				}
				fprintf(output_file, "%s\n", sample_entry);
			}
			fprintf(output_file, "{EndOfVariation}\n");
		}
		fprintf(output_file, "{EndOfSampleBank}\n");
		fclose(output_file);
		sbs_BankCount = 0;
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x004254c0 */
int sbs_SaveBankFile(char* path)
{
	int r;
	FILE* f;

	r = 0;
	if (MemUsed != 0) {
		f = fopen(path, "wb");
		if (f != 0) {
			if (fwrite(*(void**) &sb_BankListHead, sbs_CalcCompiledSize(), 1, f) != 1) {
				r = -1;
			}
			fclose(f);
		}
	}
	return r;
}

/* ADDRESS: GOLDTL 0x00425520 */
int sbs_IsSamplePlaying(void)
{
	int r;

	r = 0;
	if ((int) sbs_ActivePreviewSample != 0) {
		if (msx_GetSampleStatus((int) sbs_ActivePreviewSample) == 4) {
			r = 1;
		}
	}
	return r;
}

/* ADDRESS: GOLDTL 0x00425550 */
int sbs_PlaySample(char* name, char* ext)
{
	char path[0x104];
	volatile int result;
	char* found;
	char* file;
	SBS_SET_RECORD* data;
	int size;
	int index;

	result = 0;
	file = strstr(name, ".");
	if (file != 0) {
		if ((int) sbs_ActivePreviewSample == 0) {
			if (msx_AllocateSampleHandle(sb_WaveDriver, &sbs_ActivePreviewSample) == -1) {
				goto fail;
			}
		}
		msx_InitSample((int) sbs_ActivePreviewSample);
		if (sbs_PreviewSampleData != 0) {
			m_FreeTracked(sbs_PreviewSampleData);
			sbs_PreviewSampleData = 0;
		}
		strcpy(path, name);
		found = strstr(path, "%lang");
		if (found != 0) {
			*found = 0;
			strcat(path, ext);
			strcat(path, name + (found - path) + 5);
		}
		size = sbs_GetFileSize(path);
		if (size == 0) {
			goto fail;
		}
		sbs_PreviewSampleData = m_alloc(size, "sbs_PlaySample");
		if (sbs_PreviewSampleData == 0) {
			goto fail;
		}
		file = fopen(path, "rb");
		if (file != 0) {
			if (fread(sbs_PreviewSampleData, size, 1, file) == 1) {
				if (sbs_GetAudioFormat(name) == 1) {
					found = ".wav";
				}
				else {
					found = ".mp3";
				}
				if (msx_SetSampleData((int) sbs_ActivePreviewSample, found, sbs_PreviewSampleData, size) == 0) {
					msx_StartSample((int) sbs_ActivePreviewSample);
				}
				else {
					m_FreeTracked(sbs_PreviewSampleData);
					sbs_PreviewSampleData = 0;
					result = -1;
				}
			}
			else {
				m_FreeTracked(sbs_PreviewSampleData);
				sbs_PreviewSampleData = 0;
				result = -1;
			}
			fclose(file);
			return result;
		}
		m_FreeTracked(sbs_PreviewSampleData);
		sbs_PreviewSampleData = 0;
	fail:
		result = -1;
		return result;
	}
	else {
		size = sbs_CountSetEntries(name);
		index = rand() % size;
		data = sbs_FindSet(name);
		if (data != 0) {
			found = data->first_sample.p;
			while (found != 0 && index-- != 0) {
				found = ((SBS_SAMPLE_ENTRY*) found)->next_sample;
			}
			if (found != 0) {
				int child_result;

				child_result = sbs_PlaySample(found, ext);
				result = child_result;
				return child_result;
			}
			return result;
		}
		goto fail;
	}
}

/* ADDRESS: GOLDTL 0x004257f0 */
void msx_StopActiveSample(void)
{
	if (sbs_ActivePreviewSample != 0) {
		msx_StopSample((int) sbs_ActivePreviewSample);
	}
}

/* ADDRESS: GOLDTL 0x00425810 */
int sbs_DestroySB(void)
{
	int result = 0;

	if (sbs_BankManager != 0) {
		sbs_FreeSampleBank(0);
		sbs_UnloadSoundBanks(0);
		m_FreeTracked(sbs_BankManager);
		sbs_BankManager = 0;
		sbs_BankCount = result;
	}
	else {
		result = -1;
	}
	return result;
}

/* ADDRESS: GOLDTL 0x00425850 */
int sbs_GetSBCount(void)
{
	return sbs_BankCount;
}

/* ADDRESS: GOLDTL 0x00425860 */
void sb_InitDefault(void)
{
	sb_Init(0, 3, 2, 0x10, 0xac44);
}

/* ADDRESS: GOLDTL 0x00425880 */
void sb_ShutdownAudio(void)
{
	sbs_DestroySB();
	if (sbs_ActivePreviewSample != 0) {
		msx_ReleaseSampleHandle((int) sbs_ActivePreviewSample);
		sbs_ActivePreviewSample = 0;
	}
	if (sbs_PreviewSampleData != 0) {
		m_FreeTracked(sbs_PreviewSampleData);
		sbs_PreviewSampleData = 0;
	}
	d3snd_Shutdown();
}

/* ADDRESS: GOLDTL 0x004258d0 */
int msx_CountActiveVoices(void)
{
	int count;
	int i;

	count = 0;
	if (sb_Voices != 0) {
		for (i = 0; i < sb_VoiceCount; i++) {
			if (((Voice*) sb_Voices)[i].sample != 0) {
				if (msx_GetSampleStatus(((Voice*) sb_Voices)[i].sample_handle) ==
					4) { /* NOLINT(bugprone-branch-clone): keep native branch layout. */
					count++;
				}
				else if (
					((Voice*) sb_Voices)[i].repeat_interval != 0 && ((Voice*) sb_Voices)[i].loop_count != 1 &&
					(((Voice*) sb_Voices)[i].playback_flags & 0xe) == 0
				) {
					count++;
				}
				else if ((((Voice*) sb_Voices)[i].playback_flags & 0x10) != 0) {
					count++;
				}
			}
		}
	}
	return count;
}

/* ADDRESS: GOLDTL 0x00425940 */
int sb_CountFlaggedVoices(void)
{
	int count;
	int remaining_voices;
	int voice_table_address;
	SOUND_VOICE* voice_cursor;

	count = 0;
	voice_table_address = *(int*) &sb_Voices;
	if (voice_table_address != 0) {
		remaining_voices = sb_VoiceCount;
		if (remaining_voices > 0) {
			voice_cursor = (SOUND_VOICE*) voice_table_address;
			for (; remaining_voices != 0; remaining_voices--) {
				if (voice_cursor->playback_flags & 0x10) {
					count++;
				}
				voice_cursor++;
			}
		}
	}
	return count;
}

#endif
/* ADDRESS: GOLDDETL 0x004206b0 */
/* ADDRESS: GOLD 0x004273c0 */
/* ADDRESS: GOLDTL 0x00425970 */
/* ADDRESS: GOLDDE 0x004273c0 */
int sbs_IsReady(void)
{
	return sb_WaveDriver != 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Loads every sample of the bank, substituting the language for "%lang". */
/* ADDRESS: GOLDTL 0x00425980 */
int sbs_UpdateSampleSizes(char* lang)
{
	char* sample_set;
	char sample_path[0x100];
	char set_name[0x100];
	char* sample_entry;
	char* language_marker;

	if (sbs_BankManager != 0) {
		sample_entry = (char*) sbs_GetFirstRootSample((int) sample_path, 0x100);
		((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes = 0;
		while (sample_entry != 0) {
			language_marker = strstr(sample_path, "%lang");
			if (language_marker != 0) {
				*language_marker = 0;
				strcat(sample_path, lang);
				strcat(sample_path, sample_entry + (language_marker - sample_path) + 5);
			}
			((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes = sbs_GetFileSize(sample_path);
			if (((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes == 0) {
				return -1;
			}
			((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
				((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
			sample_entry = sbs_GetNextSample(sample_entry, sample_path, 0x100);
		}
		for (sample_set = sbs_GetFirstSet(set_name, 0x100); sample_set != 0;
			 sample_set = sbs_GetNextSet(sample_set, set_name, 0x100)) {
			sample_entry = sbs_GetFirstSetSample(set_name, sample_path, 0x100);
			((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes = 0;
			while (sample_entry != 0) {
				language_marker = strstr(sample_path, "%lang");
				if (language_marker != 0) {
					*language_marker = 0;
					strcat(sample_path, lang);
					strcat(sample_path, sample_entry + (language_marker - sample_path) + 5);
				}
				((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes = sbs_GetFileSize(sample_path);
				if (((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes == 0) {
					return -1;
				}
				((SBS_SET_RECORD*) sbs_BankManager)->total_sample_file_bytes +=
					((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
				((SBS_SET_RECORD*) sample_set)->total_sample_file_bytes +=
					((SBS_SAMPLE_ENTRY*) sample_entry)->file_size_bytes;
				sample_entry = sbs_GetNextSample(sample_entry, sample_path, 0x100);
			}
		}
		return 0;
	}
	return -1;
}

#endif
