#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
int sb_LoadEntry(int bankHandle, int* sampleRecord);
int rand(void);
void msx_SetSampleVolume(int sampleHandle, int volume);
void msx_SetSamplePan(int sampleHandle, int pan);
void msx_SetSampleLoopCount(int sampleHandle, int loopCount);
void msx_StartSample(int sampleHandle);

/* ADDRESS: GOLDTL 0x00423670 */
/* ADDRESS: GOLDDE 0x00420400 */
int sb_StartVoice(int* voice, int fadeIn, int loopLimit)
{
	SOUND_VOICE* voiceState;
	int result;
	char* sampleRecord;
	int* sampleGroup;
	char* sampleEntry;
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
	sampleRecord = (char*) voiceState->sample;
	if (*(int*) (sampleRecord + 0x38) == 0) {
		bankHandle = (int) sb_FindSampleBank(sampleRecord);
		if (bankHandle != 0) {
			result = sb_LoadEntry(bankHandle, (int*) sampleRecord);
		}
		else {
			result = -1;
		}
	}
	if (result == 0) {
		sampleRecord = (char*) voiceState->sample;
		sampleType = *(unsigned char*) (sampleRecord + 0x36);
		if (sampleType == 1) {
			sampleEntry = (char*) *(int*) (sampleRecord + 0x38);
		}
		else if (sampleType == 2) {
			sampleGroup = (int*) *(int*) (sampleRecord + 0x38);
			if ((voiceState->playback_flags & 4) != 0) {
				sampleIndex = voiceState->priority;
			}
			else {
				sampleIndex = rand() % sampleGroup[0];
			}
			sampleEntry = (char*) sampleGroup[1] + sampleIndex * 0xc;
		}
		else {
			result = -1;
		}
		if (result == 0) {
			sampleType = *(unsigned char*) sampleEntry;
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
						*(int*) (sampleEntry + 8),
						*(int*) (sampleEntry + 4)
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
					((int*) voiceState->sample)[0xf] = voiceState->last_start_tick = startTick;
					voiceState->playback_flags &= ~8;
					msx_StartSample(voiceState->sample_handle);
				}
			}
		}
	}
	return result;
}
