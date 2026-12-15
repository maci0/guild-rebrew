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
unsigned int d3snd_AcquireAmbientVoice(int sampleIndex, int* cacheSlot)
{
	unsigned int ambient_voice_cache_record;
	int which;
	char* name;
	int* voice;

	ambient_voice_cache_record = 0;
	which = *cacheSlot;
	switch (which) {
	case 1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			voice = (int*) d3snd_AmbientVoiceSlotA;
			ambient_voice_cache_record = D3_AMBIENT_SLOT_A;
			if (voice != 0) {
				d3snd_SetVoiceFlag0x10(voice, 0);
			}
			voice = (int*) sb_PrepareVoice(0, (str_6776b8 + sampleIndex * 0x19));
			d3snd_AmbientVoiceSlotA = (int) voice;
			if (voice == 0) {
				goto fail_a;
			}
			if (*(int*) ((char*) voice + 4) != 0) {
				goto success_a;
			}
			goto fail_a;
			*cacheSlot = 0;
			goto done;
		fail_a:
			ambient_voice_cache_record = 0;
			*cacheSlot = ambient_voice_cache_record;
			goto done;
		}
		name = str_6776b8 + sampleIndex * 0x19;
		if (strcmp((char*) D3_AMBIENT_SLOT_A, name) != 0) {
			goto done;
		}
		ambient_voice_cache_record = D3_AMBIENT_SLOT_A;
		goto done;
	case 0:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			voice = (int*) d3snd_AmbientVoiceSlotB;
			ambient_voice_cache_record = D3_AMBIENT_SLOT_B;
			if (voice != 0) {
				d3snd_SetVoiceFlag0x10(voice, 0);
			}
			voice = (int*) sb_PrepareVoice(0, (str_6776b8 + sampleIndex * 0x19));
			d3snd_AmbientVoiceSlotB = (int) voice;
			if (voice == 0) {
				goto fail_common;
			}
			if (*(int*) ((char*) voice + 4) == 0) {
				goto fail_common;
			}
			d3snd_SetVoiceFlag0x10(voice, 1);
			strncpy((char*) D3_AMBIENT_SLOT_B, (char*) *(int*) ((char*) d3snd_AmbientVoiceSlotB + 4) + 4, 0x32);
			*cacheSlot = 1;
			goto done;
		fail_common:
			ambient_voice_cache_record = 0;
			return ambient_voice_cache_record;
		}
		name = str_6776b8 + sampleIndex * 0x19;
		if (strcmp((char*) D3_AMBIENT_SLOT_B, name) != 0) {
			goto done;
		}
		*cacheSlot = 1;
		ambient_voice_cache_record = D3_AMBIENT_SLOT_B;
		goto done;
	case -1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			voice = (int*) d3snd_AmbientVoiceSlotA;
			ambient_voice_cache_record = D3_AMBIENT_SLOT_A;
			if (voice != 0) {
				d3snd_SetVoiceFlag0x10(voice, 0);
			}
			voice = (int*) sb_PrepareVoice(0, (str_6776b8 + sampleIndex * 0x19));
			d3snd_AmbientVoiceSlotA = (int) voice;
			if (voice == 0) {
				goto fail_common;
			}
			if (*(int*) ((char*) voice + 4) == 0) {
				goto fail_common;
			}
		success_a:
			d3snd_SetVoiceFlag0x10(voice, 1);
			strncpy((char*) D3_AMBIENT_SLOT_A, (char*) *(int*) ((char*) d3snd_AmbientVoiceSlotA + 4) + 4, 0x32);
			*cacheSlot = 0;
			goto done;
		}
		name = str_6776b8 + sampleIndex * 0x19;
		if (strcmp((char*) D3_AMBIENT_SLOT_A, name) == 0) {
			ambient_voice_cache_record = D3_AMBIENT_SLOT_A;
			*cacheSlot = 0;
			goto done;
		}
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			voice = (int*) d3snd_AmbientVoiceSlotB;
			ambient_voice_cache_record = D3_AMBIENT_SLOT_B;
			if (voice != 0) {
				d3snd_SetVoiceFlag0x10(voice, 0);
			}
			voice = (int*) sb_PrepareVoice(0, name);
			d3snd_AmbientVoiceSlotB = (int) voice;
			if (voice == 0) {
				goto fail_common;
			}
			if (*(int*) ((char*) voice + 4) == 0) {
				goto fail_common;
			}
			d3snd_SetVoiceFlag0x10(voice, 1);
			strncpy((char*) D3_AMBIENT_SLOT_B, (char*) *(int*) ((char*) d3snd_AmbientVoiceSlotB + 4) + 4, 0x32);
			*cacheSlot = 1;
			goto done;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_B, name) != 0) {
			goto done;
		}
		*cacheSlot = 1;
		ambient_voice_cache_record = D3_AMBIENT_SLOT_B;
		goto done;
	}
done:
	return ambient_voice_cache_record;
}

/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#if !defined(REBREW_GOLD)
#pragma data_seg(".text")
#endif
