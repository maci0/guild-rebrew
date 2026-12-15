#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"

#include <stdio.h>
#include <string.h>
char* sb_GetLastBank(void);
void* m_alloc(unsigned int, char*);
void m_FreeTracked(void*);
void sb_LoadEntry(char*, char*);
/* DATA TODO: 0x633194, 0x6331a8, bank state in .data; 0x1460920 log buffer, .data virtual tail. */

typedef struct {
	char bank_name[0x32];
	char file_path[0x100];
	short pad132;
	int sample_count;
	char pad138[8];
	int total164;
} SB_BANK_FILE_HEADER;

/* ADDRESS: GOLD 0x00426950 */
char* sb_LoadSampleBankFromFile(char* name, int preload_samples)
{
	SB_SAMPLE_BANK* bank;
	SB_SAMPLE_BANK* tail;
	FILE* bank_file;
	SB_BANK_FILE_HEADER file_header;
	char bank_path[0x100];
	char error_message[0x200];
	int sample_index;

	if (sb_WaveDriver == 0) {
		return sb_NullSampleBank;
	}
	bank = (SB_SAMPLE_BANK*) sb_FindBankByPath((int) name);
	if (bank == 0) {
		strcpy(bank_path, sb_SampleBasePath);
		strcat(bank_path, name);
		bank_file = fopen(bank_path, "rb");
		if (bank_file != 0) {
			if (fread(&file_header, sizeof(file_header), 1, bank_file) == 1) {
				bank = m_alloc(
					file_header.sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT) + (int) sizeof(SB_SAMPLE_BANK),
					"sb_LoadSampleBank"
				);
				if (bank != 0) {
					strncpy(bank->bank_name, file_header.bank_name, sizeof(bank->bank_name));
					strncpy(bank->file_path, bank_path, sizeof(bank->file_path));
					bank->sample_count = file_header.sample_count;
					bank->next_bank = 0;
					bank->sample_slots = (SB_BANK_SAMPLE_SLOT*) (bank + 1);
					if (fread(bank->sample_slots, sizeof(*bank->sample_slots), bank->sample_count, bank_file) ==
						bank->sample_count) {
						tail = (SB_SAMPLE_BANK*) sb_GetLastBank();
						if (tail != 0) {
							tail->next_bank = bank;
						}
						else {
							sb_BankListHead = (char*) bank;
						}
						MemUsed = MemUsed + file_header.sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT) +
								  (int) sizeof(SB_SAMPLE_BANK);
						sprintf(sb_LogBuffer, "Samplebank %s loaded. MemUsed is now %d bytes.", name, MemUsed);
						bank->reference_count = 1;
						if (preload_samples != 0) {
							for (sample_index = 0; sample_index < file_header.sample_count; sample_index++) {
								sb_LoadEntry((char*) bank, (char*) &bank->sample_slots[sample_index]);
							}
						}
					}
					else {
						m_FreeTracked(bank);
						bank = 0;
					}
				}
			}
			fclose(bank_file);
		}
		else {
			sprintf(error_message, "sb_LoadSampleBank: Samplebank %s konnte nicht geladen werden!", bank_path);
		}
	}
	else {
		bank->reference_count++;
	}
	return (char*) bank;
}
