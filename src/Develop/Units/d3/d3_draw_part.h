/* Consolidated draw-part view layouts for all client editions. */
#ifndef D3_DRAW_PART_H
#define D3_DRAW_PART_H

#if defined(REBREW_GOLD)
#pragma pack(push, 1)
/* SIZE 0x198 */
typedef struct D3_DRAW_PART_GOLD {
	unsigned char pad_0[0x10];   /* +0x000 */
	char* mesh;                  /* +0x010 */
	unsigned char pad_14[0x184]; /* +0x014 */
} D3_DRAW_PART_GOLD;
#pragma pack(pop)

typedef char D3_DRAW_PART_GOLD_size_check[(sizeof(D3_DRAW_PART_GOLD) == 0x198) ? 1 : -1];
#elif !defined(REBREW_SERVER)
#pragma pack(push, 1)
/* SIZE 0x4a4 */
typedef struct D3_DRAW_PART_TL {
	unsigned char pad_0[0x10];   /* +0x000 */
	char* f_10;                  /* +0x010 */
	unsigned char pad_14[0x2ec]; /* +0x014 */
	union {                      /* +0x300 */
		float f32;
		int s32;
	} centerX;
	union { /* +0x304 */
		float f32;
		int s32;
	} centerY;
	union { /* +0x308 */
		float f32;
		int s32;
	} centerZ;
	unsigned char pad_30c[0x4];   /* +0x30c */
	int vertexCount;              /* +0x310 */
	int faceCount;                /* +0x314 */
	unsigned char pad_318[0x18c]; /* +0x318 */
} D3_DRAW_PART_TL;
#pragma pack(pop)

typedef char D3_DRAW_PART_TL_size_check[(sizeof(D3_DRAW_PART_TL) == 0x4a4) ? 1 : -1];
#endif

#endif /* D3_DRAW_PART_H */
