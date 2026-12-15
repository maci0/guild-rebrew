#ifndef SB_SAMPLE_BANK_H
#define SB_SAMPLE_BANK_H

#include "Develop/Units/Msx/sb_bank_sample_slot.h"

typedef struct SB_SAMPLE_BANK SB_SAMPLE_BANK;

/* SIZE 0x144 */
struct SB_SAMPLE_BANK {
	char bank_name[0x32];
	char file_path[0x100];
	char pad132[2];
	int sample_count;
	SB_BANK_SAMPLE_SLOT* sample_slots;
	SB_SAMPLE_BANK* next_bank;
	int reference_count;
};

typedef char SB_SAMPLE_BANK_size_check[(sizeof(SB_SAMPLE_BANK) == 0x144) ? 1 : -1];

/* On-disk header. */
typedef struct {
	char bank_name[0x32];
	char file_path[0x100];
	short pad132;
	int sample_count;
	char pad138[8];
	int total164;
} SB_BANK_FILE_HEADER;

typedef char SB_BANK_FILE_HEADER_size_check[(sizeof(SB_BANK_FILE_HEADER) == 0x144) ? 1 : -1];

#endif
