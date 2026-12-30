#ifndef SBS_SET_RECORD_H
#define SBS_SET_RECORD_H

#pragma pack(push, 1)
/* SIZE 0x40 */
typedef struct SBS_SET_RECORD {
	char set_name[50];              /* +0x000 */
	unsigned char set_name_tail[2]; /* +0x032 */
	int total_sample_file_bytes;    /* +0x034 */
	union {                         /* +0x038 */
		char* p;
		void* vp;
	} first_sample;
	union { /* +0x03c */
		char* p;
		struct SBS_SET_RECORD* record;
	} next_set;
} SBS_SET_RECORD;
#pragma pack(pop)

typedef char SBS_SET_RECORD_size_check[(sizeof(SBS_SET_RECORD) == 0x40) ? 1 : -1];

#endif /* SBS_SET_RECORD_H */
