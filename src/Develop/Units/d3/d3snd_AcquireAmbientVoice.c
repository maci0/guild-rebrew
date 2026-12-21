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
#elif defined(REBREW_GOLDDETL)
#define D3_AMBIENT_SLOT_A 0x65f040
#define D3_AMBIENT_SLOT_B 0x65f094
#else
#define D3_AMBIENT_SLOT_A 0x6b5d20
#define D3_AMBIENT_SLOT_B 0x6b5d74
#endif

/* ADDRESS: GOLDTL 0x00419640 */
/* ADDRESS: GOLDDETL 0x00417380 */
/* ADDRESS: GOLD 0x00418080 */
/* ADDRESS: GOLDDE 0x00418080 */
unsigned int d3snd_AcquireAmbientVoice(int sampleIndex, int* cacheSlot)
{
	unsigned int selected_slot_address;
	char* sample_name;
	int* voice;

	selected_slot_address = 0;
	switch (*cacheSlot) {
	case 1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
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
			selected_slot_address = 0;
			*cacheSlot = selected_slot_address;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_A, str_6776b8 + sampleIndex * 0x19) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
		}
		break;
	case -1:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_A)) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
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
			selected_slot_address = 0;
			break;
		}
		sample_name = str_6776b8 + sampleIndex * 0x19;
		if (strcmp((char*) D3_AMBIENT_SLOT_A, sample_name) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_A;
			*cacheSlot = 0;
			break;
		}
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			if (d3snd_AmbientVoiceSlotB != 0) {
				d3snd_SetVoiceFlag0x10((int*) d3snd_AmbientVoiceSlotB, 0);
			}
			voice = (int*) sb_PrepareVoice(0, sample_name);
			d3snd_AmbientVoiceSlotB = (int) voice;
			if (voice != 0 && voice[1] != 0) {
				d3snd_SetVoiceFlag0x10(voice, 1);
				strncpy((char*) D3_AMBIENT_SLOT_B, (char*) ((int*) d3snd_AmbientVoiceSlotB)[1] + 4, 0x32);
				*cacheSlot = 1;
				break;
			}
			selected_slot_address = 0;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_B, sample_name) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			*cacheSlot = 1;
		}
		break;
	case 0:
		if (!d3snd_GetObjectVoiceStatus((char*) D3_AMBIENT_SLOT_B)) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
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
			selected_slot_address = 0;
			break;
		}
		if (strcmp((char*) D3_AMBIENT_SLOT_B, str_6776b8 + sampleIndex * 0x19) == 0) {
			selected_slot_address = D3_AMBIENT_SLOT_B;
			*cacheSlot = 1;
		}
		break;
	}
	return selected_slot_address;
}

/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Layout filler only. */
#if !defined(REBREW_GOLD)
#pragma data_seg(".text")
#endif
