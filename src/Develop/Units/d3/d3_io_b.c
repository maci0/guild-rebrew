/* clang-format off */
#define d3_FlInfoChunkTable d3_FlInfoChunkTable_in_header
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_anim.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <string.h>
#include "Develop/Units/vfs/vfs.h"
#undef d3_FlInfoChunkTable
/* clang-format on */

#if defined(REBREW_GOLD)
#define READ_DWORD vfs_ReadDword
#endif

#if !defined(REBREW_GOLD)
#define READ_DWORD vfs_ReadDwordTL
#endif
#define ANIM_STR_RB "rb"

#if defined(REBREW_GOLDDETL)
#define ANIM_RECORD_ALLOC_TAG "d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream)"
#define ANIM_FRAME_TABLE_ALLOC_TAG "d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata)"
#define ANIM_VERTEX_COUNT_ERROR "Inconsistent number of vertices in d3_LoadBinaryAnimStream()"
#define ANIM_VERTEX_DELTAS_ALLOC_TAG "d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata->points)"
#define ANIM_VERTEX_END_TOKEN_ERROR "Expected EXP_DONE in d3_LoadBinaryAnimStream(): ReadVertices"
#define ANIM_UV_END_TOKEN_ERROR "Expected EXP_DONE in d3_LoadBinaryAnimStream(): ReadUVFaces"
#define ANIM_CHUNK_END_TOKEN_ERROR "Expected EXP_EOCHUNK in d3_LoadBinaryAnimStream(): EndOfFrameLoop"
#define ANIM_PACKED_VERTICES_ALLOC_TAG "d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata->wpoints)"
#endif

#if !defined(REBREW_GOLDDETL)
#define ANIM_RECORD_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream)")
#define ANIM_FRAME_TABLE_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata)")
#define ANIM_VERTEX_COUNT_ERROR ("Inconsistent number of vertices in d3_LoadBinaryAnimStream()")
#define ANIM_VERTEX_DELTAS_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata->points)")
#define ANIM_VERTEX_END_TOKEN_ERROR ("Expected EXP_DONE in d3_LoadBinaryAnimStream(): ReadVertices")
#define ANIM_UV_END_TOKEN_ERROR ("Expected EXP_DONE in d3_LoadBinaryAnimStream(): ReadUVFaces")
#define ANIM_CHUNK_END_TOKEN_ERROR ("Expected EXP_EOCHUNK in d3_LoadBinaryAnimStream(): EndOfFrameLoop")
#define ANIM_PACKED_VERTICES_ALLOC_TAG ("d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata->wpoints)")
#endif
#define ANIM_FRAMES(anim) (*(ANIM_STREAM_FRAME**) &(anim)->frame_data)
#define ANIM_MIN(a, b) ((a) > (b) ? (b) : (a))
#define ANIM_MAX(a, b) ((b) > (a) ? (b) : (a))

/* SIZE 0xc */
typedef struct {
	int token;
	void* target; /* handler, or a table when count is not 0 */
	int count;
} D3_CHUNK_ENTRY;

typedef struct {
	char pad00[8];
	int materialIndex;
	char pad0c[4];
	int materialTableBase;
} D3_BIN_MAT_ENV_CTX;

typedef struct {
	char pad00[0xc0];
	char alpha_type;
	char padc1[0xe0 - 0xc1];
} D3_BIN_MAT_ALPHA_REC;

/* SIZE 0xe0 */
typedef struct {
	int pad00[2];
	int material_index;
	int pad0c;
	D3_BIN_MAT_ALPHA_REC* materials;
} D3_BIN_MAT_ALPHA_CTX;

typedef struct {
	int f0;
	int f4;
	int material_index;
	int fc;
	int materials;
} D3_BIN_MAT_ALPHA_VAL_CTX;

typedef struct {
	int pad0;
	int pad1;
	int idx;
	int pad2;
	int base;
} F4dRec;

typedef struct {
	char pad00[0xc8];
	char scroll_mode;
	char padc9[0xe0 - 0xc9];
} D3_BIN_MAT_SCROLL_REC;

/* SIZE 0xe0 */
typedef struct {
	int pad00[2];
	int material_index;
	int pad0c;
	D3_BIN_MAT_SCROLL_REC* materials;
} D3_BIN_MAT_SCROLL_CTX;

typedef struct {
	char pad0000[0xc9];
	char scroll_y;
	char pad00ca[0xe0 - 0xca];
} D3_MAT_CHUNK_REC;

/* SIZE 0xe0 */
typedef struct {
	int pad000;
	int pad004;
	int material_index;
	int pad00c;
	D3_MAT_CHUNK_REC* materials;
} D3_MAT_CHUNK_CTX;

typedef struct D3_MAT_V_TILE_CTX D3_MAT_V_TILE_CTX;

struct D3_MAT_V_TILE_CTX {
	int f0;
	int f4;
	int material_index;
	int f12;
	char* materials;
};

/* SIZE 0x38 */
typedef struct D3_MESH_FACE_RECORD {
	int pad[6];
	int vertexIndices[3];
	int rest[5];
} D3_MESH_FACE_RECORD;

typedef struct Face {
	float uv[3][2];
	int idx[3];
	int rest[5];
} Face;

typedef struct {
	char pad00[0xc];
	int f0c;
	char pad10[8];
	int n;
	char pad1c[4];
	char* recs;
} D3_MESH_STREAM_CTX;

typedef struct {
	char pad00[0x24];
	int f24;
	int f28;
	char pad2c[0xc];
} D3_FACE_MAT_REC;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct D3_BIN_MESH_BUILD_CTX {
	int pad0[5];
	int pendingSectionValueA;
	int pad18;
	int accumulatedSectionValueA;
	int pad20;
	int pendingSectionValueB;
	int pad28;
	int accumulatedSectionValueB;
} D3_BIN_MESH_BUILD_CTX;

#endif
typedef struct {
	char pad00[0x24];
	int n;
	int f28;
	int f2c;
	int f30;
} D3_BIN_POINT_BUF;

typedef struct Vert {
	float x;
	float y;
	float z;
	float rest[3];
} Vert;

/* SIZE 0x58 */
typedef struct Bone {
	char name[0x40];
	float a[3];
	float b[3];
} Bone;

typedef struct {
	float x;
	float y;
	float z;
} ANIM_VEC3;

typedef struct {
	float x;
	float y;
	float z;
	float w;
} ANIM_VEC4;

typedef struct {
	char x;
	char y;
	char z;
} ANIM_PACKED_POINT;

typedef struct {
	ANIM_VEC3 position; /* +0x00 */
	ANIM_VEC3 rotation; /* +0x0c */
} ANIM_ATTACHMENT;

/* SIZE 0xc0 */
typedef struct {
	int time;                       /* +0x00 */
	int duration;                   /* +0x04 */
	ANIM_VEC3 origin;               /* +0x08 */
	ANIM_VEC3 scale;                /* +0x14 */
	ANIM_VEC3 position;             /* +0x20 */
	ANIM_VEC3 rotation;             /* +0x2c */
	char pad_38[0x1c];              /* +0x38 */
	ANIM_ATTACHMENT attachments[4]; /* +0x54 */
	ANIM_PACKED_POINT* wpoints;     /* +0xb4 */
	int field_b8;                   /* +0xb8 */
	ANIM_VEC3* points;              /* +0xbc */
} ANIM_STREAM_FRAME;

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
void* d3_ParseMatDone(void*, void*);
#endif

#if defined(REBREW_GOLDDETL)
void d3_FinalizeMeshSection(int, void*);
#endif
int vfs_ReadData(char* buf, int size, int count, char* stream);

#if !defined(REBREW_GOLD)
int vfs_ReadDwordTL(void* stream, void* dst);
#endif
extern float flt_neg_1e10;
extern float flt_255_0;
void ReportMessage(const char*);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_AdvanceMatSlot(void* unused, void* a);
#endif
void d3_ReadMatBaseMap(void* stream, char* ctx);
void d3_ReadMatBumpMap(void* stream, int* material_context);
void d3_ReadMatEnvMap(void* stream, D3_BIN_MAT_ENV_CTX* c);
void d3_ReadMatAlphaType(void* stream, D3_BIN_MAT_ALPHA_CTX* ctx);
int d3_ReadMatAlphaValue(void* stream, D3_BIN_MAT_ALPHA_VAL_CTX* material_context);
void d3_ReadMatProperties(void* stream, F4dRec* r);
void d3_ReadMatFlags(void* stream, F4dRec* record);
void d3_ReadMatScrollMode(void* stream, D3_BIN_MAT_SCROLL_CTX* ctx);
int d3_ReadMatScrollY(void* stream, D3_MAT_CHUNK_CTX* c);
int d3_ReadMatUTile(int stream, int* material_context);
int d3_ReadMatVTile(void* stream, D3_MAT_V_TILE_CTX* ctx);
int d3_ReadMatUOffset(int stream, char* material_context);
int d3_ReadMatVOffset(int stream, int* material_context);
int d3_ReadMatUvwRotate(int stream, int* material_context);
void d3_ReadNumMaterials(void* p, char* obj);
void d3_ReadFaceIndices(void* stream, char* ctx);
void d3_ReadFaceTexCoords(void* r, char* o);
void d3_ReadFaceMaterialId(void* stream, D3_MESH_STREAM_CTX* c);

#if defined(REBREW_GOLD)
void d3_AccumulateMeshCounts(int unused, int* a);
void d3_ReadBgiHeaderValue(void* a, char* b);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_FinalizeBinMeshSection(int unused, D3_BIN_MESH_BUILD_CTX* ctx);
#endif
void d3_ReadBinPointBufferHeader(void* stream, D3_BIN_POINT_BUF* r);

#if defined(REBREW_GOLD)
void d3_AllocBgiPolyBuffer(void* stream, char* object);
#endif

#if !defined(REBREW_GOLD)
void d3_AllocBgiPolyBuffer(void* a, char* s);
#endif
void d3_ReadMeshVertices(void* r, char* o);
void vfs_SkipCString(void* inputStream);
void d3_SkipBinObjectInt(void* stream, void* unused);
void d3_ReadFlInfoFlags(void* stream, char* out);
int vfs_SkipDword(void* stream);

#if defined(REBREW_GOLD)
void vfs_SkipInt(void* a);
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_SkipBinVersionChunk(void* stream);
#endif
void d3_ReadBinBones(void* stream, char* obj);

/* Chunks of a binary object file, innermost table first. The entry for 0x28 runs at the end of a chunk. */
/* ADDRESS: GOLDTL 0x0067b668 */
/* ADDRESS: GOLDDETL 0x00625f20 */
/* ADDRESS: GOLD 0x005fc6f8 */
/* ADDRESS: GOLDDE 0x005fc6f8 */
D3_CHUNK_ENTRY d3_MaterialChunkTable[16] = {
#if defined(REBREW_GOLD)
	{0x06, (void*) vfs_SkipInt, 0},
#else
	{0x06, (void*) d3_SkipMatDword, 0},
#endif
	{0x07, (void*) d3_ReadMatBaseMap, 0},
	{0x09, (void*) d3_ReadMatBumpMap, 0},
	{0x08, (void*) d3_ReadMatEnvMap, 0},
	{0x0a, (void*) d3_ReadMatAlphaType, 0},
	{0x26, (void*) d3_ReadMatAlphaValue, 0},
	{0x0b, (void*) d3_ReadMatProperties, 0},
	{0x0c, (void*) d3_ReadMatFlags, 0},
	{0x0d, (void*) d3_ReadMatScrollMode, 0},
	{0x0e, (void*) d3_ReadMatScrollY, 0},
	{0x0f, (void*) d3_ReadMatUTile, 0},
	{0x10, (void*) d3_ReadMatVTile, 0},
	{0x11, (void*) d3_ReadMatUOffset, 0},
	{0x12, (void*) d3_ReadMatVOffset, 0},
	{0x13, (void*) d3_ReadMatUvwRotate, 0},
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	{0x28, (void*) d3_ParseMatDone, 0},
#else
	{0x28, (void*) d3_AdvanceMatSlot, 0},
#endif
};
/* ADDRESS: GOLDTL 0x0067b728 */
/* ADDRESS: GOLDDETL 0x00625fe0 */
/* ADDRESS: GOLD 0x005fc7b8 */
/* ADDRESS: GOLDDE 0x005fc7b8 */
D3_CHUNK_ENTRY d3_MaterialListChunkTable[3] = {
	{0x04, (void*) d3_ReadNumMaterials, 0},
	{0x05, d3_MaterialChunkTable, 16},
	{0x28, 0, 0},
};
/* ADDRESS: GOLDTL 0x0067b74c */
/* ADDRESS: GOLDDETL 0x00626004 */
/* ADDRESS: GOLD 0x005fc7dc */
/* ADDRESS: GOLDDE 0x005fc7dc */
D3_CHUNK_ENTRY d3_FaceChunkTable[5] = {
	{0x1d, (void*) d3_ReadFaceIndices, 0},
	{0x1e, (void*) d3_ReadFaceTexCoords, 0},
	{0x1f, (void*) d3_SkipVector3, 0},
	{0x20, (void*) d3_ReadFaceMaterialId, 0},
	{0x28, 0, 0},
};
/* ADDRESS: GOLDTL 0x0067b788 */
/* ADDRESS: GOLDDETL 0x00626040 */
/* ADDRESS: GOLD 0x005fc818 */
/* ADDRESS: GOLDDE 0x005fc818 */
D3_CHUNK_ENTRY d3_MeshChunkTable[6] = {
#if defined(REBREW_GOLD)
	{0x18, (void*) d3_ReadBgiHeaderValue, 0},
#else
	{0x18, (void*) d3_ReadMeshTimeIndex, 0},
#endif
	{0x19, (void*) d3_ReadBinPointBufferHeader, 0},
	{0x1a, (void*) d3_AllocBgiPolyBuffer, 0},
	{0x1b, (void*) d3_ReadMeshVertices, 0},
	{0x1c, d3_FaceChunkTable, 5},
#if defined(REBREW_GOLD)
	{0x28, (void*) d3_AccumulateMeshCounts, 0},
#elif defined(REBREW_GOLDDETL)
	{0x28, (void*) d3_FinalizeMeshSection, 0},
#else
	{0x28, (void*) d3_FinalizeBinMeshSection, 0},
#endif
};
/* ADDRESS: GOLDTL 0x0067b7d0 */
/* ADDRESS: GOLDDETL 0x00626088 */
/* ADDRESS: GOLD 0x005fc860 */
/* ADDRESS: GOLDDE 0x005fc860 */
D3_CHUNK_ENTRY d3_ObjectChunkTable[4] = {
	{0x15, (void*) vfs_SkipCString, 0},
	{0x16, (void*) d3_SkipBinObjectInt, 0},
	{0x17, d3_MeshChunkTable, 6},
	{0x28, 0, 0},
};
/* ADDRESS: GOLDTL 0x0067b800 */
/* ADDRESS: GOLDDETL 0x006260b8 */
/* ADDRESS: GOLD 0x005fc890 */
/* ADDRESS: GOLDDE 0x005fc890 */
D3_CHUNK_ENTRY d3_FlInfoChunkTable[7] = {
	{0x02, (void*) d3_ReadFlInfoFlags, 0},
#if defined(REBREW_GOLD)
	{0x01, (void*) vfs_SkipInt, 0},
#elif defined(REBREW_GOLDDETL)
	{0x01, (void*) d3_SkipMatDword, 0},
#else
	{0x01, (void*) d3_SkipBinVersionChunk, 0},
#endif
	{0x00, (void*) vfs_SkipDword, 0},
	{0x03, d3_MaterialListChunkTable, 3},
	{0x14, d3_ObjectChunkTable, 4},
	{0x37, (void*) d3_ReadBinBones, 0},
	{0x28, 0, 0},
};
int d3_BinaryChunkDepth = 0;

/* ADDRESS: GOLDTL 0x0044d770 */
/* ADDRESS: GOLDDETL 0x004434c0 */
/* ADDRESS: GOLDDE 0x0044eea0 */
int vfs_ReadStreamToken(void* h)
{
	int c;

	if (vfs_ReadData((char*) &h, 1, 1, h) == 0) {
		return 0x2b;
	}
	c = *(signed char*) &h;
	if (c < 0 || c >= 0x3b) {
		c = 0x27;
	}
	return c;
}

/* ADDRESS: GOLDDETL 0x00443500 */
/* ADDRESS: GOLDDE 0x0044eee0 */
int FindTableEntryIndex(int value, int* p)
{
	int i;

	for (i = 0; i < 0x40; i++, p += 3) {
		if (value == *p) {
			return i;
		}
		if (*p == 0x28) {
			break;
		}
	}
	return 0x27;
}

/* ADDRESS: GOLDTL 0x0044d7e0 */
/* ADDRESS: GOLDDETL 0x00443530 */
/* ADDRESS: GOLDDE 0x0044ef10 */
void d3_DispatchBinaryChunks(void* stream, int* table, int kind, void* extra)
{
	int* rec;
	int idx;
	int token;

	token = vfs_ReadStreamToken(stream);
	if (token != 0x27) {
		do {
			if (token == 0x2f) {
				break;
			}
			if (token == 0x2b) {
				break;
			}
			if (token == 0x28) {
				idx = FindTableEntryIndex(0x28, table, kind);
				if (idx != 0x27) {
					if (table[idx * 3 + 1] != 0) {
						((void (*)(void*, void*)) table[idx * 3 + 1])(stream, extra);
					}
				}
				break;
			}
			idx = FindTableEntryIndex(token, table, kind);
			if (idx != 0x27) {
				rec = table + idx * 3;
				if (rec[1] != 0 && rec[2] == 0) {
					((void (*)(void*, void*)) rec[1])(stream, extra);
				}
				else {
					int r2;

					r2 = rec[2];
					d3_BinaryChunkDepth++;
					if (r2 == 0) {
						d3_DispatchBinaryChunks(stream, table, kind, extra);
					}
					else {
						d3_DispatchBinaryChunks(stream, (int*) rec[1], rec[2], extra);
					}
				}
			}
			token = vfs_ReadStreamToken(stream);
		} while (token != 0x27);
	}
	d3_BinaryChunkDepth--;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* d3_ParseMatDone -- increments dword at (param2)+8. */
/* ADDRESS: GOLDTL 0x0044d8d0 */
void d3_AdvanceMatSlot(void* unused, void* a)
{
	(void) unused;
	(*(int*) ((char*) a + 8))++;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00443620 */
void d3_SkipMatDword(void* stream)
{
	int x;

	x = 0;
	vfs_ReadDwordTL(stream, &x);
}

#endif
/* ADDRESS: GOLD 0x0044efd0 */
/* ADDRESS: GOLDTL 0x0044d900 */
/* ADDRESS: GOLDDETL 0x00443640 */
/* ADDRESS: GOLDDE 0x0044f030 */
void d3_ReadMatBaseMap(void* stream, char* ctx)
{
	char buf[0x100];
	char* p;
	char* d;
	char c;

	vfs_ReadCString(stream, buf);
	p = strrchr(buf, '.');
	if (p != 0) {
		*p = 0;
	}
	p = buf;
	d = *(char**) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0;
	do {
		c = *p++;
		*d++ = c;
	} while (c != 0);
}

/* ADDRESS: GOLDDETL 0x004436a0 */
/* ADDRESS: GOLDDE 0x0044f090 */
void d3_ReadMatBumpMap(void* stream, int* material_context)
{
	char texture_path[0x100];
	char* extension;
	char* destination;
	char* source;
	char character;

	vfs_ReadCString(stream, texture_path);
	extension = strrchr(texture_path, '.');
	if (extension != 0) {
		*extension = 0;
	}
	source = texture_path;
	destination = (char*) material_context[4] + material_context[2] * 0xe0 + 0x40;
	do {
		character = *source++;
		*destination++ = character;
	} while (character != 0);
}

/* ADDRESS: GOLD 0x0044f090 */
/* ADDRESS: GOLDTL 0x0044d9c0 */
/* ADDRESS: GOLDDETL 0x00443700 */
/* ADDRESS: GOLDDE 0x0044f0f0 */
void d3_ReadMatEnvMap(void* stream, D3_BIN_MAT_ENV_CTX* c)
{
	char buf[0x100];
	char* dot;
	char* s;
	char* d;
	char ch;

	vfs_ReadCString(stream, buf);
	dot = strrchr(buf, '.');
	if (dot != 0) {
		*dot = 0;
	}
	s = buf;
	d = (char*) (c->materialTableBase + c->materialIndex * 0xe0 + 0x80);
	do {
		ch = *s++;
		*d++ = ch;
	} while (ch != 0);
}

/* SIZE 0x14 */
/* ADDRESS: GOLD 0x0044f100 */
/* ADDRESS: GOLDTL 0x0044da30 */
/* ADDRESS: GOLDDETL 0x00443770 */
/* ADDRESS: GOLDDE 0x0044f160 */
void d3_ReadMatAlphaType(void* stream, D3_BIN_MAT_ALPHA_CTX* ctx)
{
	vfs_ReadByte(stream, &ctx->materials[ctx->material_index].alpha_type);
}

/* ADDRESS: GOLD 0x0044f130 */
/* ADDRESS: GOLDTL 0x0044da60 */
/* ADDRESS: GOLDDETL 0x004437a0 */
/* ADDRESS: GOLDDE 0x0044f190 */
int d3_ReadMatAlphaValue(void* stream, D3_BIN_MAT_ALPHA_VAL_CTX* material_context)
{
	return vfs_ReadByte(
		stream,
		(void*) (((material_context->material_index * 7) << 5) + material_context->materials + 0xc1)
	);
}

/* ADDRESS: GOLD 0x0044f160 */
/* ADDRESS: GOLDTL 0x0044da90 */
/* ADDRESS: GOLDDETL 0x004437d0 */
/* ADDRESS: GOLDDE 0x0044f1c0 */
void d3_ReadMatProperties(void* stream, F4dRec* r)
{
	vfs_ReadByte(stream, &stream);
	*(unsigned char*) ((char*) r->base + r->idx * 0xe0 + 0xc2) = *(unsigned char*) &stream & 1;
	*(unsigned char*) ((char*) r->base + r->idx * 0xe0 + 0xc5) = (*(unsigned char*) &stream >> 1) & 1;
	*(unsigned char*) ((char*) r->base + r->idx * 0xe0 + 0xc6) = (*(unsigned char*) &stream >> 2) & 0xf;
	*(unsigned char*) ((char*) r->base + r->idx * 0xe0 + 0xc3) = (*(unsigned char*) &stream >> 6) & 1;
}

/* SIZE 0x14 */
/* ADDRESS: GOLDDETL 0x00443880 */
/* ADDRESS: GOLDDE 0x0044f270 */
void d3_ReadMatFlags(void* stream, F4dRec* record)
{
	vfs_ReadByte(stream, (char*) &stream);
	*(unsigned char*) ((char*) record->base + record->idx * 0xe0 + 0xc4) = *(unsigned char*) &stream & 1;
	*(unsigned char*) ((char*) record->base + record->idx * 0xe0 + 0xc7) = *(unsigned char*) &stream & 0xfe;
}

/* SIZE 0x14 */
/* ADDRESS: GOLD 0x0044f270 */
/* ADDRESS: GOLDTL 0x0044dba0 */
/* ADDRESS: GOLDDETL 0x004438e0 */
/* ADDRESS: GOLDDE 0x0044f2d0 */
void d3_ReadMatScrollMode(void* stream, D3_BIN_MAT_SCROLL_CTX* ctx)
{
	vfs_ReadByte(stream, &ctx->materials[ctx->material_index].scroll_mode);
}

/* SIZE 0x14 */
/* ADDRESS: GOLD 0x0044f2a0 */
/* ADDRESS: GOLDTL 0x0044dbd0 */
/* ADDRESS: GOLDDETL 0x00443910 */
/* ADDRESS: GOLDDE 0x0044f300 */
int d3_ReadMatScrollY(void* stream, D3_MAT_CHUNK_CTX* c)
{
	return vfs_ReadByte(stream, &c->materials[c->material_index].scroll_y);
}

/* ADDRESS: GOLD 0x0044f2d0 */
/* ADDRESS: GOLDTL 0x0044dc00 */
/* ADDRESS: GOLDDETL 0x00443940 */
/* ADDRESS: GOLDDE 0x0044f330 */
int d3_ReadMatUTile(int stream, int* material_context)
{
	return vfs_ReadDword((void*) stream, (void*) (material_context[2] * 224 + material_context[4] + 0xcc));
}

/* ADDRESS: GOLD 0x0044f300 */
/* ADDRESS: GOLDTL 0x0044dc30 */
/* ADDRESS: GOLDDETL 0x00443970 */
/* ADDRESS: GOLDDE 0x0044f360 */
int d3_ReadMatVTile(void* stream, D3_MAT_V_TILE_CTX* ctx)
{
	return vfs_ReadDword(stream, ctx->materials + ctx->material_index * 224 + 0xd0);
}

/* ADDRESS: GOLD 0x0044f330 */
/* ADDRESS: GOLDTL 0x0044dc60 */
/* ADDRESS: GOLDDETL 0x004439a0 */
/* ADDRESS: GOLDDE 0x0044f390 */
int d3_ReadMatUOffset(int stream, char* material_context)
{
	return vfs_ReadDword(
		(void*) stream,
		(void*) (*(int*) (material_context + 8) * 224 + *(int*) (material_context + 0x10) + 0xd4)
	);
}

/* ADDRESS: GOLD 0x0044f360 */
/* ADDRESS: GOLDTL 0x0044dc90 */
/* ADDRESS: GOLDDETL 0x004439d0 */
/* ADDRESS: GOLDDE 0x0044f3c0 */
int d3_ReadMatVOffset(int stream, int* material_context)
{
	return vfs_ReadDword(stream, material_context[2] * 224 + material_context[4] + 0xd8);
}

/* ADDRESS: GOLD 0x0044f390 */
/* ADDRESS: GOLDTL 0x0044dcc0 */
/* ADDRESS: GOLDDETL 0x00443a00 */
/* ADDRESS: GOLDDE 0x0044f3f0 */
int d3_ReadMatUvwRotate(int stream, int* material_context)
{
	return vfs_ReadDword(stream, ((char*) material_context[4] + material_context[2] * 0xe0 + 0xdc));
}

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
#if defined(REBREW_GOLD)
#define vfs_ReadDword ((void (*)(void*, void*)) vfs_ReadDword)
#endif
#if !defined(REBREW_GOLD)
#define vfs_ReadDwordTL ((void (*)(void*, void*)) vfs_ReadDwordTL)
#endif
#if defined(REBREW_GOLD)
#define vfs_ReadDword ((void (*)(void*, void*)) vfs_ReadDword)
#endif
/* ADDRESS: GOLDTL 0x0044dcf0 */
/* ADDRESS: GOLDDETL 0x00443a30 */
/* ADDRESS: GOLDDE 0x0044f420 */
/* ADDRESS: GOLD 0x0044f3c0 */
void d3_ReadNumMaterials(void* p, char* obj)
{
	int count;

	vfs_ReadDwordTL(p, obj + 0xc);
	count = *(int*) (obj + 0xc);
	*(int*) (obj + 8) = 0;
	if (count > 0) {
		*(void**) (obj + 0x10) = m_alloc(count * 224, "d3_io_b:BGIMaterialBuffer");
	}
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDword
#endif
#if !defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif
#if defined(REBREW_GOLD)
#undef vfs_ReadDword
#endif
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
/* ADDRESS: GOLDDETL 0x00443a80 */
/* ADDRESS: GOLDDE 0x0044f470 */
void d3_ReadFaceIndices(void* stream, char* ctx)
{
	int t;

	vfs_ReadDwordTL(stream, &t);
	(*(D3_MESH_FACE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].vertexIndices[0] = *(int*) (ctx + 0x2c) + t;
	vfs_ReadDwordTL(stream, &t);
	(*(D3_MESH_FACE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].vertexIndices[1] = *(int*) (ctx + 0x2c) + t;
	vfs_ReadDwordTL(stream, &t);
	(*(D3_MESH_FACE_RECORD**) (ctx + 0x20))[*(int*) (ctx + 0x18)].vertexIndices[2] = *(int*) (ctx + 0x2c) + t;
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

/* ADDRESS: GOLDDETL 0x00443b10 */
/* ADDRESS: GOLDDE 0x0044f500 */
void d3_ReadFaceTexCoords(void* r, char* o)
{
	float t;
	int i;

	for (i = 0; i < 3; i++) {
		vfs_ReadDword(r, &(*(Face**) (o + 0x20))[*(int*) (o + 0x18)].uv[i][0]);
	}
	for (i = 0; i < 3; i++) {
		vfs_ReadDword(r, &(*(Face**) (o + 0x20))[*(int*) (o + 0x18)].uv[i][1]);
	}
	for (i = 0; i < 3; i++) {
		vfs_ReadDword(r, &t);
	}
}

/* ADDRESS: GOLDDETL 0x00443b90 */
/* ADDRESS: GOLDDE 0x0044f580 */
void d3_SkipVector3(void* r)
{
	float t;
	int i;

	for (i = 0; i < 3; i++) {
		vfs_ReadDword(r, &t);
	}
}

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
/* ADDRESS: GOLD 0x0044f540 */
/* ADDRESS: GOLDTL 0x0044de70 */
/* ADDRESS: GOLDDETL 0x00443bb0 */
/* ADDRESS: GOLDDE 0x0044f5a0 */
void d3_ReadFaceMaterialId(void* stream, D3_MESH_STREAM_CTX* c)
{
	unsigned char materialIdByte;

	((D3_FACE_MAT_REC*) c->recs)[c->n].f24 = -1;
	if (c->f0c > 0xfe) {
		vfs_ReadDwordTL(stream, &((D3_FACE_MAT_REC*) c->recs)[c->n].f28);
		c->n++;
		return;
	}
	vfs_ReadByte(stream, &materialIdByte);
	if (materialIdByte == 0xff) {
		((D3_FACE_MAT_REC*) c->recs)[c->n].f28 = -1;
		c->n++;
		return;
	}
	((D3_FACE_MAT_REC*) c->recs)[c->n].f28 = materialIdByte;
	c->n++;
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044f5f0 */
/* ADDRESS: GOLDDE 0x0044ecb0 */
void d3_AccumulateMeshCounts(int unused, int* a)
{
	(void) unused;
	a[7] += a[5];
	a[5] = 0;
	a[11] += a[9];
	a[9] = 0;
}

/* ADDRESS: GOLD 0x0044f620 */
/* ADDRESS: GOLDDE 0x0044f650 */
void d3_ReadBgiHeaderValue(void* a, char* b)
{
	vfs_ReadDword(a, b + 4);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0x30 */
void d3_FinalizeBinMeshSection(int unused, D3_BIN_MESH_BUILD_CTX* ctx)
{
	ctx->accumulatedSectionValueA += ctx->pendingSectionValueA;
	ctx->pendingSectionValueA = 0;
	ctx->accumulatedSectionValueB += ctx->pendingSectionValueB;
	ctx->pendingSectionValueB = 0;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0044df50 */
/* ADDRESS: GOLDDETL 0x00443c60 */
void d3_ReadMeshTimeIndex(void* stream, char* out)
{
	vfs_ReadDwordTL(stream, out + 4);
}

#endif
#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
/* ADDRESS: GOLDTL 0x0044df60 */
/* ADDRESS: GOLDDETL 0x00443c70 */
/* ADDRESS: GOLDDE 0x0044f660 */
/* ADDRESS: GOLD 0x0044f630 */
void d3_ReadBinPointBufferHeader(void* stream, D3_BIN_POINT_BUF* r)
{
	vfs_ReadDwordTL(stream, &r->n);
	if (r->n <= 0) {
		return;
	}
	if (r->f30 != 0) {
		return;
	}
	r->f28 = 0;
	r->f2c = 0;
	r->f30 = m_alloc(0x60000, "d3_io_b:BGIPointBuffer");
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

#if defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define m_alloc ((void* (*)(int, char*) ) m_alloc)
#endif
/* ADDRESS: GOLD 0x0044f680 */
/* ADDRESS: GOLDDE 0x0044f6b0 */
void d3_AllocBgiPolyBuffer(void* stream, char* object)
{
	int* count;

	count = (int*) (object + 0x14);
	vfs_ReadDword(stream, count);
	if (*count > 0 && *(void**) (object + 0x20) == 0) {
		*(int*) (object + 0x18) = 0;
		*(int*) (object + 0x1c) = 0;
		*(void**) (object + 0x20) = m_alloc(0xe0000, "d3_io_b:BGIPolyBuffer");
	}
}
#if !defined(REBREW_GOLD)
#undef m_alloc
#endif

#endif

#if !defined(REBREW_GOLD)
#if !defined(REBREW_GOLD)
#define m_alloc ((void* (*)(int, char*) ) m_alloc)
#endif
/* ADDRESS: GOLDTL 0x0044dfb0 */
/* ADDRESS: GOLDDETL 0x00443cc0 */
void d3_AllocBgiPolyBuffer(void* a, char* s)
{
	int* n;

	n = (int*) (s + 0x14);
	vfs_ReadDwordTL(a, n);
	if (*n > 0 && *(void**) (s + 0x20) == 0) {
		*(int*) (s + 0x18) = 0;
		*(int*) (s + 0x1c) = 0;
		*(void**) (s + 0x20) = m_alloc(0xe0000, "d3_io_b:BGIPolyBuffer");
	}
}
#if !defined(REBREW_GOLD)
#undef m_alloc
#endif

#endif
/* ADDRESS: GOLDDETL 0x00443d10 */
/* ADDRESS: GOLDDE 0x0044f700 */
void d3_ReadMeshVertices(void* r, char* o)
{
	int i;

	for (i = 0; i < *(int*) (o + 0x24); i++) {
		vfs_ReadDword(r, &(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].x);
		vfs_ReadDword(r, &(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].y);
		vfs_ReadDword(r, &(*(Vert**) (o + 0x30))[*(int*) (o + 0x28)].z);
		(*(int*) (o + 0x28))++;
	}
}

/* ADDRESS: GOLDDETL 0x00443d80 */
/* ADDRESS: GOLDDE 0x0044f770 */
void vfs_SkipCString(void* inputStream)
{
	char buf[0x100];

	vfs_ReadCString(inputStream, buf);
}

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
/* ADDRESS: GOLD 0x0044f760 */
/* ADDRESS: GOLDTL 0x0044e090 */
/* ADDRESS: GOLDDETL 0x00443da0 */
/* ADDRESS: GOLDDE 0x0044f790 */
void d3_SkipBinObjectInt(void* stream, void* unused)
{
	vfs_ReadDwordTL(stream, &stream);
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

/* ADDRESS: GOLD 0x0044f770 */
/* ADDRESS: GOLDTL 0x0044e0a0 */
/* ADDRESS: GOLDDETL 0x00443db0 */
/* ADDRESS: GOLDDE 0x0044f7a0 */
void d3_ReadFlInfoFlags(void* stream, char* out)
{
	unsigned char b;

	vfs_ReadByte(stream, &b);
	out[0] = b & 1;
	out[1] = (b >> 1) & 1;
}

/* ADDRESS: GOLDDETL 0x00443de0 */
/* ADDRESS: GOLDDE 0x0044f7d0 */
int vfs_SkipDword(void* stream)
{
	return vfs_ReadData((char*) &stream, 4, 1, stream);
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0044f010 */
void vfs_SkipInt(void* a)
{
	int x;
	x = 0;
	vfs_ReadDword(a, &x);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_SkipBinVersionChunk(void* stream)
{
	int x;

	x = 0;
	vfs_ReadDwordTL(stream, &x);
}

#endif
/* ADDRESS: GOLD 0x0044f7e0 */
/* ADDRESS: GOLDDETL 0x00443e00 */
/* ADDRESS: GOLDDE 0x0044f7f0 */
void d3_ReadBinBones(void* stream, char* obj)
{
	int n;
	char c;
	int i;

	n = 0;
#if defined(REBREW_GOLD)
	vfs_ReadDword(stream, &n);
#else
	vfs_ReadDwordTL(stream, &n);
#endif
	*(int*) (obj + 0x34) = n;
	for (i = 0; i < n; i++) {
		vfs_ReadByte(stream, &c);
		vfs_ReadCString(stream, ((Bone*) (obj + 0x38))[i].name);
		vfs_ReadByte(stream, &c);
		vfs_ReadVec3(stream, ((Bone*) (obj + 0x38))[i].a);
		vfs_ReadByte(stream, &c);
		vfs_ReadVec3(stream, ((Bone*) (obj + 0x38))[i].b);
	}
}

/* ADDRESS: GOLD 0x0044f860 */
/* ADDRESS: GOLDTL 0x0044e190 */
/* ADDRESS: GOLDDETL 0x00443e80 */
/* ADDRESS: GOLDDE 0x0044f870 */
void d3_LoadFlInfoChunks(void* magic, int info)
{
	void* h;
	int v;

	h = magic;
	vfs_ReadData((char*) &magic, 4, 1, h);
	if (vfs_ReadStreamToken(h) == 0x2e) {
		READ_DWORD(h, &v);
		d3_DispatchBinaryChunks(h, (int*) ((char*) d3_FlInfoChunkTable), 7, (void*) info);
	}
}

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
/* ADDRESS: GOLDTL 0x0044e1e0 */
/* ADDRESS: GOLD 0x0044f8b0 */
/* ADDRESS: GOLDDETL 0x00443ed0 */
/* ADDRESS: GOLDDE 0x0044f8c0 */
char* d3_LoadBinaryAnimStream(char* path, char* name, char loop)
{
	int i;
	int vertex_count;
	int frameCount;
	int attachment_count;
	int vertex_count_override;
	int vertex_base;
	int mesh_chunk_count;
	int uv_face_count;
	int first_frame_override;
	int last_frame_override;
	int frame_time;
	int mesh;
	int uv_face_count_override;
	char stream_header_bytes[4];
	ANIM_VEC4 vec;
	ANIM_VEC4 low;
	ANIM_VEC4 vec2;
	ANIM_VEC4 high;
	char has_vertex_chunks;
	char has_uv_face_chunks;
	int token;
	int j;
	void* stream;
	D3_ANIM* animation;

	first_frame_override = -1;
	last_frame_override = -1;
	vertex_count_override = -1;
	animation = 0;
	uv_face_count_override = -1;
	frameCount = 0;
	mesh_chunk_count = 1;
	attachment_count = 0;
	has_uv_face_chunks = 0;
	has_vertex_chunks = 1;
	stream = vfs_Tfopen(path, ANIM_STR_RB, vfs_RootDir);
	if (stream != 0) {
		vfs_ReadData(stream_header_bytes, 4, 1, stream);
		token = vfs_ReadStreamToken(stream);
		if (token == 0x30) {
			vfs_ReadDwordTL(stream, &i);
			if (vfs_ReadStreamToken(stream) == 1) {
				vfs_ReadDwordTL(stream, &i);
				if ((unsigned int) i > 0xabcd0001) {
					CloseVfsStream(stream);
					return 0;
				}
			}
			token = vfs_ReadStreamToken(stream);
			if (token == 0x23) {
				vfs_ReadDwordTL(stream, &frameCount);
				if (frameCount > 0) {
					animation = m_alloc(0x16c, ANIM_RECORD_ALLOC_TAG);
					strncpy((char*) animation, name, 0x3f);
					animation->frame_count = frameCount;
					animation->first_frame = 0;
					animation->last_frame = animation->frame_count - 1;
					animation->normals_calculated = 0;
					animation->loop = loop;
					animation->frame_data =
						m_alloc(animation->frame_count * sizeof(ANIM_STREAM_FRAME), ANIM_FRAME_TABLE_ALLOC_TAG);
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x33) {
				vfs_ReadByte(stream, &has_vertex_chunks);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x24) {
				vfs_ReadByte(stream, &has_uv_face_chunks);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x37) {
				vfs_ReadDwordTL(stream, &attachment_count);
				if (animation != 0) {
					animation->attachment_count = attachment_count;
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x36) {
				vfs_ReadDwordTL(stream, &mesh_chunk_count);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x34) {
				vfs_ReadDwordTL(stream, &vertex_count_override);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x35) {
				vfs_ReadDwordTL(stream, &uv_face_count_override);
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x29) {
				vfs_ReadDwordTL(stream, &first_frame_override);
				if (animation != 0) {
					animation->first_frame = first_frame_override;
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (token == 0x2a) {
				vfs_ReadDwordTL(stream, &last_frame_override);
				if (animation != 0) {
					animation->last_frame = last_frame_override;
				}
				token = vfs_ReadStreamToken(stream);
			}
			if (animation != 0 && animation->first_frame > animation->last_frame) {
				i = animation->last_frame;
				animation->last_frame = animation->first_frame;
				animation->first_frame = i;
			}
			for (i = 0; i < frameCount; i++) {
				frame_time = -1;
				vertex_base = 0;
				for (mesh = 0; mesh < mesh_chunk_count; mesh++) {
					if (token == 0x18) {
						vfs_ReadDwordTL(stream, &frame_time);
						if (animation != 0) {
							ANIM_FRAMES(animation)[i].time = frame_time;
						}
						token = vfs_ReadStreamToken(stream);
					}
					vertex_count = 0;
					if (has_vertex_chunks != 0 && token == 0x19) {
						vfs_ReadDwordTL(stream, &vertex_count);
						if (animation != 0) {
							if (animation->vertex_count == 0) {
								if (vertex_count_override >= 0) {
									animation->vertex_count = vertex_count_override;
								}
								else {
									animation->vertex_count = vertex_count;
								}
							}
							else if (vertex_count_override == -1 && animation->vertex_count != vertex_count) {
								ReportMessage(ANIM_VERTEX_COUNT_ERROR);
							}
						}
						token = vfs_ReadStreamToken(stream);
					}
					if (token == 0x21) {
						if (animation != 0 && vertex_base == 0) {
							if (vertex_count_override > 0) {
								j = (int) (ANIM_FRAMES(animation)[i].points = m_alloc(
											   vertex_count_override * sizeof(ANIM_VEC3),
											   ANIM_VERTEX_DELTAS_ALLOC_TAG
										   ));
							}
							else {
								ANIM_FRAMES(animation)
								[i].points = m_alloc(
									(vertex_base + vertex_count) * sizeof(ANIM_VEC3),
									ANIM_VERTEX_DELTAS_ALLOC_TAG
								);
							}
						}
						for (j = 0; j < vertex_count; j++) {
							vfs_ReadVec3(stream, &vec);
							if (animation != 0) {
								if (i == 0) {
									ANIM_FRAMES(animation)[i].points[vertex_base + j].x = vec.x;
									ANIM_FRAMES(animation)[i].points[vertex_base + j].y = vec.y;
									ANIM_FRAMES(animation)[i].points[vertex_base + j].z = vec.z;
								}
								else {
									ANIM_FRAMES(animation)
									[i].points[vertex_base + j].x =
										vec.x - ANIM_FRAMES(animation)[0].points[vertex_base + j].x;
									ANIM_FRAMES(animation)
									[i].points[vertex_base + j].y =
										vec.y - ANIM_FRAMES(animation)[0].points[vertex_base + j].y;
									ANIM_FRAMES(animation)
									[i].points[vertex_base + j].z =
										vec.z - ANIM_FRAMES(animation)[0].points[vertex_base + j].z;
								}
							}
						}
						vertex_base += vertex_count;
						token = vfs_ReadStreamToken(stream);
						if (token != 0x28) {
							ReportMessage(ANIM_VERTEX_END_TOKEN_ERROR);
						}
						else {
							token = vfs_ReadStreamToken(stream);
						}
					}
					if (has_uv_face_chunks != 0 && token == 0x1a) {
						vfs_ReadDwordTL(stream, &uv_face_count);
						token = vfs_ReadStreamToken(stream);
						if (token == 0x22) {
							for (j = 0; j < uv_face_count; j++) {
								vfs_ReadVec3(stream, &vec);
								vfs_ReadVec3(stream, &vec2);
							}
							token = vfs_ReadStreamToken(stream);
						}
						if (token != 0x28) {
							ReportMessage(ANIM_UV_END_TOKEN_ERROR);
						}
						else {
							token = vfs_ReadStreamToken(stream);
						}
					}
				}
				if (token == 0x31) {
					vfs_ReadVec3(stream, &vec);
					vfs_ReadVec3(stream, &vec2);
					if (animation != 0) {
						ANIM_FRAMES(animation)[i].position.x = vec.x;
						ANIM_FRAMES(animation)[i].position.y = vec.y;
						ANIM_FRAMES(animation)[i].position.z = vec.z;
						ANIM_FRAMES(animation)[i].rotation.x = vec2.x;
						ANIM_FRAMES(animation)[i].rotation.y = vec2.y;
						ANIM_FRAMES(animation)[i].rotation.z = vec2.z;
					}
					token = vfs_ReadStreamToken(stream);
				}
				for (j = 0; j < attachment_count; j++) {
					if (token == 0x38) {
						vfs_ReadCString(stream, (char*) animation + 0x40 + j * 0x40);
						token = vfs_ReadStreamToken(stream);
					}
					if (token == 0x39) {
						vfs_ReadVec3(stream, &ANIM_FRAMES(animation)[i].attachments[j].position);
						token = vfs_ReadStreamToken(stream);
					}
					if (token == 0x3a) {
						vfs_ReadVec3(stream, &ANIM_FRAMES(animation)[i].attachments[j].rotation);
						token = vfs_ReadStreamToken(stream);
					}
				}
			}
			if (token == 0x32) {
				vfs_ReadVec3(stream, &vec);
				vfs_ReadVec3(stream, &vec2);
				token = vfs_ReadStreamToken(stream);
			}
			if (token != 0x2f) {
				ReportMessage(ANIM_CHUNK_END_TOKEN_ERROR);
			}
			if (animation != 0) {
				if (vertex_count_override >= 0) {
					vertex_count = vertex_count_override;
				}
				if (uv_face_count_override >= 0) {
					uv_face_count = uv_face_count_override;
				}
				if (animation->first_frame < 0) {
					animation->first_frame = 0;
				}
				if (animation->first_frame >= animation->frame_count) {
					animation->first_frame = animation->frame_count - 1;
				}
				if (animation->last_frame < 0) {
					animation->last_frame = 0;
				}
				if (animation->last_frame >= animation->frame_count) {
					animation->last_frame = animation->frame_count - 1;
				}
				for (i = 0; i < frameCount - 1; i++) {
					ANIM_FRAMES(animation)
					[i].duration = ANIM_FRAMES(animation)[i + 1].time - ANIM_FRAMES(animation)[i].time;
				}
				ANIM_FRAMES(animation)[frameCount - 1].duration = ANIM_FRAMES(animation)[frameCount - 2].duration;
				for (i = 1; i < frameCount; i++) {
					ANIM_FRAMES(animation)[i].position.x -= ANIM_FRAMES(animation)[0].position.x;
					ANIM_FRAMES(animation)[i].position.y -= ANIM_FRAMES(animation)[0].position.y;
					ANIM_FRAMES(animation)[i].position.z -= ANIM_FRAMES(animation)[0].position.z;
					ANIM_FRAMES(animation)[i].rotation.x -= ANIM_FRAMES(animation)[0].rotation.x;
					ANIM_FRAMES(animation)[i].rotation.y -= ANIM_FRAMES(animation)[0].rotation.y;
					ANIM_FRAMES(animation)[i].rotation.z -= ANIM_FRAMES(animation)[0].rotation.z;
				}
				ANIM_FRAMES(animation)[0].position.x = 0;
				ANIM_FRAMES(animation)[0].position.y = 0;
				ANIM_FRAMES(animation)[0].position.z = 0;
				ANIM_FRAMES(animation)[0].rotation.x = 0;
				ANIM_FRAMES(animation)[0].rotation.y = 0;
				ANIM_FRAMES(animation)[0].rotation.z = 0;
				for (i = 0; i < animation->vertex_count; i++) {
					ANIM_FRAMES(animation)[0].points[i].x = 0;
					ANIM_FRAMES(animation)[0].points[i].y = 0;
					ANIM_FRAMES(animation)[0].points[i].z = 0;
				}
				for (i = 0; i < frameCount; i++) {
					if (animation->loop != 0) {
						for (j = 0; j < animation->vertex_count; j++) {
							ANIM_FRAMES(animation)[i].points[j].x -= ANIM_FRAMES(animation)[i].position.x;
							ANIM_FRAMES(animation)[i].points[j].y -= ANIM_FRAMES(animation)[i].position.y;
							ANIM_FRAMES(animation)[i].points[j].z -= ANIM_FRAMES(animation)[i].position.z;
						}
						for (j = 0; j < attachment_count; j++) {
							ANIM_FRAMES(animation)[i].attachments[j].position.x -= ANIM_FRAMES(animation)[i].position.x;
							ANIM_FRAMES(animation)[i].attachments[j].position.y -= ANIM_FRAMES(animation)[i].position.y;
							ANIM_FRAMES(animation)[i].attachments[j].position.z -= ANIM_FRAMES(animation)[i].position.z;
						}
					}
					low.x = 1e+10f;
					low.y = 1e+10f;
					low.z = 1e+10f;
					high.x = -1e+10f;
					high.y = -1e+10f;
					high.z = -1e+10f;
					for (j = 0; j < vertex_count; j++) {
						low.x = ANIM_MIN(ANIM_FRAMES(animation)[i].points[j].x, low.x);
						low.y = ANIM_MIN(ANIM_FRAMES(animation)[i].points[j].y, low.y);
						low.z = ANIM_MIN(ANIM_FRAMES(animation)[i].points[j].z, low.z);
						high.x = ANIM_MAX(ANIM_FRAMES(animation)[i].points[j].x, high.x);
						high.y = ANIM_MAX(ANIM_FRAMES(animation)[i].points[j].y, high.y);
						high.z = ANIM_MAX(ANIM_FRAMES(animation)[i].points[j].z, high.z);
					}
					ANIM_FRAMES(animation)[i].origin.x = low.x;
					ANIM_FRAMES(animation)[i].origin.y = low.y;
					ANIM_FRAMES(animation)[i].origin.z = low.z;
					vec.x = high.x - low.x;
					vec.y = high.y - low.y;
					vec.z = high.z - low.z;
					ANIM_FRAMES(animation)[i].scale.x = vec.x * 0.00392156886f;
					ANIM_FRAMES(animation)[i].scale.y = vec.y * 0.00392156886f;
					ANIM_FRAMES(animation)[i].scale.z = vec.z * 0.00392156886f;
					ANIM_FRAMES(animation)[i].duration *= 3;
					ANIM_FRAMES(animation)
					[i].wpoints = m_alloc(vertex_count * sizeof(ANIM_PACKED_POINT), ANIM_PACKED_VERTICES_ALLOC_TAG);
					for (j = 0; j < vertex_count; j++) {
						vec2.x = ANIM_FRAMES(animation)[i].points[j].x - low.x;
						vec2.y = ANIM_FRAMES(animation)[i].points[j].y - low.y;
						vec2.z = ANIM_FRAMES(animation)[i].points[j].z - low.z;
						ANIM_FRAMES(animation)[i].wpoints[j].x = (char) ((double) (vec2.x * 255.0f) / vec.x);
						ANIM_FRAMES(animation)[i].wpoints[j].y = (char) ((double) (vec2.y * 255.0f) / vec.y);
						ANIM_FRAMES(animation)[i].wpoints[j].z = (char) ((double) (vec2.z * 255.0f) / vec.z);
					}
					m_FreeTracked(ANIM_FRAMES(animation)[i].points);
					ANIM_FRAMES(animation)[i].points = 0;
				}
			}
		}
		CloseVfsStream(stream);
	}
	return (char*) animation;
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif
