#ifndef D3_FLOOR_H
#define D3_FLOOR_H

void d3_FillWaterRegion(
	unsigned char* regionen,
	int breite,
	int x,
	int y,
	unsigned char alte_region,
	unsigned char neue_region
);

extern float d3_FloorCellAxisZ[3];

#include "Develop/Units/d3/d3_floor_chunk.h"

#if defined(REBREW_GOLD)
#pragma pack(push, 1)
/* SIZE 0x1c78 */
typedef struct D3_FLOOR_GOLD {
	union { /* +0x000 */
		int s32;
		unsigned int u32;
	} heightGridSide;
	union { /* +0x004 */
		int s32;
		unsigned int u32;
	} floorCellSpan;
	unsigned char pad_8[0x4]; /* +0x008 */
	int gridWrapMask;         /* +0x00c */
	union {                   /* +0x010 */
		int s32;
		unsigned char* up;
	} heightMap;
	unsigned char* textureMap; /* +0x014 */
	union {                    /* +0x018 */
		int s32;
		unsigned char* up;
		void* vp;
	} waterHeightMap;
	union { /* +0x01c */
		unsigned char* up;
		void* vp;
	} lightMask;
	union { /* +0x020 */
		int s32;
		void* vp;
	} lightOffsets;
	union { /* +0x024 */
		int s32;
		unsigned char* up;
		void* vp;
	} fullResolutionSubdivision;
	void* halfResolutionSubdivision;    /* +0x028 */
	void* quarterResolutionSubdivision; /* +0x02c */
	unsigned char pad_30[0x60];         /* +0x030 */
	float origin[4];                    /* +0x090 */
	union {                             /* +0x0a0 */
		float f32;
		unsigned int u32;
	} horizontalCellSize;
	unsigned char pad_a4[0x14]; /* +0x0a4 */
	float negativeCellStep;     /* +0x0b8 */
	unsigned char pad_bc[0x8];  /* +0x0bc */
	union {                     /* +0x0c4 */
		float f32;
		unsigned int u32;
	} heightUnitScale;
	unsigned char pad_c8[0x8];   /* +0x0c8 */
	float lightRed;              /* +0x0d0 */
	float lightGreen;            /* +0x0d4 */
	float lightBlue;             /* +0x0d8 */
	unsigned char pad_dc[0x4];   /* +0x0dc */
	D3_FLOOR_CHUNK chunks[8][8]; /* +0x0e0 */
	union {                      /* +0x19e0 */
		char* p;
		void* vp;
	} waterRegions;
	unsigned char pad_19e4[0x40]; /* +0x19e4 */
	char f_1a24;                  /* +0x1a24 */
	unsigned char pad_1a25[0x3f]; /* +0x1a25 */
	char textureNames[0x200];     /* +0x1a64 */
	float mediumLodDistance;      /* +0x1c64 */
	float coarseLodDistance;      /* +0x1c68 */
	union {                       /* +0x1c6c */
		char c;
		unsigned char u8;
	} waterTextureSlot;
	unsigned char waterRegionCount; /* +0x1c6d */
	unsigned char pad_1c6e[0x2];    /* +0x1c6e */
	union {                         /* +0x1c70 */
		char c;
		unsigned char u8;
	} renderFlags;
	char chunkRenderModeFlags;   /* +0x1c71 */
	unsigned char pad_1c72[0x6]; /* +0x1c72 */
} D3_FLOOR_GOLD;
#pragma pack(pop)

typedef char D3_FLOOR_GOLD_size_check[(sizeof(D3_FLOOR_GOLD) == 0x1c78) ? 1 : -1];

#endif

/* The floor's origin and its three axes in view space. */
extern float d3_FloorOrigin[4];
extern float d3_FloorAxisX[4];
extern float d3_FloorAxisY[4];
extern float d3_FloorAxisZ[4];

/* SIZE 0x50 */
typedef struct D3_FLOOR_BOX_VERTEX {
	float x;
	float y;
	float z;
	char pad0c[0x44];
} D3_FLOOR_BOX_VERTEX;
extern D3_FLOOR_BOX_VERTEX d3_FloorBoxVertices[8];

/* Floor light colours; a fourth element pads each to 16 bytes. */
extern float d3_FloorAmbient[4];
extern float d3_FloorHighlight[4];
extern float d3_FloorLight[4];

/* Random bytes that pick a tile variant. */
extern unsigned char d3_FloorNoise[256][256];

/* The four triangles of each tile variant. */
extern D3_FLOOR_FACE_UV d3_FloorTileUvs[64][4];

/* The two triangles of a water tile. */
extern D3_FLOOR_FACE_UV d3_FloorWaterLowerUv;
extern D3_FLOOR_FACE_UV d3_FloorWaterUpperUv;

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

#endif /* D3_FLOOR_H */
