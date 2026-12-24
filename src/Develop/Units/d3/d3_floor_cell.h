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

/* ID3DXMesh */
typedef struct D3_X_MESH D3_X_MESH;

typedef struct D3_X_MESH_VTABLE {
	void* methods00[4];
	int(__stdcall* GetNumFaces)(D3_X_MESH*);
	int(__stdcall* GetNumVertices)(D3_X_MESH*);
} D3_X_MESH_VTABLE;

struct D3_X_MESH {
	D3_X_MESH_VTABLE* vtbl;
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
	D3_X_MESH* uniqueMesh;         /* +0x14 */
	D3_X_MESH* blendMesh;          /* +0x18 */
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
	unsigned char pad_1bd[0x3];          /* +0x1bd */
	float viewCenter[3];                 /* +0x1c0 */
	unsigned char pad_1cc[0x10];         /* +0x1cc */
	float viewDistance;                  /* +0x1dc */
	float nearestDepth;                  /* +0x1e0 */
	float farthestDepth;                 /* +0x1e4 */
	unsigned char pad_1e8[0x6];          /* +0x1e8 */
	unsigned char visible;               /* +0x1ee */
	unsigned char pad_1ef[0x2];          /* +0x1ef */
	unsigned char clipFlags;             /* +0x1f1 */
	unsigned char pad_1f2[0x2];          /* +0x1f2 */
} D3_FLOOR_CELL;
#pragma pack(pop)

typedef char D3_FLOOR_CELL_size_check[(sizeof(D3_FLOOR_CELL) == 0x1f4) ? 1 : -1];
#endif

#endif /* D3_FLOOR_CELL_H */
