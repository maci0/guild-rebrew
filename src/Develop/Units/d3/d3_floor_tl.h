/* Reviewed record layout. The record tool reads these declarations as written. */
#ifndef D3_FLOOR_TL_H
#define D3_FLOOR_TL_H

#if !defined(REBREW_GOLD) && !defined(REBREW_SERVER)
#include "Develop/Units/d3/d3_floor_cell.h"

typedef struct D3_TEXTURE_COORD {
	float u;
	float v;
} D3_TEXTURE_COORD;

#pragma pack(push, 1)
/* SIZE 0x8038 */
typedef struct D3_FLOOR_TL {
	int heightGridSide;       /* +0x000 */
	int floorCellSpan;        /* +0x004 */
	unsigned char pad_8[0x4]; /* +0x008 */
	int gridWrapMask;         /* +0x00c */
	union {                   /* +0x010 */
		int s32;
		unsigned char* up;
		void* vp;
	} heightMap;
	union { /* +0x014 */
		int s32;
		unsigned char* up;
		void* vp;
	} textureMap;
	union { /* +0x018 */
		int s32;
		unsigned char* up;
		void* vp;
	} waterHeightMap;
	int lightMask;                   /* +0x01c */
	D3_TEXTURE_COORD* textureCoords; /* +0x020 */
	unsigned char* subdivision;      /* +0x024 */
	unsigned char pad_28[0x8];       /* +0x028 */
	int textureHandles[8];           /* +0x030 */
	union {                          /* +0x050 */
		float f32;
		int s32;
	} floorOriginX;
	union { /* +0x054 */
		float f32;
		int s32;
	} floorOriginY;
	union { /* +0x058 */
		float f32;
		int s32;
	} floorOriginZ;
	unsigned char pad_5c[0x4]; /* +0x05c */
	union {                    /* +0x060 */
		float f32;
		int s32;
	} cellXAxisX;
	float cellXAxisY;          /* +0x064 */
	float cellXAxisZ;          /* +0x068 */
	unsigned char pad_6c[0x4]; /* +0x06c */
	float cellYAxisX;          /* +0x070 */
	float cellYAxisY;          /* +0x074 */
	union {                    /* +0x078 */
		float f32;
		int s32;
	} cellYAxisZ;
	unsigned char pad_7c[0x4]; /* +0x07c */
	float cellZAxisX;          /* +0x080 */
	union {                    /* +0x084 */
		float f32;
		int s32;
	} cellZAxisY;
	float cellZAxisZ;               /* +0x088 */
	unsigned char pad_8c[0x4];      /* +0x08c */
	float lightRed;                 /* +0x090: light colour 0..1, or 255 without a light */
	float lightGreen;               /* +0x094 */
	float lightBlue;                /* +0x098 */
	unsigned char pad_9c[0x4];      /* +0x09c */
	D3_FLOOR_CELL cells[8][8];      /* +0x0a0 */
	int waterRegions;               /* +0x7da0 */
	char f_7da4;                    /* +0x7da4 */
	unsigned char pad_7da5[0x3f];   /* +0x7da5 */
	char f_7de4;                    /* +0x7de4 */
	unsigned char pad_7de5[0x3f];   /* +0x7de5 */
	char textureNames[0x200];       /* +0x7e24 */
	float mediumLodDistance;        /* +0x8024 */
	float coarseLodDistance;        /* +0x8028 */
	float textureJitter;            /* +0x802c */
	float textureStep;              /* +0x8030 */
	unsigned char waterTextureSlot; /* +0x8034 */
	unsigned char waterRegionCount; /* +0x8035 */
	unsigned char renderFlags;      /* +0x8036 */
	unsigned char pad_8037[0x1];    /* +0x8037 */
} D3_FLOOR_TL;
#pragma pack(pop)

typedef char D3_FLOOR_TL_size_check[(sizeof(D3_FLOOR_TL) == 0x8038) ? 1 : -1];
#endif

#endif /* D3_FLOOR_TL_H */
