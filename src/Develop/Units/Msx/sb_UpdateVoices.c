#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
extern char* sb_Voices;

extern void msx_SetSampleVolume(int sampleHandle, int volume);
extern void sb_StopVoice(void* voiceState, int fade);
extern void sb_StartVoice(void* voiceState, int fadeIn, int loopLimit);

typedef struct {
	int obj;
	int ptr04;
	int ptr08;
	int count0c;
	int start10;
	int flags14;
	int limit18;
	int stamp1c;
	int pad20;
	int speed24;
	int pad28;
	void (*callback)(void* self);
} VOICE_FADE_STATE;

/* ADDRESS: GOLDTL 0x00422150 */
/* ADDRESS: GOLDDE 0x0041f010 */
/* ADDRESS: GOLD 0x00425d20 */
void sb_UpdateVoices(void)
{
	int now;
	VOICE_FADE_STATE* voiceState;
	int i;
	unsigned int value;
	int dt;

	if (sb_WaveDriver == 0) {
		return;
	}
	if (sb_VoicesFadingOut == 0) {
		if (sb_SampleFadeDuration == 0) {
			return;
		}
		now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		i = 0;
		if (sb_VoiceCount <= 0) {
			return;
		}
		do {
			voiceState = (VOICE_FADE_STATE*) (sb_Voices + i * 0x30);
			if (voiceState->ptr04 != 0) {
				if (voiceState->flags14 & 0x10) {
					*(int*) (voiceState->ptr04 + 0x3c) = now;
					voiceState->ptr08 = now;
				}
				if (msx_GetSampleStatus(voiceState->obj) == 4) {
					if (voiceState->flags14 & 3) {
						if ((unsigned int) (now - voiceState->start10) < (unsigned int) sb_SampleFadeDuration) {
							if (voiceState->flags14 & 1) {
								msx_SetSampleVolume(
									voiceState->obj,
									((float) (unsigned int) (now - voiceState->start10) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voiceState->speed24)
								);
							}
							else {
								msx_SetSampleVolume(
									voiceState->obj,
									((float) (unsigned int) (voiceState->start10 - now + sb_SampleFadeDuration) /
									 (unsigned int) sb_SampleFadeDuration * (unsigned int) voiceState->speed24)
								);
							}
						}
						else if (voiceState->flags14 & 2) {
							msx_EndSample(voiceState->obj);
							value = voiceState->flags14 | 8;
							*(volatile int*) &voiceState->flags14 = value;
							voiceState->start10 = 0;
							voiceState->flags14 = voiceState->flags14 & ~3;
						}
						else {
							msx_SetSampleVolume(voiceState->obj, voiceState->speed24);
							voiceState->flags14 = voiceState->flags14 & ~3;
							voiceState->start10 = 0;
						}
					}
				}
				else if (voiceState->limit18 != 0 && voiceState->count0c != 1 && (voiceState->flags14 & 0xe) == 0) {
					if (voiceState->stamp1c != 0) {
						if ((unsigned int) (voiceState->stamp1c + voiceState->limit18) <
							(unsigned int) (gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks)) {
							if (voiceState->count0c != 0) {
								voiceState->count0c--;
							}
							sb_StartVoice(voiceState, 0, voiceState->limit18);
						}
					}
					else {
						voiceState->stamp1c = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					}
				}
				else if (voiceState->callback != 0) {
					voiceState->callback(voiceState);
					voiceState->callback = 0;
				}
			}
			i++;
		} while (i < sb_VoiceCount);
	}
	else {
		now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
		i = 0;
		value = 1;
		if (sb_VoiceCount > 0) {
			do {
				voiceState = (VOICE_FADE_STATE*) (sb_Voices + i * 0x30);
				if (voiceState->ptr04 != 0 && msx_GetSampleStatus(voiceState->obj) == 4) {
					value = 0;
					now = gm_GameTicks * 8 + gm_GameTicks * 4 + gm_GameTicks;
					if ((unsigned int) (now - voiceState->start10) < (unsigned int) sb_StopAllFadeDuration) {
						msx_SetSampleVolume(
							voiceState->obj,
							((float) (unsigned int) (now - voiceState->start10) /
							 (unsigned int) sb_StopAllFadeDuration * (unsigned int) voiceState->speed24)
						);
					}
					else {
						sb_StopVoice(voiceState, 0);
					}
				}
				i++;
			} while (i < sb_VoiceCount);
		}
		sb_VoicesFadingOut = value == 0 ? 1 : 0;
	}
}
