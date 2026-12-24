#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank.h"

#include <stdio.h>
#include <string.h>

void sb_LoadEntry(SB_SAMPLE_BANK* bank, SB_BANK_SAMPLE_SLOT* sample);
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLD 0x00426950 */
/* ADDRESS: GOLDTL 0x00422dc0 */
/* ADDRESS: GOLDDETL 0x0041fc40 */
/* ADDRESS: GOLDDE 0x00426950 */
SB_SAMPLE_BANK* sb_LoadSampleBank(char* bank_name, int preload_samples)
{
	SB_SAMPLE_BANK* bank;
	SB_SAMPLE_BANK* last_bank;
	FILE* bank_file;
	SB_BANK_FILE_HEADER file_header;
	char bank_path[0x100];
	char error_message[0x200];
	int sample_index;

	if (sb_WaveDriver == 0) {
		return (SB_SAMPLE_BANK*) sb_NullSampleBank;
	}
	bank = (SB_SAMPLE_BANK*) sb_FindBankByPath((int) bank_name);
	if (bank == 0) {
		strcpy(bank_path, sb_SampleBasePath);
		strcat(bank_path, bank_name);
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
						last_bank = (SB_SAMPLE_BANK*) sb_GetLastBank();
						if (last_bank != 0) {
							last_bank->next_bank = bank;
						}
						else {
							sb_BankListHead = (char*) bank;
						}
						MemUsed = MemUsed + file_header.sample_count * (int) sizeof(SB_BANK_SAMPLE_SLOT) +
								  (int) sizeof(SB_SAMPLE_BANK);
						sprintf(sb_LogBuffer, "Samplebank %s loaded. MemUsed is now %d bytes.", bank_name, MemUsed);
						bank->reference_count = 1;
						if (preload_samples != 0) {
							for (sample_index = 0; sample_index < file_header.sample_count; sample_index++) {
								sb_LoadEntry(bank, &bank->sample_slots[sample_index]);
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
	return bank;
}
