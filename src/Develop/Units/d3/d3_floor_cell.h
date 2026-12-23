#ifndef D3_FLOOR_CELL_H
#define D3_FLOOR_CELL_H

#if !defined(REBREW_GOLD) && !defined(REBREW_SERVER)
#include "Develop/Units/d3/d3_floor_chunk.h"

typedef struct D3_INDEX_BUFFER D3_INDEX_BUFFER;
typedef struct D3_VERTEX_BUFFER D3_VERTEX_BUFFER;

typedef struct D3_INDEX_BUFFER_VTABLE {
	void* methods00[2];
	unsigned long(__stdcall* Release)(D3_INDEX_BUFFER*);
	void* methods0c[8];
	long(__stdcall* Lock)(D3_INDEX_BUFFER*, unsigned int, unsigned int, unsigned short**, unsigned long);
	long(__stdcall* Unlock)(D3_INDEX_BUFFER*);
} D3_INDEX_BUFFER_VTABLE;

struct D3_INDEX_BUFFER {
	D3_INDEX_BUFFER_VTABLE* vtbl;
};

typedef struct D3_VERTEX_BUFFER_VTABLE {
	void* methods00[2];
	unsigned long(__stdcall* Release)(D3_VERTEX_BUFFER*);
} D3_VERTEX_BUFFER_VTABLE;

struct D3_VERTEX_BUFFER {
	D3_VERTEX_BUFFER_VTABLE* vtbl;
};

/* One indexed draw call of a water cell. SIZE 0x14 */
typedef struct WATER_DRAW_RECORD {
	int first_vertex;
	int vertex_count;
	int first_index;
	int face_count;
	void* material;
} WATER_DRAW_RECORD;

/* The squares of a cell that use one texture. SIZE 0x34 */
typedef struct D3_FLOOR_MESH {
	int* blendAttributes;          /* +0x00 */
	int* uniqueVertices;           /* +0x04 */
	int* blendVertices;            /* +0x08 */
	unsigned short* uniqueIndices; /* +0x0c */
	unsigned short* blendIndices;  /* +0x10 */
	unsigned char pad_14[0x8];     /* +0x14 */
	int state;                     /* +0x1c */
	int uniqueVertexCount;         /* +0x20 */
	int blendVertexCount;          /* +0x24 */
	int blended;                   /* +0x28 */
	int uniqueFaceCount;           /* +0x2c */
	int blendFaceCount;            /* +0x30 */
} D3_FLOOR_MESH;

#pragma pack(push, 1)
/* SIZE 0x1f4 */
typedef struct D3_FLOOR_CELL {
	D3_FLOOR_MESH meshes[8];             /* +0x000 */
	D3_INDEX_BUFFER* indexBuffer;        /* +0x1a0 */
	D3_VERTEX_BUFFER* vertexBuffer;      /* +0x1a4 */
	int waterDrawRecordCount;            /* +0x1a8 */
	int waterVertexCount;                /* +0x1ac */
	int waterFaceCount;                  /* +0x1b0 */
	WATER_DRAW_RECORD* waterDrawRecords; /* +0x1b4 */
	D3_FLOOR_WATER_ROW* waterSpanMap;    /* +0x1b8 */
	char waterCellEnabled;               /* +0x1bc */
	unsigned char pad_1bd[0x31];         /* +0x1bd */
	char waterSurfaceEnabled;            /* +0x1ee */
	unsigned char pad_1ef[0x5];          /* +0x1ef */
} D3_FLOOR_CELL;
#pragma pack(pop)

typedef char D3_FLOOR_CELL_size_check[(sizeof(D3_FLOOR_CELL) == 0x1f4) ? 1 : -1];
#endif

#endif /* D3_FLOOR_CELL_H */
