#ifndef SBS_SAMPLE_ENTRY_H
#define SBS_SAMPLE_ENTRY_H

#pragma pack(push, 1)
/* SIZE 0x108 */
typedef struct SBS_SAMPLE_ENTRY {
	char sample_name[256]; /* +0x000 */
	int file_size_bytes;   /* +0x100 */
	char* next_sample;     /* +0x104 */
} SBS_SAMPLE_ENTRY;
#pragma pack(pop)

typedef char SBS_SAMPLE_ENTRY_size_check[(sizeof(SBS_SAMPLE_ENTRY) == 0x108) ? 1 : -1];

#endif /* SBS_SAMPLE_ENTRY_H */
