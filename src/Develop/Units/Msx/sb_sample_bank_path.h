#ifndef SB_SAMPLE_BANK_PATH_H
#define SB_SAMPLE_BANK_PATH_H

typedef struct SB_SAMPLE_BANK_PATH_VIEW {
	char bank_name[0x32];
	char file_path[0x100];
} SB_SAMPLE_BANK_PATH_VIEW;

#endif
