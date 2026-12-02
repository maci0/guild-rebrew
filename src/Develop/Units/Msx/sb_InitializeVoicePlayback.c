extern int sb_WaveDriver;
extern volatile int gm_GameTicks;

#include "Develop/Units/Msx/msx.h"
int __cdecl sb_LoadEntry(int a0, int* a1);
int __cdecl rand(void);
int __cdecl msx_SetSampleData(int a0, int a1, int a2, int a3);
void __cdecl msx_SetSampleVolume(int a0, int a1);
void __cdecl msx_SetSamplePan(int a0, int a1);
void __cdecl msx_SetSampleLoopCount(int a0, int a1);
void __cdecl msx_StartSample(int a0);

#if defined(REBREW_GOLD)
int __cdecl fcn_0042bdc0(int, int);
int __cdecl fcn_0042be00(int, int);
int __cdecl fcn_0042be40(int, int);
/* Native Gold callees have independent provider names. */
#define sb_LoadEntry ((int (__cdecl *)(int, int *))0x426660)
#define msx_SetSampleVolume fcn_0042bdc0
#define msx_SetSamplePan fcn_0042be00
#define msx_SetSampleLoopCount fcn_0042be40
#define msx_StartSample ((void (__cdecl *)(int))0x42bd30)
#endif

/* Inferred name: configures and starts an allocated voice. */
int __cdecl sb_InitializeVoicePlayback(int* voice, int fade_in, int limit)
{
	int result;
	char* ent;
	int* p2;
	char* entry;
	unsigned char type;
	int v;
	int index;
	int stamp;

	result = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	ent = (char*) voice[1];
	if (*(int*) (ent + 0x38) == 0) {
		v = sb_FindSampleBank((int*) ent);
		if (v == 0) {
			result = -1;
			goto done;
		}
		result = sb_LoadEntry(v, (int*) ent);
		if (result != 0) {
			goto done;
		}
	}
	ent = (char*) voice[1];
	type = *(unsigned char*) (ent + 0x36);
	if (type == 1) {
		entry = (char*) *(int*) (ent + 0x38);
	} else if (type == 2) {
		p2 = (int*) *(int*) (ent + 0x38);
		if ((*(unsigned char*) ((char*) voice + 0x14) & 4) != 0) {
			index = voice[8];
		} else {
			index = rand() % p2[0];
		}
		entry = (char*) p2[1] + index * 0xc;
	} else {
		result = -1;
		goto done;
	}
	type = *(unsigned char*) entry;
	if (type == 1) {
		#if defined(REBREW_GOLD)
        v = 0x5f8310;
#else
        v = 0x678fb8;
#endif
	} else if (type == 2) {
		#if defined(REBREW_GOLD)
        v = 0x5f8308;
#else
        v = 0x678fb0;
#endif
	} else {
		result = -1;
		goto done;
	}
	if (msx_SetSampleData(*voice, v, *(int*) (entry + 8), *(int*) (entry + 4)) == -1) {
		result = -1;
		goto done;
	}
	if (fade_in != 0) {
		voice[4] = (gm_GameTicks * 2 + gm_GameTicks) * 4
			+ gm_GameTicks;
		voice[5] |= 1;
		msx_SetSampleVolume(*voice, 0);
	} else {
		msx_SetSampleVolume(*voice, voice[9]);
	}
	msx_SetSamplePan(*voice, voice[10]);
	if ((*(unsigned char*) ((char*) voice + 0x14) & 4) == 0 && limit != 0) {
		msx_SetSampleLoopCount(*voice, 1);
		voice[7] = 0;
		voice[6] = limit;
	} else {
		msx_SetSampleLoopCount(*voice, voice[3]);
		voice[6] = 0;
	}
	stamp = (gm_GameTicks * 2 + gm_GameTicks) * 4
		+ gm_GameTicks;
	((int*) voice[1])[0xf] = voice[2] = stamp;
	voice[5] &= ~8;
	msx_StartSample(*voice);
done:
	return result;
}
