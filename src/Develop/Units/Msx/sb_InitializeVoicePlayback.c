extern volatile int gm_GameTicks;

#include "Develop/Units/Msx/msx.h"
int sb_LoadEntry(int bankHandle, int* sampleRecord);
int rand(void);
void msx_SetSampleVolume(int sampleHandle, int volume);
void msx_SetSamplePan(int sampleHandle, int pan);
void msx_SetSampleLoopCount(int sampleHandle, int loopCount);
void msx_StartSample(int sampleHandle);

#if defined(REBREW_GOLD)
#include "msx_handle_ops.h"
/* Native Gold callees have independent provider names. */
#define sb_LoadEntry ((int (*)(int, int*)) 0x426660)
#define msx_SetSampleVolume msx_SetSampleVolumeChecked
#define msx_SetSamplePan msx_SetSamplePanChecked
#define msx_SetSampleLoopCount msx_SetSampleLoopCountChecked
#define msx_StartSample ((void (*)(int)) 0x42bd30)
#endif

/* Inferred name: configures and starts an allocated voice. */
/* ADDRESS: GOLD 0x00427110 */
int sb_InitializeVoicePlayback(int* voice, int fadeIn, int loopLimit)
{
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
	sampleRecord = (char*) voice[1];
	if (*(int*) (sampleRecord + 0x38) == 0) {
		bankHandle = (int) sb_FindSampleBank(sampleRecord);
		if (bankHandle == 0) {
			result = -1;
			goto done;
		}
		result = sb_LoadEntry(bankHandle, (int*) sampleRecord);
		if (result != 0) {
			goto done;
		}
	}
	sampleRecord = (char*) voice[1];
	sampleType = *(unsigned char*) (sampleRecord + 0x36);
	if (sampleType == 1) {
		sampleEntry = (char*) *(int*) (sampleRecord + 0x38);
	}
	else if (sampleType == 2) {
		sampleGroup = (int*) *(int*) (sampleRecord + 0x38);
		if ((*(unsigned char*) ((char*) voice + 0x14) & 4) != 0) {
			sampleIndex = voice[8];
		}
		else {
			sampleIndex = rand() % sampleGroup[0];
		}
		sampleEntry = (char*) (sampleIndex * 0xc + sampleGroup[1]);
	}
	else {
		result = -1;
		goto done;
	}
	sampleType = *(unsigned char*) sampleEntry;
	if (sampleType == 1) {
#if defined(REBREW_GOLD)
		fileExtension = 0x5f8310;
#else
		fileExtension = 0x678fb8;
#endif
	}
	else if (sampleType == 2) {
#if defined(REBREW_GOLD)
		fileExtension = 0x5f8308;
#else
		fileExtension = 0x678fb0;
#endif
	}
	else {
		result = -1;
		goto done;
	}
	if (msx_SetSampleData(*voice, fileExtension, *(int*) (sampleEntry + 8), *(int*) (sampleEntry + 4)) == -1) {
		result = -1;
	}
	else {
		if (fadeIn != 0) {
			voice[4] = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
			voice[5] |= 1;
			msx_SetSampleVolume(*voice, 0);
		}
		else {
			msx_SetSampleVolume(*voice, voice[9]);
		}
		msx_SetSamplePan(*voice, voice[10]);
		if ((*(unsigned char*) ((char*) voice + 0x14) & 4) == 0 && loopLimit != 0) {
			msx_SetSampleLoopCount(*voice, 1);
			voice[7] = 0;
			voice[6] = loopLimit;
		}
		else {
			msx_SetSampleLoopCount(*voice, voice[3]);
			voice[6] = 0;
		}
		startTick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
		((int*) voice[1])[0xf] = voice[2] = startTick;
		voice[5] &= ~8;
		msx_StartSample(*voice);
	}
done:
	return result;
}
