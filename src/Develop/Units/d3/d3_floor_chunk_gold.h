/* Reviewed record layout. The record tool reads these declarations as written. */
#ifndef D3_FLOOR_CHUNK_GOLD_H
#define D3_FLOOR_CHUNK_GOLD_H

#if defined(REBREW_GOLD)
#pragma pack(push, 1)
/* SIZE 0x64 */
typedef struct D3_FLOOR_CHUNK_GOLD {
	unsigned char pad_0[0x10];  /* +0x000 */
	int f_10;                   /* +0x010 */
	int f_14;                   /* +0x014 */
	char* pointBuffer;          /* +0x018 */
	int f_1c;                   /* +0x01c */
	int f_20;                   /* +0x020 */
	int f_24;                   /* +0x024 */
	char* polygonBuffer;        /* +0x028 */
	int f_2c;                   /* +0x02c */
	void* splitUpdateBuffer;    /* +0x030 */
	void* f_34;                 /* +0x034 */
	unsigned char pad_38[0x4];  /* +0x038 */
	void* bpBuffer;             /* +0x03c */
	unsigned char pad_40[0x4];  /* +0x040 */
	unsigned int f_44;          /* +0x044 */
	unsigned char pad_48[0x10]; /* +0x048 */
	int lodChangeFrames;        /* +0x058 */
	unsigned char pad_5c[0x2];  /* +0x05c */
	char currentLodStep;        /* +0x05e */
	char previousLodStep;       /* +0x05f */
	char f_60;                  /* +0x060 */
	char pendingLodStep;        /* +0x061 */
	unsigned char pad_62[0x2];  /* +0x062 */
} D3_FLOOR_CHUNK_GOLD;
#pragma pack(pop)

typedef char D3_FLOOR_CHUNK_GOLD_size_check[(sizeof(D3_FLOOR_CHUNK_GOLD) == 0x64) ? 1 : -1];
#endif

#endif /* D3_FLOOR_CHUNK_GOLD_H */
