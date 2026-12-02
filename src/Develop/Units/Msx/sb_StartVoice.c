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

/* ADDRESS: GOLDTL 0x00423670 */
/* ADDRESS: GOLDDE 0x00420400 */
int __cdecl sb_StartVoice(int* voice, int fade_in, int limit)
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
		if (v != 0) {
			result = sb_LoadEntry(v, (int*) ent);
		} else {
			result = -1;
		}
	}
	if (result == 0) {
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
		}
		if (result == 0) {
			type = *(unsigned char*) entry;
			if (type == 1) {
				v = (int) ".wav";
			} else if (type == 2) {
				v = (int) ".mp3";
			} else {
				result = -1;
			}
			if (result == 0) {
				if (msx_SetSampleData(*voice, v, *(int*) (entry + 8), *(int*) (entry + 4)) == -1) {
					result = -1;
				} else {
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
				}
			}
		}
	}
	return result;
}
