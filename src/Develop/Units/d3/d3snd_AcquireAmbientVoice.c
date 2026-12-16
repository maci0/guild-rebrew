#include <string.h>

extern int d3snd_AmbientVoiceSlotA;
extern int d3snd_AmbientVoiceSlotB;
extern char str_6776b8[];

int d3snd_GetObjectVoiceStatus(char*);
void d3snd_SetVoiceFlag0x10(int*, int);
int sb_PrepareVoice(int, char*);

#if defined(REBREW_GOLD)
/* Native Gold ambient slots, handles, sample names and direct callees. */
#define D3_AMBIENT_SLOT_A 0x631148
#define D3_AMBIENT_SLOT_B 0x63119c
void d3snd_SetVoiceFlag0x10(int*, int);
#define strncpy strncpy
#else
#define D3_AMBIENT_SLOT_A 0x6b5d20
#define D3_AMBIENT_SLOT_B 0x6b5d74
#endif

/* ADDRESS: GOLDTL 0x00419640 */
/* ADDRESS: GOLDDE 0x00417380 */
/* ADDRESS: GOLD 0x00418080 */
unsigned int d3snd_AcquireAmbientVoice(int sampleIndex, int* cacheSlot)
{
	unsigned int r;
	char* name;
	int* voice;

	r = 0;
	switch (*cacheSlot) {
	case 1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			r = D3_AMBIENT_SLOT_A;
			if (d3snd_AmbientVoiceSlotA != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotA, 0);
			}
			voice = (int*) sb_PrepareVoice(0, str_6776b8 + sampleIndex * 0x19);
			d3snd_AmbientVoiceSlotA = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_A, (char*) ((int*) d3snd_AmbientVoiceSlotA)[1] + 4, 0x32);
				*cacheSlot = 0;
				break;
			}
			r = 0;
			*cacheSlot = r;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_A, str_6776b8 + sampleIndex * 0x19) == 0) {
			r = D3_AMBIENT_SLOT_A;
		}
		break;
	case -1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			r = D3_AMBIENT_SLOT_A;
			if (d3snd_AmbientVoiceSlotA != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotA, 0);
			}
			voice = (int*) sb_PrepareVoice(0, str_6776b8 + sampleIndex * 0x19);
			d3snd_AmbientVoiceSlotA = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_A, (char*) ((int*) d3snd_AmbientVoiceSlotA)[1] + 4, 0x32);
				*cacheSlot = 0;
				break;
			}
			r = 0;
			break;
		}
		name = str_6776b8 + sampleIndex * 0x19;
		if (strcmp((char*) D3_AMBIENT_SLOT_A, name) == 0) {
			r = D3_AMBIENT_SLOT_A;
			*cacheSlot = 0;
			break;
		}
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			r = D3_AMBIENT_SLOT_B;
			if (d3snd_AmbientVoiceSlotB != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotB, 0);
			}
			voice = (int*) sb_PrepareVoice(0, name);
			d3snd_AmbientVoiceSlotB = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_B, (char*) ((int*) d3snd_AmbientVoiceSlotB)[1] + 4, 0x32);
				*cacheSlot = 1;
				break;
			}
			r = 0;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_B, name) == 0) {
			r = D3_AMBIENT_SLOT_B;
			*cacheSlot = 1;
		}
		break;
	case 0:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			r = D3_AMBIENT_SLOT_B;
			if (d3snd_AmbientVoiceSlotB != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotB, 0);
			}
			voice = (int*) sb_PrepareVoice(0, str_6776b8 + sampleIndex * 0x19);
			d3snd_AmbientVoiceSlotB = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_B, (char*) ((int*) d3snd_AmbientVoiceSlotB)[1] + 4, 0x32);
				*cacheSlot = 1;
				break;
			}
			r = 0;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_B, str_6776b8 + sampleIndex * 0x19) == 0) {
			r = D3_AMBIENT_SLOT_B;
			*cacheSlot = 1;
		}
		break;
	}
	return r;
}

/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#if !defined(REBREW_GOLD)
#pragma data_seg(".text")
#endif
