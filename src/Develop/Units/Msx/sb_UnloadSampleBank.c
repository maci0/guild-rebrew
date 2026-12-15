#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank_path.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
char* sb_FindVoiceBySample(int, int*);
void sb_StopVoice(void*, int);
#define I32(p) (*(int*) (p))
/* ADDRESS: GOLD 0x00426ba0 */
int sb_UnloadSampleBank(char* target)
{
	char* previous;
	char* bank;
	char* voice;
	char* sample;
	char* file_path;
	int sample_index;
	int result;
	int voice_index;
	result = 0;
	previous = 0;
	if (!sb_WaveDriver) {
		return 1;
	}
	if (!MemUsed || !target) {
		result = -1;
	}
	else {
		bank = (char*) sb_BankListHead;
		while (bank) {
			if (bank == target) {
				if (--I32(bank + 0x140) <= 0) {
					if (previous) {
						*(char**) (previous + 0x13c) = *(char**) (bank + 0x13c);
					}
					else {
						sb_BankListHead = *(int**) (bank + 0x13c);
					}
					file_path = ((SB_SAMPLE_BANK_PATH_VIEW*) target)->file_path;
					sprintf(
						sb_LogBuffer,
						"Unloading Samplebank %s ... MemUsed before unloading %d bytes.",
						file_path,
						MemUsed
					);
					for (sample_index = 0; sample_index < I32(bank + 0x134); sample_index++) {
						sample = *(char**) (bank + 0x138) + sample_index * 0x40;
						if (*(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38)) {
							voice_index = 0;
							voice = sb_FindVoiceBySample((int) sample, &voice_index);
							while (voice) {
								sb_StopVoice(voice, 0);
								voice_index++;
								I32(voice + 4) = 0;
								voice = sb_FindVoiceBySample(
									(int) (*(char**) (bank + 0x138) + sample_index * 0x40),
									&voice_index
								);
							}
							if ((*(char**) (bank + 0x138) + sample_index * 0x40)[0x36] == 1) {
								MemUsed +=
									-12 - I32(*(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) + 4);
							}
							else {
								MemUsed +=
									-12 - I32(*(char**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) + 8);
							}
							m_FreeTracked(*(void**) (*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38));
							I32(*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) = 0;
							I32(*(char**) (bank + 0x138) + sample_index * 0x40 + 0x38) = 0;
						}
					}
					MemUsed += -0x144 - I32(bank + 0x134) * 0x40;
					sprintf(
						sb_LogBuffer,
						"Finished unloading Samplebank %s ... MemUsed after unloading %d bytes.",
						file_path,
						MemUsed
					);
					m_FreeTracked(bank);
				}
				break;
			}
			previous = bank;
			bank = *(char**) (bank + 0x13c);
		}
	}
	return result;
}
