#ifndef D3_FLOOR_CHUNK_H
#define D3_FLOOR_CHUNK_H

typedef struct D3_CLIP_PLANE {
	float x;
	float y;
	float z;
	float distance;
} D3_CLIP_PLANE;

/* SIZE 0x68 */
typedef struct D3_CLIP_PLANE_SET {
	unsigned int count;
	unsigned char owned;
	char pad05[3];
	D3_CLIP_PLANE planes[6];
} D3_CLIP_PLANE_SET;

/* SIZE 0x50 */
typedef struct D3_FLOOR_VERTEX {
	float x;
	float y;
	float z;
	char pad0c[4];
	float screen_x;
	float screen_y;
	char pad18[4];
	float inverse_z;
	char pad20[0x20];
	union {
		unsigned int color;
		struct {
			unsigned char blue;
			unsigned char green;
			unsigned char red;
			unsigned char alpha;
		} c;
	} diffuse;
	unsigned int specular;
	int f48;
	unsigned char flags;
	char pad4d[2];
	unsigned char fog;
} D3_FLOOR_VERTEX;

/* Texture coordinates of one floor triangle, SIZE 0x18 */
typedef struct D3_FLOOR_FACE_UV {
	float u0;
	float v0;
	float u1;
	float v1;
	float u2;
	float v2;
} D3_FLOOR_FACE_UV;

/* SIZE 0x28 */
typedef struct D3_FLOOR_FACE {
	D3_FLOOR_VERTEX* vertices[3];
	D3_CLIP_PLANE_SET* clip_planes;
	D3_FLOOR_FACE_UV* uv;
	char* texture;
	float f18;
	float u_scroll;
	float v_scroll;
	unsigned char flags;
	unsigned char material;
	unsigned char diagonal : 1;
	unsigned char rest : 7;
	char pad27;
} D3_FLOOR_FACE;

/* A vertex halfway along an edge shared with a finer chunk, SIZE 0x0c */
typedef struct D3_FLOOR_SPLIT {
	D3_FLOOR_VERTEX* vertex;
	unsigned int x;
	unsigned int y;
} D3_FLOOR_SPLIT;

/* One row of water vertices, ended by a negative row, SIZE 0x14 */
typedef struct D3_FLOOR_WATER_ROW {
	int f00;
	int row;
	int first;
	int last;
	unsigned char material;
	char pad11[3];
} D3_FLOOR_WATER_ROW;

/* SIZE 0x64 */
typedef struct D3_FLOOR_CHUNK {
	char pad00[0x10];
	unsigned int vertex_count;
	int water_vertex_count;
	D3_FLOOR_VERTEX* vertices;
	D3_FLOOR_VERTEX* water_vertices;
	unsigned int face_count;
	int water_face_count;
	D3_FLOOR_FACE* faces;
	D3_FLOOR_FACE* water_faces;
	D3_FLOOR_SPLIT* splits;
	D3_FLOOR_WATER_ROW* water_rows;
	unsigned int split_count;
	D3_FLOOR_FACE_UV* uvs;
	unsigned int uv_count;
	char pad44[0x0c];
	float min_depth;
	float max_depth;
	int lod_change_frames;
	char pad5c[2];
	unsigned char step;
	unsigned char previous_step;
	char has_water;
	unsigned char pending_step;
	unsigned char clip_mask;
	char pad63;
} D3_FLOOR_CHUNK;

/* One colour channel of a floor vertex, limited to a byte. */
#define LIGHT_CHANNEL(out, value)                                                                                      \
	d3_FloatToInt(&channel, value);                                                                                    \
	(out) = channel > 255 ? 255 : channel

/* Lights a floor vertex from its light map byte; bit 7 adds the highlight. */
#define LIGHT_VERTEX(vertex, value)                                                                                    \
	light = (value);                                                                                                   \
	intensity = (float) (unsigned char) (light & 0x7f) * 2.0f;                                                         \
	if (light & 0x80) {                                                                                                \
		LIGHT_CHANNEL(                                                                                                 \
			(vertex)->diffuse.c.red,                                                                                   \
			intensity * d3_FloorLight[0] + d3_FloorHighlight[0] + d3_FloorAmbient[0]                                   \
		);                                                                                                             \
		LIGHT_CHANNEL(                                                                                                 \
			(vertex)->diffuse.c.green,                                                                                 \
			intensity * d3_FloorLight[1] + d3_FloorHighlight[1] + d3_FloorAmbient[1]                                   \
		);                                                                                                             \
		LIGHT_CHANNEL(                                                                                                 \
			(vertex)->diffuse.c.blue,                                                                                  \
			intensity * d3_FloorLight[2] + d3_FloorHighlight[2] + d3_FloorAmbient[2]                                   \
		);                                                                                                             \
	}                                                                                                                  \
	else {                                                                                                             \
		LIGHT_CHANNEL((vertex)->diffuse.c.red, intensity * d3_FloorLight[0] + d3_FloorAmbient[0]);                     \
		LIGHT_CHANNEL((vertex)->diffuse.c.green, intensity * d3_FloorLight[1] + d3_FloorAmbient[1]);                   \
		LIGHT_CHANNEL((vertex)->diffuse.c.blue, intensity * d3_FloorLight[2] + d3_FloorAmbient[2]);                    \
	}                                                                                                                  \
	(vertex)->specular = (vertex)->diffuse.color

#if defined(REBREW_GOLD)
#pragma pack(push, 1)
/* SIZE 0x64 */
typedef struct D3_FLOOR_CHUNK_GOLD {
	unsigned char pad_0[0x10];      /* +0x000 */
	int vertexCount;                /* +0x010 */
	int waterVertexCount;           /* +0x014 */
	char* pointBuffer;              /* +0x018 */
	int waterPointBuffer;           /* +0x01c */
	int faceCount;                  /* +0x020 */
	int waterFaceCount;             /* +0x024 */
	char* polygonBuffer;            /* +0x028 */
	int waterPolygonBuffer;         /* +0x02c */
	void* splitUpdateBuffer;        /* +0x030 */
	void* waterRowBuffer;           /* +0x034 */
	unsigned char pad_38[0x4];      /* +0x038 */
	void* bpBuffer;                 /* +0x03c */
	unsigned char pad_40[0x4];      /* +0x040 */
	unsigned int splitVertexBudget; /* +0x044 */
	unsigned char pad_48[0x10];     /* +0x048 */
	int lodChangeFrames;            /* +0x058 */
	unsigned char pad_5c[0x2];      /* +0x05c */
	char currentLodStep;            /* +0x05e */
	char previousLodStep;           /* +0x05f */
	char hasWater;                  /* +0x060 */
	char pendingLodStep;            /* +0x061 */
	unsigned char pad_62[0x2];      /* +0x062 */
} D3_FLOOR_CHUNK_GOLD;
#pragma pack(pop)

typedef char D3_FLOOR_CHUNK_GOLD_size_check[(sizeof(D3_FLOOR_CHUNK_GOLD) == 0x64) ? 1 : -1];
#endif

#endif /* D3_FLOOR_CHUNK_H */
