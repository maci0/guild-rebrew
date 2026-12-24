#ifndef BARD_EVENT_H
#define BARD_EVENT_H

#pragma pack(push, 1)
/* SIZE 0x30 */
typedef struct BARD_EVENT {
	int f_0;                  /* +0x000 */
	unsigned short f_4;       /* +0x004 */
	unsigned char pad_6[0x2]; /* +0x006 */
	int f_8;                  /* +0x008 */
	unsigned short f_c;       /* +0x00c */
	char poem_name[0x22];     /* +0x00e */
} BARD_EVENT;
#pragma pack(pop)

typedef char BARD_EVENT_size_check[(sizeof(BARD_EVENT) == 0x30) ? 1 : -1];

#endif /* BARD_EVENT_H */
