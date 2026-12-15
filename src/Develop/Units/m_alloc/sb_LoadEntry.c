#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank_path.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>

typedef struct {
	unsigned int bank_file_offset;
	char sample_name[0x32];
	unsigned char sample_type;
	unsigned char pad_37;
	void* loaded_payload;
	int last_play_tick;
} SB_LOAD_STATE;

#if defined(REBREW_GOLD)
/* DATA TODO: 0x633190 (sample mem limit), 0x633194 (MemUsed), 0x1460920 (log buffer) */
/* ADDRESS: GOLD 0x00426660 */
int sb_LoadEntry(char* sample_bank, SB_LOAD_STATE* sample_slot)
{
	FILE* bank_file;
	unsigned char single_sample_header[12];
	unsigned char variation_group_header[12];
	void* loaded_block;
	int result;
	int variation_index;
	int payload_offset;

	loaded_block = 0;
	payload_offset = 0;
	result = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	if (sample_slot->loaded_payload == 0 && sample_bank != 0) {
		bank_file = fopen(((SB_SAMPLE_BANK_PATH_VIEW*) sample_bank)->file_path, "rb");
		if (bank_file != 0) {
			if (fseek(bank_file, sample_slot->bank_file_offset, 0) == 0) {
				if (sample_slot->sample_type == 1) {
					if (fread(single_sample_header, 0xc, 1, bank_file) == 1) {
						if (sb_MaxSampleMemory - MemUsed < *(int*) (single_sample_header + 4) + 0xc) {
							sb_EnsureSampleMemory(*(int*) (single_sample_header + 4) + 0xc);
						}
						loaded_block = m_alloc(*(int*) (single_sample_header + 4) + 0xc, "sb_LoadEntry");
						if (loaded_block != 0) {
							*(unsigned char*) loaded_block = single_sample_header[0];
							*(int*) ((char*) loaded_block + 4) = *(int*) (single_sample_header + 4);
							*(void**) ((char*) loaded_block + 8) = (char*) loaded_block + 0xc;
							if (fread(
									*(void**) ((char*) loaded_block + 8),
									*(int*) ((char*) loaded_block + 4),
									1,
									bank_file
								) == 1) {
								sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += *(int*) (single_sample_header + 4) + 0xc;
							}
							else {
								m_FreeTracked(loaded_block);
								loaded_block = 0;
								result = -1;
							}
						}
						else {
							sprintf(
								sb_LogBuffer,
								"sb_LoadEntry: m_alloc schlug fehl f\xfcr %s",
								sample_slot->sample_name
							);
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else if (sample_slot->sample_type == 2 && fread(variation_group_header, 0xc, 1, bank_file) == 1) {
					if (sb_MaxSampleMemory - MemUsed < *(int*) (variation_group_header + 8) + 0xc) {
						result = sb_EnsureSampleMemory(*(int*) (variation_group_header + 8) + 0xc);
					}
					loaded_block = m_alloc(*(int*) (variation_group_header + 8) + 0xc, "sb_LoadEntry");
					if (loaded_block != 0) {
						*(int*) loaded_block = *(int*) variation_group_header;
						*(int*) ((char*) loaded_block + 8) = *(int*) (variation_group_header + 8);
						*(void**) ((char*) loaded_block + 4) = (char*) loaded_block + 0xc;
						if (fread(
								*(void**) ((char*) loaded_block + 4),
								*(int*) ((char*) loaded_block + 8),
								1,
								bank_file
							) == 1) {
							for (variation_index = 0; variation_index < *(int*) loaded_block; variation_index++) {
								*(int*) (*(char**) ((char*) loaded_block + 4) + variation_index * 0xc + 8) =
									*(int*) ((char*) loaded_block + 4) + *(int*) loaded_block * 0xc + payload_offset;
								payload_offset +=
									*(int*) (*(char**) ((char*) loaded_block + 4) + variation_index * 0xc + 4);
							}
							MemUsed += *(int*) (variation_group_header + 8) + 0xc;
							sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
							sprintf(
								sb_LogBuffer,
								"Variation %s loaded ! MemUsed is now %d bytes.",
								sample_slot->sample_name,
								MemUsed
							);
						}
						else {
							m_FreeTracked(loaded_block);
							loaded_block = 0;
							result = -1;
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else {
					result = -1;
				}
			}
			else {
				result = -1;
			}
			fclose(bank_file);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#else
/* ADDRESS: GOLDTL 0x00422ad0 */
/* ADDRESS: GOLDDE 0x0041f950 */
int sb_LoadEntry(char* sample_bank, SB_LOAD_STATE* sample_slot)
{
	FILE* bank_file;
	unsigned char single_sample_header[12];
	unsigned char variation_group_header[12];
	void* loaded_block;
	int result;
	int variation_index;
	int payload_offset;

	loaded_block = 0;
	payload_offset = 0;
	result = 0;
	if (sb_WaveDriver == 0) {
		return 0;
	}
	if (sample_slot->loaded_payload == 0 && sample_bank != 0) {
		bank_file = fopen(((SB_SAMPLE_BANK_PATH_VIEW*) sample_bank)->file_path, "rb");
		if (bank_file != 0) {
			if (fseek(bank_file, sample_slot->bank_file_offset, 0) == 0) {
				if (sample_slot->sample_type == 1) {
					if (fread(single_sample_header, 0xc, 1, bank_file) == 1) {
						if (sb_MaxSampleMemory - MemUsed < *(int*) (single_sample_header + 4) + 0xc) {
							sb_EnsureSampleMemory(*(int*) (single_sample_header + 4) + 0xc);
						}
						loaded_block = m_alloc(*(int*) (single_sample_header + 4) + 0xc, "sb_LoadEntry");
						if (loaded_block != 0) {
							*(unsigned char*) loaded_block = single_sample_header[0];
							*(int*) ((char*) loaded_block + 4) = *(int*) (single_sample_header + 4);
							*(void**) ((char*) loaded_block + 8) = (char*) loaded_block + 0xc;
							if (fread(
									*(void**) ((char*) loaded_block + 8),
									*(int*) ((char*) loaded_block + 4),
									1,
									bank_file
								) == 1) {
								sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += *(int*) (single_sample_header + 4) + 0xc;
							}
							else {
								m_FreeTracked(loaded_block);
								loaded_block = 0;
								result = -1;
							}
						}
						else {
							sprintf(
								sb_LogBuffer,
								"sb_LoadEntry: m_alloc schlug fehl f\xfcr %s",
								sample_slot->sample_name
							);
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else if (sample_slot->sample_type == 2 && fread(variation_group_header, 0xc, 1, bank_file) == 1) {
					if (sb_MaxSampleMemory - MemUsed < *(int*) (variation_group_header + 8) + 0xc) {
						result = sb_EnsureSampleMemory(*(int*) (variation_group_header + 8) + 0xc);
					}
					loaded_block = m_alloc(*(int*) (variation_group_header + 8) + 0xc, "sb_LoadEntry");
					if (loaded_block != 0) {
						*(int*) loaded_block = *(int*) variation_group_header;
						*(int*) ((char*) loaded_block + 8) = *(int*) (variation_group_header + 8);
						*(void**) ((char*) loaded_block + 4) = (char*) loaded_block + 0xc;
						if (fread(
								*(void**) ((char*) loaded_block + 4),
								*(int*) ((char*) loaded_block + 8),
								1,
								bank_file
							) == 1) {
							for (variation_index = 0; variation_index < *(int*) loaded_block; variation_index++) {
								*(int*) (*(char**) ((char*) loaded_block + 4) + variation_index * 0xc + 8) =
									*(int*) ((char*) loaded_block + 4) + *(int*) loaded_block * 0xc + payload_offset;
								payload_offset +=
									*(int*) (*(char**) ((char*) loaded_block + 4) + variation_index * 0xc + 4);
							}
							MemUsed += *(int*) (variation_group_header + 8) + 0xc;
							sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
							sprintf(
								sb_LogBuffer,
								"Variation %s loaded ! MemUsed is now %d bytes.",
								sample_slot->sample_name,
								MemUsed
							);
						}
						else {
							m_FreeTracked(loaded_block);
							loaded_block = 0;
							result = -1;
						}
					}
					else {
						result = -1;
					}
					sample_slot->loaded_payload = loaded_block;
				}
				else {
					result = -1;
				}
			}
			else {
				result = -1;
			}
			fclose(bank_file);
		}
		else {
			result = -1;
		}
	}
	else {
		result = -1;
	}
	return result;
}
#endif
