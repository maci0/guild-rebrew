#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/Msx/sb_sample_bank_path.h"
#include "Develop/Units/Msx/sb_sample_block_header.h"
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
	SB_SAMPLE_BLOCK_HEADER single_sample_header;
	SB_SAMPLE_BLOCK_HEADER variation_group_header;
	SB_SAMPLE_BLOCK_HEADER* loaded_block;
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
					if (fread(&single_sample_header, sizeof(single_sample_header), 1, bank_file) == 1) {
						if (sb_MaxSampleMemory - MemUsed <
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
							sb_EnsureSampleMemory(
								single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
							);
						}
						loaded_block = m_alloc(
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
							"sb_LoadEntry"
						);
						if (loaded_block != 0) {
							loaded_block->type_or_variation_count.u8 = single_sample_header.type_or_variation_count.u8;
							loaded_block->sample_size_or_entries.s32 = single_sample_header.sample_size_or_entries.s32;
							loaded_block->sample_data_or_group_size.vp =
								(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							if (fread(
									loaded_block->sample_data_or_group_size.vp,
									loaded_block->sample_size_or_entries.s32,
									1,
									bank_file
								) == 1) {
								sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += single_sample_header.sample_size_or_entries.s32 +
										   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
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
				else if (
					sample_slot->sample_type == 2 &&
					fread(&variation_group_header, sizeof(variation_group_header), 1, bank_file) == 1
				) {
					if (sb_MaxSampleMemory - MemUsed <
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
						result = sb_EnsureSampleMemory(
							variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
						);
					}
					loaded_block = m_alloc(
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
						"sb_LoadEntry"
					);
					if (loaded_block != 0) {
						loaded_block->type_or_variation_count.s32 = variation_group_header.type_or_variation_count.s32;
						loaded_block->sample_data_or_group_size.s32 =
							variation_group_header.sample_data_or_group_size.s32;
						loaded_block->sample_size_or_entries.vp =
							(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
						if (fread(
								loaded_block->sample_size_or_entries.vp,
								loaded_block->sample_data_or_group_size.s32,
								1,
								bank_file
							) == 1) {
							for (variation_index = 0; variation_index < loaded_block->type_or_variation_count.s32;
								 variation_index++) {
								((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
									.sample_data_or_group_size.s32 =
									loaded_block->sample_size_or_entries.s32 +
									loaded_block->type_or_variation_count.s32 * (int) sizeof(SB_SAMPLE_BLOCK_HEADER) +
									payload_offset;
								payload_offset +=
									((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
										.sample_size_or_entries.s32;
							}
							MemUsed += variation_group_header.sample_data_or_group_size.s32 +
									   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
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
	SB_SAMPLE_BLOCK_HEADER single_sample_header;
	SB_SAMPLE_BLOCK_HEADER variation_group_header;
	SB_SAMPLE_BLOCK_HEADER* loaded_block;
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
					if (fread(&single_sample_header, sizeof(single_sample_header), 1, bank_file) == 1) {
						if (sb_MaxSampleMemory - MemUsed <
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
							sb_EnsureSampleMemory(
								single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
							);
						}
						loaded_block = m_alloc(
							single_sample_header.sample_size_or_entries.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
							"sb_LoadEntry"
						);
						if (loaded_block != 0) {
							loaded_block->type_or_variation_count.u8 = single_sample_header.type_or_variation_count.u8;
							loaded_block->sample_size_or_entries.s32 = single_sample_header.sample_size_or_entries.s32;
							loaded_block->sample_data_or_group_size.vp =
								(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
							if (fread(
									loaded_block->sample_data_or_group_size.vp,
									loaded_block->sample_size_or_entries.s32,
									1,
									bank_file
								) == 1) {
								sample_slot->last_play_tick = (gm_GameTicks * 2 + gm_GameTicks) * 4 + gm_GameTicks;
								MemUsed += single_sample_header.sample_size_or_entries.s32 +
										   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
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
				else if (
					sample_slot->sample_type == 2 &&
					fread(&variation_group_header, sizeof(variation_group_header), 1, bank_file) == 1
				) {
					if (sb_MaxSampleMemory - MemUsed <
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)) {
						result = sb_EnsureSampleMemory(
							variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER)
						);
					}
					loaded_block = m_alloc(
						variation_group_header.sample_data_or_group_size.s32 + (int) sizeof(SB_SAMPLE_BLOCK_HEADER),
						"sb_LoadEntry"
					);
					if (loaded_block != 0) {
						loaded_block->type_or_variation_count.s32 = variation_group_header.type_or_variation_count.s32;
						loaded_block->sample_data_or_group_size.s32 =
							variation_group_header.sample_data_or_group_size.s32;
						loaded_block->sample_size_or_entries.vp =
							(char*) loaded_block + (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
						if (fread(
								loaded_block->sample_size_or_entries.vp,
								loaded_block->sample_data_or_group_size.s32,
								1,
								bank_file
							) == 1) {
							for (variation_index = 0; variation_index < loaded_block->type_or_variation_count.s32;
								 variation_index++) {
								((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
									.sample_data_or_group_size.s32 =
									loaded_block->sample_size_or_entries.s32 +
									loaded_block->type_or_variation_count.s32 * (int) sizeof(SB_SAMPLE_BLOCK_HEADER) +
									payload_offset;
								payload_offset +=
									((SB_SAMPLE_BLOCK_HEADER*) loaded_block->sample_size_or_entries.p)[variation_index]
										.sample_size_or_entries.s32;
							}
							MemUsed += variation_group_header.sample_data_or_group_size.s32 +
									   (int) sizeof(SB_SAMPLE_BLOCK_HEADER);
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
