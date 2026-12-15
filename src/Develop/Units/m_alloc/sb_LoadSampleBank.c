#include <stdio.h>
#include <string.h>

typedef struct Bank Bank;

typedef struct {
	unsigned int bank_file_offset;
	char sample_name[0x32];
	unsigned char sample_type;
	char pad_37;
	void* loaded_payload;
	int last_play_tick;
} Sample;

/* SIZE 0x144 */
struct Bank {
	char title[0x32];
	char file_path[0x100];
	int count;
	Sample* samples;
	Bank* next;
	int reference_count;
};

/* on-disk header of a sample bank file, SIZE 0x144 */
typedef struct {
	char title[0x32];
	char file_path[0x100];
	short pad132;
	int count;
	char pad138[8];
	int total164;
} BankHeader;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"

void sb_LoadEntry(Bank* bank, Sample* sample);
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x00422dc0 */
/* ADDRESS: GOLDDE 0x0041fc40 */
Bank* sb_LoadSampleBank(char* bankName, int loadEntries)
{
	Bank* bank;
	Bank* lastBank;
	FILE* bankFile;
	BankHeader bankHeader;
	char bankPath[0x100];
	char msg[0x200];
	int sampleIndex;

	if (sb_WaveDriver == 0) {
		return (Bank*) sb_NullSampleBank;
	}
	bank = (Bank*) sb_FindBankByPath((int) bankName);
	if (bank == 0) {
		strcpy(bankPath, sb_SampleBasePath);
		strcat(bankPath, bankName);
		bankFile = fopen(bankPath, "rb");
		if (bankFile != 0) {
			if (fread(&bankHeader, 0x144, 1, bankFile) == 1) {
				bank = m_alloc(bankHeader.count * 0x40 + 0x144, "sb_LoadSampleBank");
				if (bank != 0) {
					strncpy(bank->title, bankHeader.title, 0x32);
					strncpy(bank->file_path, bankPath, 0x100);
					bank->count = bankHeader.count;
					bank->next = 0;
					bank->samples = (Sample*) (bank + 1);
					if (fread(bank->samples, 0x40, bank->count, bankFile) == bank->count) {
						lastBank = (Bank*) sb_GetLastBank();
						if (lastBank != 0) {
							lastBank->next = bank;
						}
						else {
							sb_BankListHead = (char*) bank;
						}
						MemUsed = MemUsed + bankHeader.count * 0x40 + 0x144;
						sprintf(sb_LogBuffer, "Samplebank %s loaded. MemUsed is now %d bytes.", bankName, MemUsed);
						bank->reference_count = 1;
						if (loadEntries != 0) {
							for (sampleIndex = 0; sampleIndex < bankHeader.count; sampleIndex++) {
								sb_LoadEntry(bank, &bank->samples[sampleIndex]);
							}
						}
					}
					else {
						m_FreeTracked(bank);
						bank = 0;
					}
				}
			}
			fclose(bankFile);
		}
		else {
			sprintf(msg, "sb_LoadSampleBank: Samplebank %s konnte nicht geladen werden!", bankPath);
		}
	}
	else {
		bank->reference_count++;
	}
	return bank;
}
