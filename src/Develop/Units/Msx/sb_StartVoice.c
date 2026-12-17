#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_bank_sample_slot.h"
int sb_LoadEntry(int bank_handle, int* sampleRecord);
int rand(void);
void msx_SetSampleVolume(int sampleHandle, int volume);
void msx_SetSamplePan(int sampleHandle, int pan);
void msx_SetSampleLoopCount(int sampleHandle, int loopCount);
void msx_StartSample(int sampleHandle);

/* ADDRESS: GOLDTL 0x00423670 */
/* ADDRESS: GOLDDETL 0x00420400 */
int sb_StartVoice(int* voice, int fadeIn, int loopLimit)
{
	SOUND_VOICE* voice_state;
	int result;
	SB_BANK_SAMPLE_SLOT* sample_slot;
	SB_SAMPLE_BLOCK_HEADER* variation_group;
	SB_SAMPLE_BLOCK_HEADER* sample_entry;
	unsigned char sample_type;
	int bank_handle;
	int file_extension;
	int variation_index;
	int start_tick;

	result = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	voice_state = (SOUND_VOICE*) voice;
	sample_slot = (SB_BANK_SAMPLE_SLOT*) voice_state->sample;
	if (sample_slot->loaded_payload == 0) {
		bank_handle = (int) sb_FindSampleBank((char*) sample_slot);
		if (bank_handle != 0) {
			result = sb_LoadEntry(bank_handle, (int*) sample_slot);
		}
		else {
			result = -1;
		}
	}
	if (result == 0) {
		sample_slot = (SB_BANK_SAMPLE_SLOT*) voice_state->sample;
		sample_type = sample_slot->sample_type;
		if (sample_type == 1) {
			sample_entry = sample_slot->loaded_payload;
		}
		else if (sample_type == 2) {
			variation_group = sample_slot->loaded_payload;
			if ((voice_state->playback_flags & 4) != 0) {
				variation_index = voice_state->priority;
			}
			else {
				variation_index = rand() % variation_group->type_or_variation_count.s32;
			}
			sample_entry = (SB_SAMPLE_BLOCK_HEADER*) variation_group->sample_size_or_entries.p + variation_index;
		}
		else {
			result = -1;
		}
		if (result == 0) {
			sample_type = sample_entry->type_or_variation_count.u8;
			if (sample_type == 1) {
				file_extension = (int) ".wav";
			}
			else if (sample_type == 2) {
				file_extension = (int) ".mp3";
			}
			else {
				result = -1;
			}
			if (result == 0) {
				if (msx_SetSampleData(
						voice_state->sample_handle,
						file_extension,
						sample_entry->sample_data_or_group_size.s32,
						sample_entry->sample_size_or_entries.s32
					) == -1) {
					result = -1;
				}
				else {
					if (fadeIn != 0) {
						voice_state->fade_start_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
						voice_state->playback_flags |= 1;
						msx_SetSampleVolume(voice_state->sample_handle, 0);
					}
					else {
						msx_SetSampleVolume(voice_state->sample_handle, voice_state->vol);
					}
					msx_SetSamplePan(voice_state->sample_handle, voice_state->pan);
					if ((voice_state->playback_flags & 4) == 0 && loopLimit != 0) {
						msx_SetSampleLoopCount(voice_state->sample_handle, 1);
						voice_state->repeat_start_tick = 0;
						voice_state->repeat_interval = loopLimit;
					}
					else {
						msx_SetSampleLoopCount(voice_state->sample_handle, voice_state->loop_count);
						voice_state->repeat_interval = 0;
					}
					start_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
					((SB_BANK_SAMPLE_SLOT*) voice_state->sample)->last_play_tick = voice_state->last_start_tick =
						start_tick;
					voice_state->playback_flags &= ~8;
					msx_StartSample(voice_state->sample_handle);
				}
			}
		}
	}
	return result;
}
