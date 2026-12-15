#ifndef SB_BANK_SAMPLE_SLOT_H
#define SB_BANK_SAMPLE_SLOT_H

#include "Develop/Units/Msx/sb_sample_block_header.h"

/* SIZE 0x40 */
typedef struct SB_BANK_SAMPLE_SLOT {
	unsigned int bank_file_offset;
	char sample_name[0x32];
	unsigned char sample_type;
	char pad_37;
	SB_SAMPLE_BLOCK_HEADER* loaded_payload;
	int last_play_tick;
} SB_BANK_SAMPLE_SLOT;

typedef char SB_BANK_SAMPLE_SLOT_size_check[(sizeof(SB_BANK_SAMPLE_SLOT) == 0x40) ? 1 : -1];

#endif
