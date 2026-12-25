/* clang-format off */
#define d3_AttachCachedModelParts d3_AttachCachedModelParts_in_header
#define d3_LoadAnimStream d3_LoadAnimStream_in_header
#include "Develop/Units/d3/d3_object_animation.h"

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include "Develop/DieGildeAddOn/game/client_input.h"
#endif
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include <math.h>
#include "Develop/Units/d3/client_scene_resources.h"
#include <stdio.h>
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/d3/d3_animation.h"
#include "Develop/Units/Error/error_message.h"
#undef d3_AttachCachedModelParts
#undef d3_LoadAnimStream
/* clang-format on */

#if defined(REBREW_GOLD)
/* Offset of the link to the next model */
#define MODEL_NEXT 0x1fc
#endif

#if !defined(REBREW_GOLD)
/* Offset of the link to the next model */
#define MODEL_NEXT 0x1f8
#endif

#if defined(REBREW_GOLD)
#define MODEL_PART_SIZE 0x198
#endif

#if !defined(REBREW_GOLD)
#define MODEL_PART_SIZE 0x4a4
#endif

#if defined(REBREW_GOLD)
#define FINALIZE_MESH d3_RecalculateAndSmoothMesh
#endif

#if !defined(REBREW_GOLD)
#define FINALIZE_MESH d3_FinalizeStockObjectMesh
#endif

#if defined(REBREW_GOLD)
#define NODE_MODEL 0x10
#endif

#if !defined(REBREW_GOLD)
#define NODE_MODEL 0x318
#endif

#if defined(REBREW_GOLD)
#define RELEASE_MODEL d3_ReleaseStockModel
#endif

#if !defined(REBREW_GOLD)
#define RELEASE_MODEL d3_ReleaseAGFMesh
#endif

#if defined(REBREW_GOLD)
/* Offset of the use count of a cached model. */
#define MODEL_USE_COUNT 0x1dc
#endif

#if !defined(REBREW_GOLD)
/* Offset of the use count of a cached model. */
#define MODEL_USE_COUNT 0x1e0
#endif

#if defined(REBREW_GOLD)
#define READ_DWORD vfs_ReadDword
#endif

#if !defined(REBREW_GOLD)
#define READ_DWORD vfs_ReadDwordTL
#endif

typedef struct VFS_DIR VFS_DIR;

#if defined(REBREW_GOLD)
typedef struct D3_PART_VERTEX D3_PART_VERTEX;

/* SIZE 0x38 */
typedef struct {
	char p0[0x18];
	int vertex_index[3];
	int texture_id;
	int texture_slot;
	char p2c[0x0c];
} D3_MODEL_FACE;

/* SIZE 0x18 */
typedef struct {
	char p0[0x18];
} D3_MODEL_VERTEX;

typedef struct {
	char name[0x40];
	D3_MODEL_VERTEX* vertices;
	int vertex_count;
	D3_MODEL_FACE* faces;
	int face_count;
	char p50[0x18c];
	int refs;
	int count;
	char p1e4[0x20];
	char (*texture_names)[0x40];
} Mesh;

/* SIZE 0x50 */
struct D3_PART_VERTEX {
	char p0[0x40];
	int diffuse;
	int specular;
	D3_MODEL_VERTEX* source;
	unsigned char flags;
	unsigned char translucent;
	char p4e[2];
};

/* SIZE 0x28 */
typedef struct {
	D3_PART_VERTEX* vertices[3];
	char pc[4];
	D3_MODEL_FACE* source;
	SCENE_RESOURCE* texture;
	int x18;
	int x1c;
	int x20;
	char x24;
	char p25;
	unsigned char hidden : 1;
	unsigned char unused : 2;
	unsigned char translucent : 1;
	unsigned char rest : 4;
	char p27;
} D3_PART_FACE;

/* SIZE 0x198 */
typedef struct {
	D3_PART_VERTEX* vertices;
	D3_PART_FACE* faces;
	int vertex_count;
	int face_count;
	Mesh* mesh;
	SCENE_RESOURCE** cur;
	char p18[0x17c];
	char b194;
	char b195;
	char p196[2];
} Obj;

typedef struct {
	char p0[0xf4];
	Obj subs[3];
	Obj obj;
	char p754[0x218];
	unsigned char count;
} Set;

typedef struct {
	char p0[0x1cc];
	void* cur;
	char p1d0[0x1c];
	Set* set;
	char p1f0[0x24];
	int x214;
} Ent;

#endif

#if !defined(REBREW_GOLD)
/* SIZE 0x288 */
typedef struct {
	char name[0x44];
	int x44;
	char p48[4];
	int x4c;
	char p50[0x190];
	int refs;
	int count;
	char p1e8[0x9c];
	int* tex;
} Mesh;

/* SIZE 0x4a4 */
typedef struct {
	char p0[0x310];
	int x310;
	int x314;
	Mesh* mesh;
	int* cur;
	char p320[0x180];
	char b4a0;
	char b4a1;
} Obj;

/* SIZE 0x4a4 */
typedef struct {
	char p0[0xf4];
	char xf4[0x310];
	int x404;
	int x408;
	void* x40c;
	char p410[0x94];
} Sub;

/* SIZE 0x163d */
typedef struct {
	Sub subs[3];
	char pdec[0xf4];
	Obj obj;
	char p1384[0x2b8];
	unsigned char count;
} Set;

/* SIZE 0x1f0 */
typedef struct {
	char p0[0x1cc];
	void* cur;
	char p1d0[0x1c];
	Set* set;
} Ent;

#endif
typedef struct {
	char b[MODEL_PART_SIZE];
} D3_MODEL_PART;

typedef struct {
	char pad000[0xf4];
	D3_MODEL_PART parts[3];
	D3_MODEL_PART extra;
} D3_MODEL_MESH;

#if !defined(REBREW_GOLD)
struct D3_MESH_COM_IFACE;

/* SIZE 0xc */
struct D3_MESH_COM_VTBL {
	long(__stdcall* QueryInterface)(struct D3_MESH_COM_IFACE*, void*, void**);
	unsigned long(__stdcall* AddRef)(struct D3_MESH_COM_IFACE*);
	unsigned long(__stdcall* Release)(struct D3_MESH_COM_IFACE*);
};

/* SIZE 0x4 */
struct D3_MESH_COM_IFACE {
	struct D3_MESH_COM_VTBL* vtbl;
};

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* SIZE 0xc */
typedef struct Vec3 {
	float x;
	float y;
	float z;
} Vec3;

/* SIZE 0x18 */
typedef struct Vert {
	Vec3 pos;
	Vec3 n;
} Vert;

/* SIZE 0x38 */
typedef struct Face {
	int pad[6];
	int idx[3];
	int pad2[2];
	Vec3 n;
} Face;

#endif
typedef struct Vert_d3_RecalculateObjectBounds {
	float px;
	float py;
	float pz;
	float nx;
	float ny;
	float nz;
} Vert_d3_RecalculateObjectBounds;

/* Mesh view used by the bounding-box pass; native offsets proven. */
typedef struct MeshBox {
	char pad0[0x40];
	Vert_d3_RecalculateObjectBounds* verts;
	int vert_count;
	char* faces;
	int face_count;
	char pad50[0x18];
	float center_x;
	float center_y;
	float center_z;
	char pad74[0x160];
	float radius;
	float diagonal;
	float spread;
} MeshBox;

#if !defined(REBREW_GOLD)
/* SIZE 0xc */
typedef struct {
	float x;
	float y;
	float z;
} StockVec3;

/* SIZE 0x10 */
typedef struct {
	float a;
	float b;
	float c;
	float d;
} StockPlane;

/* SIZE 0x18 */
typedef struct {
	StockVec3 pos;
	StockVec3 n;
} StockVertex;

/* SIZE 0x18 */
typedef struct {
	int uv[6];
} StockUv;

/* SIZE 0x38 */
typedef struct {
	StockUv uv;
	int idx[3];
	int mat;
	int tex;
	StockVec3 n;
} StockFace;

/* SIZE 0x70 */
typedef struct {
	char pad0[0x54];
	unsigned char flags;
	char pad55[0x1b];
} StockMaterial;

/* SIZE 0x2a4 */
typedef struct {
	char pad0[0x40];
	StockVertex* verts;
	int nverts;
	StockFace* faces;
	int nfaces;
	char pad50[0x1e4 - 0x50];
	int ntex;
	char pad1e8[0x204 - 0x1e8];
	StockVec3 box[8];
	int f264;
	int f268;
	StockPlane plane;
	char pad27c[8];
	StockMaterial** texmat;
	int* facemat;
	StockUv* uvs;
	char pad290[0x2a1 - 0x290];
	unsigned char flags;
	char pad2a2[2];
} StockObjectData;

typedef struct {
	float u;
	float v;
} D3_UV_PAIR;

/* SIZE 0x38 */
typedef struct {
	D3_UV_PAIR uv[3];
	int idx[3];
	int mat;
	int tex;
	int n[3];
} D3_MESH_FACE;

typedef struct {
	char pad0[0x40];
	void* verts;
	int nverts;
	D3_MESH_FACE* faces;
	int nfaces;
	char pad50[0x240];
	int total;
	D3_UV_PAIR* uvs;
	unsigned short* indices;
	int* vrepeat;
} D3_MESH_OBJ;

typedef unsigned short u16;

typedef unsigned char u8;

typedef long(__stdcall* LockFn)(void*, int, void*);

typedef long(__stdcall* UnlockFn)(void*);

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	char b[0x40];
} TXS_TILE_NAME;

#endif
/* Material record, SIZE 0xe0. */
typedef struct BGF_TEX {
	char primary_name[0x40];
	char fallback_name[0x40];
	char preferred_name[0x40];
	unsigned char tint_mode;
	unsigned char tint_alpha;
	unsigned char full_resolution_flags;
	unsigned char load_flag_bit_6_source;
	unsigned char f_0c4;
	unsigned char load_flag_bit_1_source;
	unsigned char load_flag_bits_2_to_5_source;
	unsigned char color_byte;
	unsigned char control_high_source;
	unsigned char control_low_source;
	char unbekannt_0ca[2];
	float u_scale;
	float v_scale;
	float u_offset;
	float v_offset;
	float uv_rotation;
} BGF_TEX;

/* Polygon record, SIZE 0x38. */
typedef struct BGF_POL {
	float uv[3][2];
	int ecken[3];
	int texture_bank_index;
	int material;
	char unbekannt_02c[0x0c];
} BGF_POL;

/* Point record, SIZE 0x18. */
typedef struct BGF_POI {
	float pos[3];
	char unbekannt_00c[0x0c];
} BGF_POI;

/* Named part record, SIZE 0x58. */
typedef struct BGF_TEIL {
	char name[0x40];
	int wert[6];
} BGF_TEIL;

/* Chunk description filled by d3_LoadFlInfoChunks, SIZE 0x198. */
typedef struct BGF_HEADER {
	unsigned char typ;
	unsigned char flags;
	char unbekannt_002[0x0a];
	int anzahl_tex;
	BGF_TEX* tex;
	char unbekannt_014[0x08];
	int anzahl_pol;
	BGF_POL* pol;
	char unbekannt_024[0x08];
	int anzahl_poi;
	BGF_POI* poi;
	int anzahl_teil;
	BGF_TEIL teil[4];
} BGF_HEADER;

/* Object built by this loader, SIZE 0x2a4 (Gold 0x20c). */
typedef struct BGF_OBJ {
	char name[0x40];
	BGF_POI* punkte;
	int anzahl_punkte;
	BGF_POL* polys;
	int anzahl_polys;
	char unbekannt_050[0x24];
	BGF_TEIL teile[4];
#ifdef REBREW_GOLD
	char unbekannt_1d4[0x0c];
	int anzahl_texnamen;
	int tex_stride;
	char unbekannt_1e8[0x1c];
	char (*texnamen)[0x40];
	char unbekannt_208[4];
#else
	char unbekannt_1d4[0x10];
	int anzahl_texnamen;
	int tex_stride;
	char unbekannt_1ec[0x14];
	char (*texnamen)[0x40];
	char unbekannt_204[0x9d];
	unsigned char flag_1 : 1;
	unsigned char recalculated : 1;
	char unbekannt_2a2[2];
#endif
} BGF_OBJ;

/* One slot of d3_TextureBank. */
typedef struct BGF_BANK_ENTRY {
#ifdef REBREW_GOLD
	char bytes[0x80];
#else
	char bytes[0x70];
#endif
} BGF_BANK_ENTRY;

typedef struct BGF_TEXTURE_STYLE {
	unsigned char alpha;
	unsigned char color;
	unsigned char tint_is_2 : 1;
	unsigned char force_full_resolution : 1;
	unsigned char rest : 6;
	unsigned char unbekannt_3;
} BGF_TEXTURE_STYLE;

/* SIZE 0x10 */
typedef struct BGF_VEC {
	float x;
	float y;
	float z;
	float w;
} BGF_VEC;

#if defined(REBREW_GOLD)
/* Callbacks, list links and texture set of a cached model. */
typedef struct CACHED_MODEL {
	char pad0[0x1e8];
	void* release;
	void* transform_normals;
	void* blend_vertices;
	void* compute_bounds;
	void* get_radius;
	struct CACHED_MODEL* prev;
	struct CACHED_MODEL* next;
	int texture_set;
} CACHED_MODEL;

#endif

#if !defined(REBREW_GOLD)
/* Callbacks, list links and texture set of a cached model. */
typedef struct CACHED_MODEL {
	char pad0[0x1ec];
	void* release;
	void* compute_bounds;
	void* get_radius;
	struct CACHED_MODEL* prev;
	struct CACHED_MODEL* next;
	int texture_set;
} CACHED_MODEL;

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
typedef struct {
	int res_x;             /* 0x00 */
	int res_y;             /* 0x04 */
	int res_depth;         /* 0x08 */
	int use_triple;        /* 0x0c */
	int windowed;          /* 0x10 */
	int max_polys;         /* 0x14 */
	int max_textures;      /* 0x18 */
	int max_mipmaps;       /* 0x1c */
	int z_buffer_depth;    /* 0x20 */
	int static_tex_fourcc; /* 0x24 */
	int pad28;             /* 0x28 */
	int floortex_divider;  /* 0x2c */
	int pad30[3];          /* 0x30 */
	float window_width;    /* 0x3c */
	float window_height;   /* 0x40 */
	float window_x_offset; /* 0x44 */
	float window_y_offset; /* 0x48 */
	float window_near_z;   /* 0x4c */
	float window_far_z;    /* 0x50 */
	float viewdistance;    /* 0x54 */
} D3dRegCfg_44c940;

#endif

struct VFS_DIR* vfs_FindPathNode(char* path, struct VFS_DIR* root);
int vfs_ResolvePath(char*, int, int, char*);

#if defined(REBREW_GOLD)
void d3_AddRefTexture(void* texture, char all);
void d3_AllocObjectGeometry(int part);
#endif
void* d3_SelectObjectLod(Ent*);

#if !defined(REBREW_GOLD)
void d3_AddRefTexture(int, int);
#endif
void d3_AddObjectDrawData(char* o);
void d3_AttachModelPart();

#if !defined(REBREW_GOLD)
extern unsigned long d3_LastReleaseRefCount;
StockPlane* __stdcall D3DXPlaneFromPoints(StockPlane* out, StockVec3* a, StockVec3* b, StockVec3* c);
StockPlane* __stdcall D3DXPlaneNormalize(StockPlane* out, StockPlane* in);
long __stdcall D3DXCreateMeshFVF(int a, int b, int c, int d, int e, int* f);
long __stdcall D3DXWeldVertices(void* mesh, void* eps, int* adj_in, int* adj_out, int* face_remap, void** vert_remap);
extern void* d3_Direct3DDevice8;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void vfs_WriteInt(void* s, int v);
void vfs_WriteCString(void* s, TXS_TILE_NAME* t);
#endif

#if !defined(REBREW_GOLD)
int vfs_ReadDwordTL(void*, void*);
#endif
void d3_LoadFlInfoChunks(void*, void*);
BGF_OBJ* d3_LoadFastChunk(char* name, char* objectName, char* nametab, int namestep, int namecount);

#if !defined(REBREW_GOLD)
void* d3_LoadOrReuseTexture(char* name, BGF_TEXTURE_STYLE style, unsigned char flags, unsigned char control);
#endif
char* d3_LoadAGF();
void d3_ComputeNodeBoundsBox(void);

#if defined(REBREW_GOLD)
void d3_TransformMeshNormalsToView(char* object, char* mesh);
#endif
void d3_FreeObjectAnimation(void*);
int d3_StepAnimFrame(D3_ANIMATION_OPTIONS, int, int, int, int);
extern char g_1052a40[];
extern char* g_1052ba4;

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern char str_empty[];
void io_WriteRegistryDword(int, char*, int);
void io_WriteRegistryFloat(int, char*, int);
int io_ReadRegistryString(int h, const char* name, char* out);
int io_TryReadRegistryFloat(int h, const char* name, float* out);
#endif

#if !defined(REBREW_GOLD)
void d3_RecalculateObjectBounds(void* mArg);
void d3_GenerateVertexExpandedMesh(void* meshArg);
int d3_BuildStockObjectMesh(D3_MESH* o);
void d3_ReleaseModelIfUsed(char* p);
char* d3_LoadAnimStream(char* name, char* a, int b);
#endif

unsigned int d3_ModelDetailMode = 2;
char d3_AnimationBaseDir[256] = "animations/";
char d3_ResolvedAssetPath[256] = {0};
int d3_ObjectBasePathDir;

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0044c510 */
void d3_SetAnimDir(int a)
{
	*(void**) &d3_ObjectBasePathDir = vfs_FindPathNode((char*) a, vfs_RootDir);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00440180 */
void d3_SetObjectBasePath(int path)
{
	d3_ObjectBasePathDir = (int) vfs_FindPathNode((char*) path, vfs_RootDir);
}

#endif
/* ADDRESS: GOLDDETL 0x004401a0 */
/* ADDRESS: GOLDDE 0x0044c530 */
void d3_AppendVfsAssetPath(char* a, char* b)
{
	char buf[0x100];

	strcpy(buf, "*");
	strcat(buf, a);
	strcat(buf, b);
	vfs_ResolvePath(buf, d3_ObjectBasePathDir, (int) ((VFS_DIR*) vfs_RootDir), d3_ResolvedAssetPath);
}

/* ADDRESS: GOLDTL 0x00449b60 */
/* ADDRESS: GOLDDETL 0x00440240 */
/* ADDRESS: GOLD 0x0044c5d0 */
/* ADDRESS: GOLDDE 0x0044c5d0 */
char* d3_FindCachedModel(const char* name)
{
	char* p;

	for (p = d3_ModelListHead; p != d3_ModelListSentinel; p = *(char**) (p + MODEL_NEXT)) {
		if (strnicmp(name, p, 0x3f) == 0) {
			return p;
		}
	}
	return 0;
}

#if !defined(REBREW_GOLD)
/*
 * TODO: replace this inline-asm copy with proper C once a spelling is
 * found; recorded C copy probes did not emit the prelude
 * (archived docs/codegen-walls.md section 6b).
 */
__inline static void copy0(void* dst, void* src, int size)
{
	void* d;
	void* s;
	int n;

	n = size;
	s = src;
	d = dst;
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (d);
		const char* copy_src_ = (const char*) (s);
		int copy_len_ = (int) (n);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination boundary,
	 * then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves the ebx, esi
	 * and edi it sees used. Asm because the original likely used an inline asm copy macro, and no
	 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, d           ; edi = destination
		mov esi, s           ; esi = source
		mov ebx, n           ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044c610 */
/* ADDRESS: GOLDDE 0x0044c610 */
void d3_AttachModelPart(Ent* e, Obj* o, int id)
{
	char buf[0x100];
	Mesh* m;
	D3_PART_FACE* face;
	SCENE_RESOURCE* texture;
	unsigned char color[4];
	int i;
	int j;
	int k;

	m = (Mesh*) d3_FindCachedModel((char*) id);
	if (m == 0) {
		return;
	}
	o->vertex_count = m->vertex_count;
	o->face_count = m->face_count;
	o->mesh = m;
	o->b194 = 0;
	d3_AllocObjectGeometry((int) o);
	*(int*) color = -1;
	if (o->vertex_count > 0) {
		for (i = 0; i < o->vertex_count + 8; i++) {
			o->vertices[i].source = &m->vertices[i];
			o->vertices[i].flags = 0;
			o->vertices[i].diffuse = -1;
			o->vertices[i].specular = -1;
		}
	}
	face = o->faces;
	for (i = 0; i < o->face_count; i++, face++) {
		face->hidden = 0;
		face->x20 = 0;
		face->x1c = 0;
		face->x18 = 0;
		face->source = &m->faces[i];
		for (k = 0; k < 3; k++) {
			face->vertices[k] = &o->vertices[face->source->vertex_index[k]];
			face->vertices[k]->flags |= 0x80;
		}
		face->x24 = 0;
		if (face->source->texture_id >= 0) {
			texture = face->texture = &d3_TextureBank[face->source->texture_id];
			if (texture->alpha < 0xff || (texture->color_flags & 3)) {
				color[3] = texture->alpha;
				if (texture->color_flags & 1) {
					color[0] = texture->alpha;
					color[1] = texture->alpha;
					color[2] = texture->alpha;
				}
				else {
					color[0] = 0xff;
					color[1] = 0xff;
					color[2] = 0xff;
				}
				for (j = 0; j < 3; j++) {
					face->vertices[j]->diffuse = *(int*) color;
					face->vertices[j]->specular = *(int*) color;
				}
			}
			face->translucent = texture->flags;
			for (k = 0; k < 3; k++) {
				face->vertices[k]->translucent = texture->flags & 1;
			}
		}
		else {
			face->texture = 0;
		}
	}
	o->b195 = 0;
	o->cur = m_alloc(m->count * 4, "d3_io:CurTexSet");
	for (i = 0; i < m->count; i++) {
		for (k = 0; k < o->face_count; k++) {
			if (o->faces[k].source != 0 && o->faces[k].source->texture_slot == i) {
				if (o->faces[k].texture != 0) {
					o->cur[i] = o->faces[k].texture;
					d3_AddRefTexture(o->cur[i], 1);
				}
				else {
					sprintf(buf, "stock object %s, texture %s not found", m->name, m->texture_names[i]);
				}
				break;
			}
		}
	}
	for (i = 0; i < m->count; i++) {
		if (o->cur[i] == 0) {
			strcpy(buf, "Error attaching Stock-Object \"");
			strcat(buf, m->name);
			strcat(buf, "\": Not all Textures used/found!");
			break;
		}
	}
	if (o != &e->set->obj) {
		e->set->count++;
		e->x214 = 4;
		if (e->cur == 0) {
			e->cur = d3_SelectObjectLod(e);
			if (e->cur == 0) {
				for (i = 0; e->cur == 0 && i < 3; i++) {
					if (e->set->subs[i].face_count > 0 && e->set->subs[i].vertex_count > 0 &&
						e->set->subs[i].mesh != 0) {
						e->cur = &e->set->subs[i];
					}
				}
			}
		}
	}
	m->refs++;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x00449ba0 */
/* ADDRESS: GOLDDETL 0x00440280 */
void d3_AttachModelPart(Ent* e, Obj* o, int id)
{
	char buf[0x100];
	Mesh* m;
	int i;

	m = d3_FindCachedModel(id);
	if (m == 0) {
		return;
	}
	o->x310 = m->x44;
	o->x314 = m->x4c;
	o->mesh = m;
	o->b4a0 = 0;
	o->b4a1 = 0;
	o->cur = m_alloc(m->count * 8, "d3_io:CurTexSet");
	for (i = 0; i < m->count; i++) {
		o->cur[i] = m->tex[i];
		if (o->cur[i] != 0) {
			d3_AddRefTexture(o->cur[i], 1);
		}
	}
	copy0(o->cur + m->count, o->cur, m->count * 4);
	for (i = 0; i < m->count; i++) {
		if (o->cur[i] == 0) {
			strcpy(buf, "Error attaching Stock-Object \"");
			strcat(buf, m->name);
			strcat(buf, "\": Not all Textures used/found!");
			break;
		}
	}
	if (o != &e->set->obj) {
		e->set->count++;
		if (e->cur == 0) {
			e->cur = d3_SelectObjectLod(e);
			if (e->cur == 0) {
				for (i = 0; e->cur == 0 && i < 3; i++) {
					if (e->set->subs[i].x408 > 0 && e->set->subs[i].x404 > 0 && e->set->subs[i].x40c != 0) {
						e->cur = e->set->subs[i].xf4;
					}
				}
			}
		}
	}
	m->refs++;
}

#endif
/* ADDRESS: GOLDTL 0x00449db0 */
/* ADDRESS: GOLDDETL 0x00440490 */
/* ADDRESS: GOLDDE 0x0044c9d0 */
char d3_FormatModelVariantName(char* baseName, int altName, int mode, char* key, char* val)
{
	int i;

	if (mode < 0) {
		if ((*(unsigned char*) &d3_ModelDetailMode & 0x80) != 0) {
			strcpy(key, baseName);
			strcat(key, "_s");
			if (altName != 0 && val != 0) {
				strcpy(val, (char*) altName);
				strcat(val, "_s");
			}
			return 1;
		}
		return 0;
	}
	if (mode == 0) {
		if ((d3_ModelDetailMode & 0x7f) == 2) {
			i = 2;
			do {
				if (i > 0) {
					sprintf(key, "%s_%i", baseName, i - 1);
					if (altName != 0 && val != 0) {
						sprintf(val, "%s_%i", (char*) altName, i - 1);
					}
				}
				else {
					strcpy(key, baseName);
					if (altName != 0 && val != 0) {
						strcpy(val, (char*) altName);
					}
				}
				if (((int (*)(char*, char*)) d3_AppendVfsAssetPath)(key, ".bgf")) {
					return 1;
				}
			} while (--i >= 0);
			return 0;
		}
		strcpy(key, baseName);
		if (altName != 0 && val != 0) {
			strcpy(val, (char*) altName);
		}
	}
	else {
		if ((d3_ModelDetailMode & 0x7f) == 2) {
			i = 2 - mode;
		}
		else {
			i = mode;
		}
		sprintf(key, "%s_%i", baseName, i - 1);
		if (altName != 0 && val != 0) {
			sprintf(val, "%s_%i", (char*) altName, i - 1);
		}
	}
	return 1;
}

/* ADDRESS: GOLDTL 0x00449f90 */
/* ADDRESS: GOLDDETL 0x00440670 */
/* ADDRESS: GOLD 0x0044cbb0 */
/* ADDRESS: GOLDDE 0x0044cbb0 */
void d3_AttachCachedModelParts(char* o, void* part, char* name)
{
	int i;
	int n;
	char buf[0x100];

	if (part != 0) {
		if (d3_FindCachedModel(name) == 0) {
			return;
		}
		if (*(D3_MODEL_MESH**) (o + 0x1ec) == 0) {
			d3_AddObjectDrawData(o);
		}
		d3_AttachModelPart(o, part, name);
		return;
	}
	d3_FormatModelVariantName(name, 0, 0, buf, 0);
	if (d3_FindCachedModel(buf) == 0) {
		return;
	}
	if (*(D3_MODEL_MESH**) (o + 0x1ec) == 0) {
		d3_AddObjectDrawData(o);
	}
	d3_AttachModelPart(o, &(*(D3_MODEL_MESH**) (o + 0x1ec))->parts[0], buf);
	if (d3_FormatModelVariantName(name, 0, -1, buf, 0) && d3_FindCachedModel(buf) != 0) {
		d3_AttachModelPart(o, &(*(D3_MODEL_MESH**) (o + 0x1ec))->extra, buf);
	}
	if ((d3_ModelDetailMode & 0x7f) == 1) {
		n = 1;
		for (i = 1; i < 3; i++) {
			if (n >= 3) {
				break;
			}
			if (d3_FormatModelVariantName(name, 0, i, buf, 0) && d3_FindCachedModel(buf) != 0) {
				d3_AttachModelPart(o, &(*(D3_MODEL_MESH**) (o + 0x1ec))->parts[n], buf);
				n++;
			}
		}
	}
}

#if defined(REBREW_GOLD)
/* Inferred name; native reference count owns the stock geometry and textures. */
/* ADDRESS: GOLD 0x0044cd40 */
/* ADDRESS: GOLDDE 0x0044cd40 */
void d3_ReleaseStockModel(char* model)
{
	unsigned char* released;
	int maximum;
	int i;
	int index;

	if (--*(int*) (model + 0x1dc) > 0) {
		return;
	}
	*(char**) (*(char**) (model + 0x1fc) + 0x200) = *(char**) (model + 0x200);
	*(char**) (*(char**) (model + 0x200) + 0x1fc) = *(char**) (model + 0x1fc);
	maximum = -1;
	for (i = 0; i < *(int*) (model + 0x4c); i++) {
		index = *(int*) (*(char**) (model + 0x48) + i * 0x38 + 0x24);
		if (index > maximum) {
			maximum = index;
		}
	}
	released = m_alloc(maximum + 1, "d3_io_t:DeleteStockObject");
	for (i = 0; i < *(int*) (model + 0x4c); i++) {
		index = *(int*) (*(char**) (model + 0x48) + i * 0x38 + 0x24);
		if (index != -1 && released[index] == 0) {
			d3_ReleaseTexture(&d3_TextureBank[index]);
			index = *(int*) (*(char**) (model + 0x48) + i * 0x38 + 0x24);
			released[index] = 1;
		}
	}
	m_FreeTracked(released);
	m_FreeTracked(*(void**) (model + 0x40));
	*(void**) (model + 0x40) = 0;
	m_FreeTracked(*(void**) (model + 0x48));
	*(void**) (model + 0x48) = 0;
	m_FreeTracked(*(void**) (model + 0x204));
	*(void**) (model + 0x204) = 0;
	m_FreeTracked(model);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0044a120 */
/* ADDRESS: GOLDDETL 0x00440800 */
void d3_ReleaseAGFMesh(char* e)
{
	char* p;
	int i;

	if (--*(int*) (e + 0x1e0) > 0) {
		return;
	}
	*(int*) (*(int*) (e + 0x1f8) + 0x1fc) = *(int*) (e + 0x1fc);
	*(int*) (*(int*) (e + 0x1fc) + 0x1f8) = *(int*) (e + 0x1f8);
	i = 0;
	if (*(int*) (e + 0x1e4) > 0) {
		do {
			p = ((char**) ((D3_MESH*) e)->textures)[i];
			if (p != 0) {
				d3_ReleaseTexture(p);
			}
			i++;
		} while (i < *(int*) (e + 0x1e4));
	}
	m_FreeTracked(*(void**) (e + 0x200));
	*(int*) (e + 0x200) = 0;
	m_FreeTracked(((D3_MESH*) e)->textures);
	((D3_MESH*) e)->textures = 0;
	p = ((D3_MESH*) e)->originalMesh;
	if (p != 0) {
		d3_LastReleaseRefCount = (*(struct D3_MESH_COM_IFACE**) &p)->vtbl->Release((struct D3_MESH_COM_IFACE*) p);
		((D3_MESH*) e)->originalMesh = 0;
	}
	m_FreeTracked(*(void**) (e + 0x27c));
	*(int*) (e + 0x27c) = 0;
	m_FreeTracked(*(void**) (e + 0x280));
	*(int*) (e + 0x280) = 0;
	m_FreeTracked(((D3_MESH*) e)->faceTextureIndices);
	((D3_MESH*) e)->faceTextureIndices = 0;
	m_FreeTracked(((D3_MESH*) e)->faceCornerUVs);
	((D3_MESH*) e)->faceCornerUVs = 0;
	if ((*(unsigned char*) (e + 0x2a1) & 2) != 0) {
		p = ((D3_MESH*) e)->blendedMesh;
		if (p != 0) {
			d3_LastReleaseRefCount = (*(struct D3_MESH_COM_IFACE**) &p)->vtbl->Release((struct D3_MESH_COM_IFACE*) p);
			((D3_MESH*) e)->blendedMesh = 0;
		}
		m_FreeTracked(((D3_MESH*) e)->vertexIdPairs);
		((D3_MESH*) e)->vertexIdPairs = 0;
		m_FreeTracked(((D3_MESH*) e)->meshVertexData);
		((D3_MESH*) e)->meshVertexData = 0;
		m_FreeTracked(((D3_MESH*) e)->cellVertexCounts);
		((D3_MESH*) e)->cellVertexCounts = 0;
	}
	m_FreeTracked(e);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void d3_RecalculateMeshNormals(char* m)
{
	float n[4];
	Face* f;
	Vert* v;
	int i;
	int j;

	f = *(Face**) (m + 0x48);
	for (i = 0; i < *(int*) (m + 0x4c); i++) {
		d3_CalculateTriangleNormal(
			&(*(Vert**) (m + 0x40))[f[i].idx[0]],
			&(*(Vert**) (m + 0x40))[f[i].idx[1]],
			&(*(Vert**) (m + 0x40))[f[i].idx[2]],
			&f[i].n
		);
	}
	v = *(Vert**) (m + 0x40);
	for (j = 0; j < *(int*) (m + 0x44); j++) {
		f = *(Face**) (m + 0x48);
		n[0] = 0.0f;
		n[1] = 0.0f;
		n[2] = 0.0f;
		for (i = 0; i < *(int*) (m + 0x4c); i++) {
			if (f[i].idx[0] == j || f[i].idx[1] == j || f[i].idx[2] == j) {
				n[0] += f[i].n.x;
				n[1] += f[i].n.y;
				n[2] += f[i].n.z;
			}
		}
		d3_NormalizeVector((Vec3*) n);
		v[j].n.x = n[0];
		v[j].n.y = n[1];
		v[j].n.z = n[2];
	}
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044ce40 */
/* ADDRESS: GOLDDE 0x0044ce40 */
void d3_RecalculateObjectBounds(void* mArg)
{
	MeshBox* m = (MeshBox*) mArg;
	Vert_d3_RecalculateObjectBounds* v;
	int i;
	int n;
	float r;
	float d;
	float min_v[4];
	float max_v[4];

	r = 0.0f;
	n = m->vert_count;
	if (n > 0) {
		v = m->verts;
		for (i = n; i > 0; i--) {
			d = sqrt(v->pz * v->pz + v->px * v->px + v->py * v->py);
			if (d > r) {
				r = d;
			}
			v++;
		}
	}
	m->diagonal = r;
	m->radius = r;
	m->center_x = 0.0f;
	m->center_y = 0.0f;
	m->center_z = 0.0f;
	if (n <= 0) {
		return;
	}
	max_v[0] = -1e10f;
	max_v[1] = -1e10f;
	max_v[2] = -1e10f;
	min_v[0] = 1e10f;
	min_v[1] = 1e10f;
	min_v[2] = 1e10f;
	v = m->verts;
	for (i = n; i > 0; i--) {
		if (!(min_v[0] < v->px)) {
			min_v[0] = v->px;
		}
		if (!(v->py > min_v[1])) {
			min_v[1] = (i, v->py);
		}
		if (!(v->pz > min_v[2])) {
			min_v[2] = (i, v->pz);
		}
		if (!(max_v[0] > v->px)) {
			max_v[0] = v->px;
		}
		if (!(v->py < max_v[1])) {
			max_v[1] = (i, v->py);
		}
		if (!(max_v[2] > (i, v->pz))) {
			max_v[2] = v->pz;
		}
		v++;
	}
	m->verts[n].px = min_v[0];
	m->verts[m->vert_count].py = min_v[1];
	m->verts[m->vert_count].pz = min_v[2];
	m->verts[m->vert_count + 1].px = max_v[0];
	m->verts[m->vert_count + 1].py = min_v[1];
	m->verts[m->vert_count + 1].pz = min_v[2];
	m->verts[m->vert_count + 2].px = min_v[0];
	m->verts[m->vert_count + 2].py = max_v[1];
	m->verts[m->vert_count + 2].pz = min_v[2];
	m->verts[m->vert_count + 3].px = max_v[0];
	m->verts[m->vert_count + 3].py = max_v[1];
	m->verts[m->vert_count + 3].pz = min_v[2];
	m->verts[m->vert_count + 4].px = min_v[0];
	m->verts[m->vert_count + 4].py = min_v[1];
	m->verts[m->vert_count + 4].pz = max_v[2];
	m->verts[m->vert_count + 5].px = max_v[0];
	m->verts[m->vert_count + 5].py = min_v[1];
	m->verts[m->vert_count + 5].pz = max_v[2];
	m->verts[m->vert_count + 6].px = min_v[0];
	m->verts[m->vert_count + 6].py = max_v[1];
	m->verts[m->vert_count + 6].pz = max_v[2];
	m->verts[m->vert_count + 7].px = max_v[0];
	m->verts[m->vert_count + 7].py = max_v[1];
	m->verts[m->vert_count + 7].pz = max_v[2];
	max_v[0] -= min_v[0];
	max_v[1] -= min_v[1];
	max_v[2] -= min_v[2];
	m->diagonal = max_v[2] = sqrt(max_v[2] * max_v[2] + max_v[1] * max_v[1] + max_v[0] * max_v[0]);
	min_v[0] = 0.0f;
	min_v[1] = 0.0f;
	min_v[2] = 0.0f;
	v = &m->verts[m->vert_count];
	for (i = 8; i > 0; i--) {
		min_v[0] += v->px;
		min_v[1] += v->py;
		min_v[2] += v->pz;
		v++;
	}
	m->center_x = min_v[0] * 0.125f;
	m->center_y = min_v[1] * 0.125f;
	m->center_z = min_v[2] * 0.125f;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0044a390 */
/* ADDRESS: GOLDDETL 0x00440970 */
void d3_RecalculateObjectBounds(void* mArg)
{
	MeshBox* m = (MeshBox*) mArg;
	Vert_d3_RecalculateObjectBounds* v;
	int i;
	int n;
	float r;
	float d;
	float cx;
	float cy;
	float cz;
	float min_v[4];
	float max_v[4];
	float dx;
	float dy;
	float dz;

	n = m->vert_count;
	r = 0.0f;
	for (i = 0; i < n; i++) {
		v = &m->verts[i];
		d = v->px * v->px + v->py * v->py + v->pz * v->pz;
		if (d > r) {
			r = d;
		}
	}
	m->center_x = 0.0f;
	m->center_y = 0.0f;
	m->center_z = 0.0f;
	m->radius = m->diagonal = sqrt(d); /* Native reloads the last squared distance. */
	if (0 < n) {
		max_v[0] = -1e10f;
		max_v[1] = -1e10f;
		max_v[2] = -1e10f;
		min_v[0] = 1e10f;
		min_v[1] = 1e10f;
		min_v[2] = 1e10f;
		v = m->verts;
		for (i = n; i > 0; i--) {
			if (!(min_v[0] < v->px)) {
				min_v[0] = v->px;
			}
			if (!(v->py > min_v[1])) {
				min_v[1] = (i, v->py);
			}
			if (!(v->pz > min_v[2])) {
				min_v[2] = (i, v->pz);
			}
			if (!(max_v[0] > v->px)) {
				max_v[0] = v->px;
			}
			if (!(v->py < max_v[1])) {
				max_v[1] = (i, v->py);
			}
			if (!(max_v[2] > (i, v->pz))) {
				max_v[2] = v->pz;
			}
			v++;
		}
		m->verts[n].px = min_v[0];
		m->verts[m->vert_count].py = min_v[1];
		m->verts[m->vert_count].pz = min_v[2];
		m->verts[m->vert_count + 1].px = max_v[0];
		m->verts[m->vert_count + 1].py = min_v[1];
		m->verts[m->vert_count + 1].pz = min_v[2];
		m->verts[m->vert_count + 2].px = min_v[0];
		m->verts[m->vert_count + 2].py = max_v[1];
		m->verts[m->vert_count + 2].pz = min_v[2];
		m->verts[m->vert_count + 3].px = max_v[0];
		m->verts[m->vert_count + 3].py = max_v[1];
		m->verts[m->vert_count + 3].pz = min_v[2];
		m->verts[m->vert_count + 4].px = min_v[0];
		m->verts[m->vert_count + 4].py = min_v[1];
		m->verts[m->vert_count + 4].pz = max_v[2];
		m->verts[m->vert_count + 5].px = max_v[0];
		m->verts[m->vert_count + 5].py = min_v[1];
		m->verts[m->vert_count + 5].pz = max_v[2];
		m->verts[m->vert_count + 6].px = min_v[0];
		m->verts[m->vert_count + 6].py = max_v[1];
		m->verts[m->vert_count + 6].pz = max_v[2];
		m->verts[m->vert_count + 7].px = max_v[0];
		m->verts[m->vert_count + 7].py = max_v[1];
		m->verts[m->vert_count + 7].pz = max_v[2];
		max_v[0] -= min_v[0];
		max_v[1] -= min_v[1];
		max_v[2] -= min_v[2];
		m->diagonal = max_v[2] = sqrt(max_v[2] * max_v[2] + max_v[1] * max_v[1] + max_v[0] * max_v[0]);
		min_v[0] = 0.0f;
		min_v[1] = 0.0f;
		min_v[2] = 0.0f;
		v = &m->verts[m->vert_count];
		for (i = 8; i > 0; i--) {
			min_v[0] += v->px;
			min_v[1] += v->py;
			min_v[2] += v->pz;
			v++;
		}
		m->center_x = min_v[0] * 0.125f;
		m->center_y = min_v[1] * 0.125f;
		m->center_z = min_v[2] * 0.125f;
	}
	r = 0.0f;
	n = m->vert_count;
	if (n > 0) {
		v = m->verts;
		for (i = n; i > 0; i--) {
			dx = v->px - m->center_x;
			dy = v->py - m->center_y;
			dz = v->pz - m->center_z;
			d = dz * dz + dy * dy + dx * dx;
			if (d > r) {
				r = d;
			}
			v++;
		}
	}
	m->spread = sqrt(r);
}

#endif

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0044d1c0 */
void d3_RecalculateAndSmoothMesh(int a, char b)
{
	d3_RecalculateObjectBounds(a);
	if (b != 0) {
		d3_CalculateMeshNormals(a);
	}
}

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLDDETL)
#define d3_RecalculateMeshNormals d3_CalculateMeshNormals
#endif
#if defined(REBREW_GOLDDETL)
#define d3_CalculateMeshNormals ((void (*)(StockObjectData*)) d3_CalculateMeshNormals)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define d3_RecalculateMeshNormals ((void (*)(StockObjectData*)) d3_RecalculateMeshNormals)
#endif
#if defined(REBREW_GOLDDETL)
#define d3_CalculateMeshNormals ((void (*)(StockObjectData*)) d3_CalculateMeshNormals)
#endif
/* ADDRESS: GOLDTL 0x0044a770 */
/* ADDRESS: GOLDDETL 0x00440d50 */
void d3_FinalizeStockObjectMesh(StockObjectData* mesh, char recalculateNormals)
{
	StockVec3 planePoints[3];
	int i;
	int j;
	int k;

	d3_RecalculateObjectBounds(mesh);
	if (recalculateNormals) {
		d3_RecalculateMeshNormals(mesh);
	}
	for (i = 0; i < 8; i++) {
		mesh->box[i].x = mesh->verts[mesh->nverts + i].pos.x;
		mesh->box[i].y = mesh->verts[mesh->nverts + i].pos.y;
		mesh->box[i].z = mesh->verts[mesh->nverts + i].pos.z;
	}
	mesh->f264 = d3_BuildStockObjectMesh(mesh);
	mesh->f268 = 0;
	if (mesh->flags & 2) {
		d3_GenerateVertexExpandedMesh(mesh);
	}
	mesh->flags &= ~4;
	for (i = 0; i < mesh->nfaces; i++) {
		if (mesh->faces[i].mat >= 0 && (((StockMaterial*) d3_TextureBank)[mesh->faces[i].mat].flags & 0x10)) {
			for (k = 0; k < 3; k++) {
				planePoints[k].x = mesh->verts[mesh->faces[i].idx[k]].pos.x;
				planePoints[k].y = mesh->verts[mesh->faces[i].idx[k]].pos.y;
				planePoints[k].z = mesh->verts[mesh->faces[i].idx[k]].pos.z;
			}
			D3DXPlaneFromPoints(&mesh->plane, &planePoints[0], &planePoints[1], &planePoints[2]);
			D3DXPlaneNormalize(&mesh->plane, &mesh->plane);
			mesh->flags |= 4;
			break;
		}
	}
	mesh->texmat = m_alloc(mesh->ntex * 4, "d3io:StockObjectTextures");
	for (i = 0; i < mesh->ntex; i++) {
		for (j = 0; j < mesh->nfaces; j++) {
			if (mesh->faces[j].tex == i && mesh->faces[j].mat >= 0) {
				mesh->texmat[i] = &((StockMaterial*) d3_TextureBank)[mesh->faces[j].mat];
				break;
			}
		}
	}
	mesh->facemat = m_alloc(mesh->nfaces * 4, "d3io:StockObjectMaterials");
	mesh->uvs = m_alloc(mesh->nfaces * 24, "d3io:StockObjectUVs");
	for (i = 0; i < mesh->nfaces; i++) {
		mesh->facemat[i] = mesh->faces[i].tex;
		for (k = 0; k < 6; k++) {
			mesh->uvs[i].uv[k] = mesh->faces[i].uv.uv[k];
		}
	}
	m_FreeTracked(mesh->verts);
	mesh->verts = 0;
	m_FreeTracked(mesh->faces);
	mesh->faces = 0;
}
#if defined(REBREW_GOLDDETL)
#undef d3_CalculateMeshNormals
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef d3_RecalculateMeshNormals
#endif
#if defined(REBREW_GOLDDETL)
#undef d3_CalculateMeshNormals
#endif
#if defined(REBREW_GOLDDETL)
#undef d3_RecalculateMeshNormals
#endif

/* ADDRESS: GOLDTL 0x0044a9f0 */
/* ADDRESS: GOLDDETL 0x00440fd0 */
void d3_GenerateVertexExpandedMesh(void* meshArg)
{
	D3_MESH_OBJ* mesh = (D3_MESH_OBJ*) meshArg;
	int* repeat;
	int* list;
	int maxRefsPerVertex;
	int faceIndex;
	int cornerIndex;
	int i;
	int j;
	int total;
	int packedReference;
	int otherReference;
	int faceIndexFromReference;
	int cornerReference;
	int uvIndex;
	int otherFaceIndex;
	int otherCornerIndex;
	unsigned short* ip;

	repeat = m_alloc(mesh->nverts * 4, "d3io:GenerateVertexExpandedMesh(PointRef)");
	mesh->indices = m_alloc(mesh->nfaces * 6, "d3io:StockObjectIndices");
	for (faceIndex = 0; faceIndex < mesh->nfaces; faceIndex++) {
		for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
			mesh->indices[faceIndex * 3 + cornerIndex] = mesh->faces[faceIndex].idx[cornerIndex];
		}
	}
	for (faceIndex = 0; faceIndex < mesh->nfaces; faceIndex++) {
		for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
			repeat[mesh->faces[faceIndex].idx[cornerIndex]]++;
		}
	}
	maxRefsPerVertex = 0;
	for (faceIndex = 0; faceIndex < mesh->nverts; faceIndex++) {
		maxRefsPerVertex = maxRefsPerVertex > repeat[faceIndex] ? maxRefsPerVertex : repeat[faceIndex];
	}
	maxRefsPerVertex++;
	m_FreeTracked(repeat);
	repeat = m_alloc(mesh->nverts * maxRefsPerVertex * 4, "d3io:GenerateVertexExpandedMesh(PointRef)");
	cornerReference = 0;
	for (faceIndex = 0; faceIndex < mesh->nfaces; faceIndex++) {
		for (cornerIndex = 0; cornerIndex < 3; cornerIndex++) {
			repeat
				[mesh->faces[faceIndex].idx[cornerIndex] * maxRefsPerVertex + 1 +
				 repeat[mesh->faces[faceIndex].idx[cornerIndex] * maxRefsPerVertex]] = cornerReference | 0x40000000;
			repeat[mesh->faces[faceIndex].idx[cornerIndex] * maxRefsPerVertex]++;
			cornerReference++;
		}
	}
	total = 0;
	for (faceIndex = 0; faceIndex < mesh->nverts; faceIndex++) {
		list = &repeat[faceIndex * maxRefsPerVertex];
		total += list[0];
		for (i = 0; i < list[0]; i++) {
			packedReference = list[i + 1];
			faceIndexFromReference = (packedReference & 0x3ffffff) / 3;
			cornerReference = (packedReference & 0x3ffffff) % 3;
			if (packedReference & 0x40000000) {
				for (j = i + 1; j < list[0]; j++) {
					otherReference = list[j + 1];
					if (otherReference & 0x40000000) {
						otherFaceIndex = (otherReference & 0x3ffffff) / 3;
						otherCornerIndex = (otherReference & 0x3ffffff) % 3;
						if ((float) fabs(
								mesh->faces[faceIndexFromReference].uv[cornerReference].u -
								mesh->faces[otherFaceIndex].uv[otherCornerIndex].u
							) <= 9.99999975e-05f &&
							(float) fabs(
								mesh->faces[faceIndexFromReference].uv[cornerReference].v -
								mesh->faces[otherFaceIndex].uv[otherCornerIndex].v
							) <= 9.99999975e-05f) {
							list[j + 1] = otherReference & 0x3fffffff;
							total--;
						}
					}
				}
			}
		}
	}
	if (total <= mesh->nverts) {
		total = mesh->nverts;
	}
	mesh->uvs = m_alloc(total * 8, "d3io:StockObjectUV");
	mesh->vrepeat = m_alloc(mesh->nverts * 4, "d3io:StockObjectVertexRepeat");
	uvIndex = 0;
	for (faceIndex = 0; faceIndex < mesh->nverts; faceIndex++) {
		list = &repeat[faceIndex * maxRefsPerVertex];
		for (i = 0; i < list[0]; i++) {
			packedReference = list[i + 1];
			faceIndexFromReference = (packedReference & 0x3ffffff) / 3;
			cornerReference = (packedReference & 0x3ffffff) % 3;
			if (packedReference & 0x40000000) {
				mesh->uvs[uvIndex].u = mesh->faces[faceIndexFromReference].uv[cornerReference].u;
				mesh->uvs[uvIndex].v = mesh->faces[faceIndexFromReference].uv[cornerReference].v;
				if (mesh->vrepeat[faceIndex] > 0) {
					for (cornerIndex = 0; cornerIndex < mesh->nfaces * 3; cornerIndex++) {
						ip = &mesh->indices[cornerIndex];
						otherReference = *ip & 0xffff;
						if (otherReference >= uvIndex) {
							(*ip)++;
						}
						else if (otherReference == uvIndex - mesh->vrepeat[faceIndex]) {
							if ((float) fabs(
									mesh->faces[cornerIndex / 3].uv[cornerIndex % 3].u - mesh->uvs[uvIndex].u
								) <= 9.99999975e-05f &&
								(float) fabs(
									mesh->faces[cornerIndex / 3].uv[cornerIndex % 3].v - mesh->uvs[uvIndex].v
								) <= 9.99999975e-05f) {
								*ip = uvIndex;
							}
						}
					}
				}
				mesh->vrepeat[faceIndex]++;
				uvIndex++;
			}
		}
	}
	mesh->total = total;
	m_FreeTracked(repeat);
}

/* ADDRESS: GOLDTL 0x0044aec0 */
/* ADDRESS: GOLDDETL 0x004414a0 */
int d3_BuildStockObjectMesh(D3_MESH* o)
{
	int** mesh;
	int i;
	int j;
	int k;
	int* buf;
	int* vb;
	u16* ib;
	int eps[11];
	int r;
	int fill_len;
	void* fill_dst;

	r = 0;
	if (D3DXCreateMeshFVF(
			o->triangleCount,
			o->triangleCount * 3,
			0x110,
			0x112,
			(int) d3_Direct3DDevice8,
			(int*) &mesh
		) < 0) {
		return r;
	}
	o->vertexPositions = m_alloc(o->vertexCount * 0xc, "d3io:StockObjectVertices");
	for (i = 0; i < o->vertexCount; i++) {
		((int*) o->vertexPositions)[i * 3 + 0] = ((int*) (o->f_40 + i * 0x18))[0];
		((int*) o->vertexPositions)[i * 3 + 1] = ((int*) (o->f_40 + i * 0x18))[1];
		((int*) o->vertexPositions)[i * 3 + 2] = ((int*) (o->f_40 + i * 0x18))[2];
	}
	o->triangleIndices = m_alloc(o->triangleCount * 6, "d3io:Indices");
	if (((LockFn) (*mesh)[0x58 / 4])(mesh, 0, &buf) >= 0) {
		for (i = 0; i < o->triangleCount; i++) {
			buf[i] = *(int*) (o->f_48 + i * 0x38 + 0x28);
			for (j = 0; j < 3; j++) {
				((u16*) o->triangleIndices)[i * 3 + j] = *(u16*) (o->f_48 + i * 0x38 + 0x18 + j * 4);
			}
		}
		((UnlockFn) (*mesh)[0x5c / 4])(mesh);
	}
	if (((LockFn) (*mesh)[0x38 / 4])(mesh, 0, &vb) >= 0) {
		for (i = 0; i < o->triangleCount; i++) {
			for (j = 0; j < 3; j++) {
				k = *(int*) (o->f_48 + i * 0x38 + 0x18 + j * 4);
				vb[(i * 3 + j) * 8 + 0] = *(int*) (o->f_40 + k * 0x18 + 0x00);
				vb[(i * 3 + j) * 8 + 1] = *(int*) (o->f_40 + k * 0x18 + 0x04);
				vb[(i * 3 + j) * 8 + 2] = *(int*) (o->f_40 + k * 0x18 + 0x08);
				vb[(i * 3 + j) * 8 + 3] = *(int*) (o->f_40 + k * 0x18 + 0x0c);
				vb[(i * 3 + j) * 8 + 4] = *(int*) (o->f_40 + k * 0x18 + 0x10);
				vb[(i * 3 + j) * 8 + 5] = *(int*) (o->f_40 + k * 0x18 + 0x14);
				vb[(i * 3 + j) * 8 + 6] = *(int*) (o->f_48 + i * 0x38 + j * 8);
				vb[(i * 3 + j) * 8 + 7] = *(int*) (o->f_48 + i * 0x38 + j * 8 + 4);
			}
		}
		((UnlockFn) (*mesh)[0x3c / 4])(mesh);
	}
	if (((LockFn) (*mesh)[0x40 / 4])(mesh, 0, &ib) >= 0) {
		for (i = 0; i < o->triangleCount; i++) {
			for (j = 0; j < 3; j++) {
				ib[i * 3 + j] = (i * 3 + j);
			}
		}
		((UnlockFn) (*mesh)[0x44 / 4])(mesh);
	}
	buf = m_alloc(o->triangleCount * 0xc, "d3io:Adjacency");
	fill_len = sizeof(eps);
	fill_dst = eps;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (fill_dst);
		int fill_len_ = (int) (fill_len);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
        mov edi, fill_dst       ; edi = destination
        mov ebx, fill_len       ; ebx = byte count
        xor eax, eax            ; fill value 0
        lea ecx, [edi+edi*2]    ; ecx = 3 * destination
        and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx            ; bytes left after the head
        jle short eps_fill_done ; too short for the aligned path: do it all bytewise
        rep stosb               ; fill one byte at a time
        mov ecx, ebx            ; ecx = bytes after the head
        and ebx, 3              ; ebx = tail bytes
        shr ecx, 2              ; ecx = whole dwords
        rep stosd               ; fill four bytes at a time
    eps_fill_done:
        add ecx, ebx            ; ecx = remaining bytes
        rep stosb               ; fill one byte at a time
	}
	/* clang-format on */
#endif
	D3DXWeldVertices(mesh, eps, 0, buf, 0, 0);
	((long(__stdcall*)(void*, int, int*, int*, int*, void**))(*mesh)[0x64 / 4])(mesh, 0x6000000, buf, 0, 0, 0);
	m_FreeTracked(buf);
	buf = 0;
	((long(__stdcall*)(void*, int, int, int, int*))(*mesh)[0x28 / 4])(mesh, 0x660, 0x112, (int) d3_Direct3DDevice8, &r);
	d3_LastReleaseRefCount = ((UnlockFn) (*mesh)[8 / 4])(mesh);
	return r;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0044b200 */
void d3_WriteTxsFile(char* o)
{
	char* p;
	char* dot;
	void* f;
	int y;
	int x;
	char buf[0x100];

	if (o == 0 || *(TXS_TILE_NAME**) (o + 0x200) == 0 || *(int*) (o + 0x1e4) <= 0 || *(int*) (o + 0x1e8) <= 0) {
		return;
	}
	p = ((char* (*)(char*, char*) ) d3_AppendVfsAssetPath)(o, ".BGF");
	if (p == 0) {
		return;
	}
	strcpy(buf, p);
	dot = strrchr(buf, '.');
	if (dot != 0) {
		*dot = 0;
	}
	strcat(buf, ".TXS");
	f = vfs_Tfopen(buf, "wb", vfs_RootDir);
	if (f == 0) {
		return;
	}
	vfs_WriteInt(f, 0x23f209ae);
	vfs_WriteInt(f, *(int*) (o + 0x1e8));
	vfs_WriteInt(f, *(int*) (o + 0x1e4));
	for (y = 0; y < *(int*) (o + 0x1e8); y++) {
		for (x = 0; x < *(int*) (o + 0x1e4); x++) {
			vfs_WriteCString(f, &(*(TXS_TILE_NAME**) (o + 0x200))[*(int*) (o + 0x1e4) * y + x]);
		}
	}
	CloseVfsStream(f);
}

#endif
#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
/* ADDRESS: GOLDTL 0x0044b340 */
/* ADDRESS: GOLDDETL 0x004417e0 */
/* ADDRESS: GOLDDE 0x0044d1f0 */
void d3_LoadTextureSet(char* name, char** tex, int* width, int* height)
{
	void* f;
	int w;
	int h;

	if (name != 0) {
		f = ((char* (*)(char*, char*) ) d3_AppendVfsAssetPath)(name, ".TXS");
		if (f != 0) {
			f = vfs_Tfopen((char*) f, "rb", (struct VFS_DIR*) vfs_RootDir);
			if (f != 0) {
				vfs_ReadDwordTL(f, &w);
				if (w == 0x23f209ae) {
					vfs_ReadDwordTL(f, &w);
					vfs_ReadDwordTL(f, &h);
					if (w > 0 && h > 0) {
						if (*tex != 0) {
							m_FreeTracked(*tex);
							*tex = 0;
						}
						*tex = m_alloc(w * h * 0x40, "d3_io:LoadtextureSet");
						*width = w;
						*height = h;
						for (w = 0; w < *width; w++) {
							for (h = 0; h < *height; h++) {
								vfs_ReadCString(f, *tex + (w * *height + h) * 0x40);
							}
						}
					}
				}
				CloseVfsStream(f);
			}
		}
	}
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

#pragma optimize("y", off)
#if defined(REBREW_GOLD)
#define d3_LoadOrReuseTexture                                                                                          \
	((void* (*)(char*, BGF_TEXTURE_STYLE, unsigned char, unsigned char) ) d3_LoadOrReuseTexture)
#endif
#if defined(REBREW_GOLD)
#define d3_RecalculateAndSmoothMesh ((void (*)(BGF_OBJ*, char)) d3_RecalculateAndSmoothMesh)
#endif
#if !defined(REBREW_GOLD)
#define d3_FinalizeStockObjectMesh ((void (*)(BGF_OBJ*, char)) d3_FinalizeStockObjectMesh)
#endif
/* ADDRESS: GOLDTL 0x0044b480 */
/* ADDRESS: GOLD 0x0044d330 */
/* ADDRESS: GOLDDE 0x0044d330 */
/* ADDRESS: GOLDDETL 0x00441920 */
char* d3_LoadAGF(char* name, char* objectName, char* nametab, int namestep, int namecount)
{
	BGF_HEADER hdr;
	char buf[0x100];
	BGF_OBJ* obj;
	void* stream;
	char* seen;
	BGF_TEX* snapshot;
	int i;
	int j;
	int k;
	int n;
	int idx;
	/* Not i and j: sharing those changes the compiled operand order. */
	int m;
	int p;
	int next;
	float ca;
	float sa;
	float cb;
	float sb;
#ifndef REBREW_GOLD
	char ok;
#endif

	obj = 0;
	strcpy(buf, name);
	strupr(buf);
	if (strstr(buf, ".BGF") == 0) {
		goto done;
	}
#ifdef REBREW_GOLD
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
	d3_AddFLChunk(buf, d3_CheckVfsHeaderFlag(buf));
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
#else
	ok = d3_CheckVfsHeaderFlag(buf);
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		obj->recalculated = ok == 0;
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
	d3_AddFLChunk(buf, ok);
	obj = d3_LoadFastChunk(buf, objectName, nametab, namestep, namecount);
	if (obj != 0) {
		obj->recalculated = ok == 0;
		FINALIZE_MESH(obj, 0);
		return (char*) obj;
	}
#endif
	{
		int block_count = sizeof(hdr);
		void* block_dst = &hdr;

#ifdef NOASM
		{
			char* fill_dst_ = (char*) (block_dst);
			int fill_len_ = (int) (block_count);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
		 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and
		 * edi; the compiler saves the ebx and edi it sees used. Asm because the original likely
		 * used an inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
	__asm {
        mov edi, block_dst    ; edi = destination
        mov ebx, block_count  ; ebx = byte count
        xor eax, eax          ; fill value 0
        lea ecx, [edi+edi*2]  ; ecx = 3 * destination
        and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx          ; bytes left after the head
        jle short L_tail_hdr ; too short for the aligned path: do it all bytewise
        rep stosb             ; fill one byte at a time
        mov ecx, ebx          ; ecx = bytes after the head
        and ebx, 3            ; ebx = tail bytes
        shr ecx, 2            ; ecx = whole dwords
        rep stosd             ; fill four bytes at a time
    L_tail_hdr:
        add ecx, ebx          ; ecx = remaining bytes
        rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	}
	stream = vfs_Tfopen(buf, "rb", vfs_RootDir);
	if (stream == 0) {
		goto done;
	}
	d3_LoadFlInfoChunks(stream, &hdr);
	CloseVfsStream(stream);
	if (hdr.anzahl_pol > 0 && hdr.anzahl_poi > 0) {
		obj = m_alloc(sizeof(BGF_OBJ), "d3_io:LoadAGI(obj)");
		strncpy(obj->name, objectName, 0x3f);
		obj->name[0x3f] = 0;
#ifndef REBREW_GOLD
		obj->recalculated = hdr.flags;
#endif

		/* Drop duplicate points and renumber every polygon corner. */
		if (hdr.flags == 0) {
			for (i = 0; i < hdr.anzahl_poi; i++) {
				for (j = 0; j < hdr.anzahl_poi;) {
					if (i != j && CompareVector3WithinTolerance(hdr.poi[i].pos, hdr.poi[j].pos, 0.001f)) {
						for (k = 0; k < hdr.anzahl_pol; k++) {
							for (n = 0; n < 3; n++) {
								if (hdr.pol[k].ecken[n] == j) {
									hdr.pol[k].ecken[n] = i;
								}
								else if (hdr.pol[k].ecken[n] > j) {
									hdr.pol[k].ecken[n]--;
								}
							}
						}
						hdr.anzahl_poi--;
						memmove(&hdr.poi[j], &hdr.poi[j + 1], (hdr.anzahl_poi - j) * sizeof(BGF_POI));
					}
					else {
						j++;
					}
				}
			}
		}

		/* Turn every point into the axes of the renderer. */
		obj->anzahl_punkte = hdr.anzahl_poi;
		obj->punkte = m_alloc((hdr.anzahl_poi * 3 + 0x18) * 8, "d3_io:LoadAGF(poi)");
		sb = sin(-1.5707963705062866);
		cb = cos(-1.5707963705062866);
		sa = sin(3.1415927410125732);
		ca = cos(3.1415927410125732);
		for (m = 0; m < obj->anzahl_punkte; m++) {
			float p[4];
			BGF_VEC rot;

			p[0] = hdr.poi[m].pos[0];
			p[1] = cb * hdr.poi[m].pos[1] - sb * hdr.poi[m].pos[2];
			p[2] = cb * hdr.poi[m].pos[2] + sb * hdr.poi[m].pos[1];
			rot.x = p[2] * sa + p[0] * ca;
			rot.y = p[1];
			rot.z = p[2] * ca - p[0] * sa;
			rot.x = rot.x * -1.0f;
			obj->punkte[m].pos[0] = (float) (rot.x * ca) + rot.z * sa;
			obj->punkte[m].pos[1] = rot.y;
			obj->punkte[m].pos[2] = rot.z * ca - rot.x * sa;
		}

		if (hdr.anzahl_tex > 0) {
			int first;

			/* Point polygons with equal materials at the first of them. */
			seen = m_alloc(hdr.anzahl_tex, "d3_io:RemoveDoubleMaterials");
			for (first = 0; first < hdr.anzahl_tex; first++) {
				if (seen[first] == 0) {
					seen[first] = 1;
					for (i = first + 1; i < hdr.anzahl_tex; i++) {
						int poly;

						if (memcmp(&hdr.tex[first], &hdr.tex[i], sizeof(BGF_TEX)) == 0) {
							for (poly = 0; poly < hdr.anzahl_pol; poly++) {
								if (hdr.pol[poly].material == i) {
									hdr.pol[poly].material = first;
								}
							}
							seen[i] = 1;
						}
					}
				}
			}
			m_FreeTracked(seen);

			/* Drop materials no polygon refers to. */
			seen = m_alloc(hdr.anzahl_tex, "d3_io:RemoveUnusedMaterials");
			k = hdr.anzahl_tex;
			for (m = 0; m < hdr.anzahl_pol; m++) {
				if (hdr.pol[m].material >= 0) {
					seen[hdr.pol[m].material] = 1;
				}
			}
			for (m = 0; m < k;) {
				if (seen[m] == 0) {
					int poly;

					for (poly = 0; poly < hdr.anzahl_pol; poly++) {
						if (hdr.pol[poly].material > m) {
							hdr.pol[poly].material--;
						}
					}
					k--;
					memmove(&hdr.tex[m], &hdr.tex[m + 1], (k - m) * sizeof(BGF_TEX));
					memmove(&seen[m], &seen[m + 1], k - m);
				}
				else {
					m++;
				}
			}
			hdr.anzahl_tex = k;
			m_FreeTracked(seen);
		}

		obj->anzahl_polys = hdr.anzahl_pol;
		obj->polys = m_alloc(hdr.anzahl_pol * 0x38, "d3_io:LoadAGF(pol)");
		{
			int block_count = obj->anzahl_polys * sizeof(BGF_POL);
			void* block_dst = obj->polys;
#define block_src hdr.pol

#ifdef NOASM
			{
				char* copy_dst_ = (char*) (block_dst);
				const char* copy_src_ = (const char*) (block_src);
				int copy_len_ = (int) (block_count);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
	__asm {
        mov edi, block_dst   ; edi = destination
        mov esi, block_src   ; esi = source
        mov ebx, block_count ; ebx = byte count
        lea ecx, [edi+edi*2] ; ecx = 3 * destination
        and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx         ; bytes left after the head
        jle short L_tail_pol ; too short for the aligned path: do it all bytewise
        rep movsb            ; copy one byte at a time
        mov ecx, ebx         ; ecx = bytes after the head
        and ebx, 3           ; ebx = tail bytes
        shr ecx, 2           ; ecx = whole dwords
        rep movsd            ; copy four bytes at a time
    L_tail_pol:
        add ecx, ebx         ; ecx = remaining bytes
        rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
#undef block_src
		}

		/* Bring the materials into the order the polygons use them in. */
		seen = m_alloc(hdr.anzahl_tex, "d3_io:Materials(bool)");
		snapshot = m_alloc(hdr.anzahl_tex * 0xe0, "d3_io:TempMat[ReOrder]");
		{
			int block_count = hdr.anzahl_tex * sizeof(BGF_TEX);
#define block_src hdr.tex
#define block_dst snapshot

#ifdef NOASM
			{
				char* copy_dst_ = (char*) (block_dst);
				const char* copy_src_ = (const char*) (block_src);
				int copy_len_ = (int) (block_count);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
			 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the compiler
			 * saves the ebx, esi and edi it sees used. Asm because the original likely used an
			 * inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
	__asm {
        mov edi, block_dst    ; edi = destination
        mov esi, block_src    ; esi = source
        mov ebx, block_count  ; ebx = byte count
        lea ecx, [edi+edi*2]  ; ecx = 3 * destination
        and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx          ; bytes left after the head
        jle short L_tail_temp ; too short for the aligned path: do it all bytewise
        rep movsb             ; copy one byte at a time
        mov ecx, ebx          ; ecx = bytes after the head
        and ebx, 3            ; ebx = tail bytes
        shr ecx, 2            ; ecx = whole dwords
        rep movsd             ; copy four bytes at a time
    L_tail_temp:
        add ecx, ebx          ; ecx = remaining bytes
        rep movsb             ; copy one byte at a time
	}
	/* clang-format on */
#endif
#undef block_src
#undef block_dst
		}
		next = 0;
		for (p = 0; p < obj->anzahl_polys; p++) {
			k = hdr.pol[p].material;
			if (k <= -1 || seen[k] != 0) {
				continue;
			}
			seen[k] = 1;
			for (n = 0; n < obj->anzahl_polys; n++) {
				if (hdr.pol[n].material == k) {
					obj->polys[n].material = next;
				}
			}
			{
				int block_count = sizeof(BGF_TEX);
				void* block_src = &snapshot[k];
				void* block_dst = &hdr.tex[next];

#ifdef NOASM
				{
					char* copy_dst_ = (char*) (block_dst);
					const char* copy_src_ = (const char*) (block_src);
					int copy_len_ = (int) (block_count);

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copies ebx bytes from esi to edi, bytewise up to a 4-byte destination
				 * boundary, then dwords, then the tail. Clobbers ebx, ecx, esi and edi; the
				 * compiler saves the ebx, esi and edi it sees used. Asm because the original likely
				 * used an inline asm copy macro, and no MSVC 6 memcpy spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
	__asm {
        mov edi, block_dst        ; edi = destination
        mov esi, block_src        ; esi = source
        mov ebx, block_count      ; ebx = byte count
        lea ecx, [edi+edi*2]      ; ecx = 3 * destination
        and ecx, 3                ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx              ; bytes left after the head
        jle short L_tail_material ; too short for the aligned path: do it all bytewise
        rep movsb                 ; copy one byte at a time
        mov ecx, ebx              ; ecx = bytes after the head
        and ebx, 3                ; ebx = tail bytes
        shr ecx, 2                ; ecx = whole dwords
        rep movsd                 ; copy four bytes at a time
    L_tail_material:
        add ecx, ebx              ; ecx = remaining bytes
        rep movsb                 ; copy one byte at a time
	}
	/* clang-format on */
#endif
			}
			next++;
		}
		m_FreeTracked(snapshot);
		m_FreeTracked(seen);

		/* Scale, rotate and move the texture coordinates. */
		for (i = 0; i < obj->anzahl_polys; i++) {
			int corner;

			k = obj->polys[i].material;
			if (k < 0) {
				continue;
			}
			for (corner = 0; corner < 3; corner++) {
				float u;
				float v;
				float c;
				float s;
				float w;
				float c2;
				float s2;
				float tu;
				float tv;

				tu = obj->polys[i].uv[corner][0];
				u = tu * hdr.tex[k].u_scale + 0.5f - hdr.tex[k].u_scale * 0.5f;
				tv = obj->polys[i].uv[corner][1];
				v = tv * hdr.tex[k].v_scale + 0.5f - hdr.tex[k].v_scale * 0.5f;
				c = cos(hdr.tex[k].uv_rotation);
				s = sin(hdr.tex[k].uv_rotation);
				obj->polys[i].uv[corner][0] = c * u - s * v + hdr.tex[k].u_offset;
				w = hdr.tex[k].uv_rotation + 3.1415927f;
				c2 = cos(w);
				s2 = sin(w);
				obj->polys[i].uv[corner][1] = c2 * v + s2 * u + hdr.tex[k].v_offset;
			}
		}

		/* The caller's name table wins only if it has one name per material. */
		if (nametab != 0 && namestep > 0 && namecount == hdr.anzahl_tex) {
			obj->anzahl_texnamen = namecount;
			obj->tex_stride = namestep;
			obj->texnamen = (char (*)[0x40]) nametab;
		}
		else {
			obj->anzahl_texnamen = hdr.anzahl_tex;
			obj->tex_stride = 1;
			obj->texnamen = m_alloc(obj->anzahl_texnamen * 0x40, "d3_io:LoadAGF(texset)");
			for (p = 0; p < hdr.anzahl_tex; p++) {
				if (hdr.tex[p].preferred_name[0] != 0) {
					strcpy(obj->texnamen[p], hdr.tex[p].preferred_name);
				}
				else if (hdr.tex[p].primary_name[0] != 0) {
					strcpy(obj->texnamen[p], hdr.tex[p].primary_name);
				}
				else if (hdr.tex[p].fallback_name[0] != 0) {
					strcpy(obj->texnamen[p], hdr.tex[p].fallback_name);
				}
			}
		}

		seen = m_alloc(obj->anzahl_polys, "d3_io:LoadAGF(texref)");
		for (i = 0; i < obj->anzahl_texnamen; i++) {
			void* loaded_texture;
			BGF_TEXTURE_STYLE style;

			*(unsigned int*) &style = 0;
			style.alpha = 0xff;
			if (hdr.tex[i].tint_mode > 0) {
				style.alpha = hdr.tex[i].tint_alpha;
				if (hdr.tex[i].tint_mode == 2) {
					style.tint_is_2 = 1;
				}
			}
			style.color = hdr.tex[i].color_byte;
			style.force_full_resolution = hdr.tex[i].full_resolution_flags;
			if (hdr.tex[i].preferred_name[0] == 0) {
				loaded_texture = d3_LoadOrReuseTexture(
					obj->texnamen[i],
					style,
					(unsigned char) (((hdr.tex[i].load_flag_bit_6_source << 4 | hdr.tex[i].load_flag_bits_2_to_5_source)
										  << 1 |
									  hdr.tex[i].load_flag_bit_1_source)
									 << 1),
					(unsigned char) (hdr.tex[i].control_high_source << 4 | hdr.tex[i].control_low_source)
				);
			}
			else {
				loaded_texture = d3_LoadOrReuseTexture(
					obj->texnamen[i],
					style,
					(unsigned char) ((((hdr.tex[i].load_flag_bit_6_source << 4 |
										hdr.tex[i].load_flag_bits_2_to_5_source)
										   << 1 |
									   hdr.tex[i].load_flag_bit_1_source)
									  << 1) |
									 1),
					(unsigned char) (hdr.tex[i].control_high_source << 4 | hdr.tex[i].control_low_source)
				);
			}
			if (loaded_texture != 0) {
				idx = (BGF_BANK_ENTRY*) loaded_texture - (BGF_BANK_ENTRY*) ((char*) d3_TextureBank);
			}
			else {
				idx = -1;
			}
			for (n = 0; n < obj->anzahl_polys; n++) {
				if (seen[n] == 0 && obj->polys[n].material == i) {
					obj->polys[n].texture_bank_index = idx;
					seen[n] = 1;
				}
			}
		}
		m_FreeTracked(seen);

		for (i = 0; i < hdr.anzahl_teil; i++) {
			strncpy(obj->teile[i].name, hdr.teil[i].name, 0x3f);
			obj->teile[i].name[0x3f] = 0;
			obj->teile[i].wert[0] = hdr.teil[i].wert[0];
			obj->teile[i].wert[1] = hdr.teil[i].wert[1];
			obj->teile[i].wert[2] = hdr.teil[i].wert[2];
			obj->teile[i].wert[3] = hdr.teil[i].wert[3];
			obj->teile[i].wert[4] = hdr.teil[i].wert[4];
			obj->teile[i].wert[5] = hdr.teil[i].wert[5];
		}
		FINALIZE_MESH(obj, 1);
	}
	if (hdr.anzahl_tex > 0 && hdr.tex != 0) {
		m_FreeTracked(hdr.tex);
		hdr.tex = 0;
	}
	if (hdr.anzahl_pol > 0 && hdr.pol != 0) {
		m_FreeTracked(hdr.pol);
		hdr.pol = 0;
	}
	if (hdr.anzahl_poi > 0 && hdr.poi != 0) {
		m_FreeTracked(hdr.poi);
		hdr.poi = 0;
	}
done:
	return (char*) obj;
}
#if !defined(REBREW_GOLD)
#undef d3_FinalizeStockObjectMesh
#endif
#if defined(REBREW_GOLD)
#undef d3_RecalculateAndSmoothMesh
#endif
#if defined(REBREW_GOLD)
#undef d3_LoadOrReuseTexture
#endif
#pragma optimize("", on)

/* ADDRESS: GOLDTL 0x0044c0c0 */
/* ADDRESS: GOLD 0x0044df20 */
/* ADDRESS: GOLDDE 0x0044df20 */
/* ADDRESS: GOLDDETL 0x00442560 */
float d3_GetModelRadius(int unused, char* node)
{
	if (node != 0) {
		if (*(int*) (node + NODE_MODEL) != 0) {
			return *(float*) (*(int*) (node + NODE_MODEL) + 0x1d4);
		}
	}
#if defined(REBREW_GOLDDETL)
	return flt_0_0;
#else
	return flt_0_0;
#endif
}

#if defined(REBREW_GOLD)
#define d3_ReleaseStockModel ((void (*)(int)) d3_ReleaseStockModel)
#endif
/* ADDRESS: GOLD 0x0044df40 */
/* ADDRESS: GOLDTL 0x0044c0e0 */
/* ADDRESS: GOLDDETL 0x00442580 */
/* ADDRESS: GOLDDE 0x0044df40 */
char* d3_LoadCachedModel(char* path, char* name)
{
	CACHED_MODEL* model;
	char* file;
	int loaded_set;
	int texture_set;
	int height;
	int width;
	char buffer[0x100];

	model = 0;
	file = ((char* (*)(char*, char*) ) d3_AppendVfsAssetPath)(path, ".bgf");
	if (file != 0) {
		width = 0;
		height = 0;
		texture_set = 0;
		strcpy(buffer, file);
		d3_LoadTextureSet(name, &texture_set, &width, &height);
		if (texture_set == 0) {
			d3_LoadTextureSet(path, &texture_set, &width, &height);
		}
		loaded_set = texture_set;
		model = (CACHED_MODEL*) d3_LoadAGF(buffer, name, loaded_set, width, height);
		if (model != 0) {
			if (loaded_set != 0 && model->texture_set != loaded_set) {
				m_FreeTracked((void*) loaded_set);
			}
			model->release = (void*) RELEASE_MODEL;
#ifdef REBREW_GOLD
			model->transform_normals = (void*) d3_TransformMeshNormalsToView;
			model->blend_vertices = (void*) d3_BlendObjectMorphVertices;
#endif
			model->compute_bounds = (void*) d3_ComputeNodeBoundsBox;
			model->get_radius = (void*) d3_GetModelRadius;
		}
		else if (loaded_set != 0) {
			m_FreeTracked((void*) loaded_set);
		}
		if (model != 0) {
			model->next = ((CACHED_MODEL*) d3_ModelListSentinel)->next;
			((CACHED_MODEL*) d3_ModelListSentinel)->next = model;
			model->prev = (CACHED_MODEL*) d3_ModelListSentinel;
			model->next->prev = model;
		}
	}
	return (char*) model;
}
#if defined(REBREW_GOLD)
#undef d3_ReleaseStockModel
#endif

/* ADDRESS: GOLD 0x0044e080 */
/* ADDRESS: GOLDTL 0x0044c200 */
/* ADDRESS: GOLDDETL 0x004426a0 */
/* ADDRESS: GOLDDE 0x0044e080 */
int d3_LoadModel(int baseName, int altName)
{
	int i;
	int r;
	char val[0x100];
	char key[0x100];

	d3_FormatModelVariantName(baseName, altName, 0, key, val);
	r = d3_FindCachedModel(val);
	if (r != 0) {
		return r;
	}
	r = d3_FindCachedModel(key);
	if (r != 0) {
		return r;
	}
	r = d3_LoadCachedModel(key, val);
	if (d3_FormatModelVariantName(baseName, altName, -1, key, val)) {
		d3_LoadCachedModel(key, val);
	}
	if ((d3_ModelDetailMode & 0x7f) == 1) {
		for (i = 1; i < 3; i++) {
			if (d3_FormatModelVariantName(baseName, altName, i, key, val)) {
				d3_LoadCachedModel(key, val);
			}
		}
		return r;
	}
	return r;
}

/* ADDRESS: GOLD 0x0044e190 */
/* ADDRESS: GOLDTL 0x0044c310 */
/* ADDRESS: GOLDDETL 0x004427b0 */
/* ADDRESS: GOLDDE 0x0044e190 */
char* d3_AcquireModel(char* name, char* path)
{
	int i;
	char* model;
	char* variant;
	char first[0x100];
	char second[0x100];

	d3_FormatModelVariantName(name, (int) path, 0, second, first);
	model = d3_FindCachedModel(first);
	if (model != 0) {
		return model;
	}
	model = d3_FindCachedModel(second);
	if (model != 0) {
		return model;
	}
	model = d3_LoadCachedModel(second, first);
	if (model != 0) {
		(*(int*) (model + MODEL_USE_COUNT))++;
	}
	if (d3_FormatModelVariantName(name, (int) path, -1, second, first)) {
		variant = d3_LoadCachedModel(second, first);
		if (variant != 0) {
			(*(int*) (variant + MODEL_USE_COUNT))++;
		}
	}
	if ((d3_ModelDetailMode & 0x7f) == 1) {
		for (i = 1; i < 3; i++) {
			if (d3_FormatModelVariantName(name, (int) path, i, second, first)) {
				variant = d3_LoadCachedModel(second, first);
				if (variant != 0) {
					(*(int*) (variant + MODEL_USE_COUNT))++;
				}
			}
		}
		return model;
	}
	return model;
}

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define d3_ReleaseStockModel ((void (*)(int)) d3_ReleaseStockModel)
#endif
/* ADDRESS: GOLD 0x0044e2c0 */
/* ADDRESS: GOLDDE 0x0044e2c0 */
void d3_ReleaseModelIfUsed(int a)
{
	if (a != 0 && *(int*) (a + 0x1dc) > 0) {
		d3_ReleaseStockModel(a);
	}
}
#if defined(REBREW_GOLD)
#undef d3_ReleaseStockModel
#endif

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x004428e0 */
void d3_ReleaseModelIfUsed(char* p)
{
	if (p == 0) {
		return;
	}
	if (*(int*) (p + 0x1e0) <= 0) {
		return;
	}
	d3_ReleaseAGFMesh(p);
}

#endif
/* ADDRESS: GOLD 0x0044e2e0 */
/* ADDRESS: GOLDTL 0x0044c460 */
/* ADDRESS: GOLDDETL 0x00442900 */
/* ADDRESS: GOLDDE 0x0044e2e0 */
char* d3_LoadObjectAnim(char* path, char* object, char loop)
{
	char* r;
	void* h;
	char* p;
	int hdr;
	int n;
	int i;

	r = 0;
	if (*(char**) (object + 0x1d0)) {
		d3_FreeObjectAnimation(object);
	}
	p = ((char* (*)(char*, char*) ) d3_AppendVfsAssetPath)(path, ".oam");
	if ((p && *(int*) (object + 0x218) == 4) || *(int*) (object + 0x218) == 3) {
		h = vfs_Tfopen(p, "rb", vfs_RootDir);
		READ_DWORD(h, &hdr);
		if (hdr == 0x3a610001) {
			r = m_alloc(0x44, "d3_io:ObjAnim");
			READ_DWORD(h, r);
			READ_DWORD(h, r + 0x2c);
			((unsigned char*) r)[0x2d] &= 0xdf;
			((unsigned char*) r)[0x34] =
				((((unsigned char*) r)[0x34] ^ ((unsigned char) loop << 1)) & 2) ^ ((unsigned char*) r)[0x34];
			n = bio_rd_array_quick(h, 0x58, (void**) (r + 0x40));
			if (n != ((D3_OBJECT_ANIMATION*) r)->f_0) {
				ReportMessage("d3_LoadObjectAnim: Wrong number of KeyFrames in saved array!");
			}
			*(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + (((D3_OBJECT_ANIMATION*) r)->f_0 - 1) * 0x58) =
				*(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + (((D3_OBJECT_ANIMATION*) r)->f_0 - 2) * 0x58);
			((D3_OBJECT_ANIMATION*) r)->f_14.s32 = *(int*) (object + 0x4c);
			((D3_OBJECT_ANIMATION*) r)->f_18.s32 = *(int*) (object + 0x50);
			((D3_OBJECT_ANIMATION*) r)->f_1c.s32 = *(int*) (object + 0x54);
			((D3_OBJECT_ANIMATION*) r)->f_20.s32 = *(int*) (object + 0x84);
			((D3_OBJECT_ANIMATION*) r)->f_24.s32 = *(int*) (object + 0x88);
			((D3_OBJECT_ANIMATION*) r)->f_28.s32 = *(int*) (object + 0x8c);
			for (i = 0; i < ((D3_OBJECT_ANIMATION*) r)->f_0; i++) {
				*(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + i * 0x58) *= 3;
			}
			if (((unsigned char*) r)[0x2d] & 2) {
				n = ((D3_OBJECT_ANIMATION*) r)->f_0;
				i = n - 1;
				((D3_OBJECT_ANIMATION*) r)->f_4 = i;
				((D3_OBJECT_ANIMATION*) r)->f_c = *(int*) (((D3_OBJECT_ANIMATION*) r)->f_40.p + i * 0x58) - 1;
				((D3_OBJECT_ANIMATION*) r)->f_8 = d3_StepAnimFrame(*(D3_ANIMATION_OPTIONS*) (r + 0x2c), i, 0, i, n);
			}
			else {
				((D3_OBJECT_ANIMATION*) r)->f_8 = 1;
				((D3_OBJECT_ANIMATION*) r)->f_4 = 0;
				((D3_OBJECT_ANIMATION*) r)->f_c = 0;
			}
		}
		CloseVfsStream(h);
	}
	*(char**) (object + 0x1d0) = r;
	*(int*) (object + 0x40) = gm_GameTicks;
	return r;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044e4a0 */
/* ADDRESS: GOLDDE 0x0044e4a0 */
char* d3_LoadAnimStream(char* name, char* a, int b)
{
	char buf[0x100];
	char* o;

	strcpy(buf, d3_AnimationBaseDir);
	strcat(buf, name);
	o = d3_FindAnimByName(a);
	if (o != 0) {
		sprintf(buf, "d3_LoadAnimStream(): animation already in stock: %s", name);
		return o;
	}
	o = d3_LoadBinaryAnimStream(buf, a, b);
	if (o != 0) {
		*(char**) (o + 0x164) = *&g_1052ba4;
		*&g_1052ba4 = o;
		*(char**) (o + 0x160) = (char*) &g_1052a40;
		*(char**) (*(char**) (o + 0x164) + 0x160) = o;
	}
	return o;
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0044c620 */
/* ADDRESS: GOLDDETL 0x00442ac0 */
char* d3_LoadAnimStream(char* name, char* a, int b)
{
	char buf[0x100];
	char* o;

	strcpy(buf, d3_AnimationBaseDir);
	strcat(buf, name);
	o = d3_FindAnimByName(a);
	if (o != 0) {
		sprintf(buf, "d3_LoadAnimStream(): animation already in stock: %s", name);
		return o;
	}
	o = d3_LoadBinaryAnimStream(buf, a, b);
	if (o != 0) {
		*(char**) (o + 0x164) = *&g_1052ba4;
		*&g_1052ba4 = o;
		*(char**) (o + 0x160) = (char*) &g_1052a40;
		*(char**) (*(char**) (o + 0x164) + 0x160) = o;
	}
	return o;
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0044c6f0 */
void d3_WriteRegistrySettings(
	int screen_width,
	int screen_height,
	int color_depth,
	int use_triple_buffering,
	int windowed,
	int max_polygons,
	int max_textures,
	int max_mipmaps,
	int z_buffer_depth,
	int static_texture_fourcc,
	int unused_config_word_11,
	int floor_texture_divider,
	int unused_config_word_13,
	int unused_config_word_14,
	int unused_config_word_15,
	int window_width_bits,
	int window_height_bits,
	int window_x_offset_bits,
	int window_y_offset_bits,
	int near_z_bits,
	int far_z_bits,
	int view_distance_bits,
	int registry_subkey
)
{
	char* lodText;
	char buf[0x100];
	int sectionId;

	sectionId = io_OpenRegistryKey(registry_subkey, 2);
	if (sectionId == -1) {
		return;
	}
	io_WriteRegistryDword(sectionId, "d3_screen_res_x", screen_width);
	io_WriteRegistryDword(sectionId, "d3_screen_res_y", screen_height);
	io_WriteRegistryDword(sectionId, "d3_screen_res_depth", color_depth);
	io_WriteRegistryDword(sectionId, "d3d_use_triple", use_triple_buffering);
	io_WriteRegistryDword(sectionId, "d3_max_polys", max_polygons);
	io_WriteRegistryDword(sectionId, "d3_max_textures", max_textures);
	io_WriteRegistryDword(sectionId, "d3_max_mipmaps", max_mipmaps);
	io_WriteRegistryDword(sectionId, "d3d_floortex_divider", floor_texture_divider);
	io_WriteRegistryDword(sectionId, "d3d_z_buffer_depth", z_buffer_depth);
	io_WriteRegistryDword(sectionId, "d3d_static_texture_fourcc", static_texture_fourcc);
	io_WriteRegistryDword(sectionId, "d3d_windowed", windowed);
	lodText = buf;
	switch (d3_ModelDetailMode) {
	case 1:
		strcpy(lodText, "d3io_LOD_SWITCH");
		break;
	case 2:
		strcpy(lodText, "d3io_LOD_LOW");
		break;
	case 4:
		strcpy(lodText, "d3io_LOD_HIGH");
		break;
	default:
		lodText[0] = str_empty[0];
		break;
	}
	io_WriteRegistryString(sectionId, "d3io_LODMode", lodText);
	io_WriteRegistryFloat(sectionId, "d3_window_width", window_width_bits);
	io_WriteRegistryFloat(sectionId, "d3_window_height", window_height_bits);
	io_WriteRegistryFloat(sectionId, "d3_window_x_offset", window_x_offset_bits);
	io_WriteRegistryFloat(sectionId, "d3_window_y_offset", window_y_offset_bits);
	io_WriteRegistryFloat(sectionId, "d3_window_near_z", near_z_bits);
	io_WriteRegistryFloat(sectionId, "d3_window_far_z", far_z_bits);
	io_WriteRegistryFloat(sectionId, "d3_window_viewdistance", view_distance_bits);
	io_WriteRegistryDword(sectionId, "d3_registry_version", 3);
	io_CloseRegistryKey(sectionId);
}

/* Reads the Direct3D screen and window options from the registry over the
 * defaults. */
/* ADDRESS: GOLDTL 0x0044c940 */
char d3_ReadRegistryConfig(D3dRegCfg_44c940* cfg, const char* key, D3dRegCfg_44c940* def)
{
	int v;
	int n;
	int h;
	char mode[0x100];

	if (cfg != def) {
		n = sizeof(D3dRegCfg_44c940);
		/* align-up block copy: recorded C probes did not emit it
		 * (archived docs/codegen-walls.md 6b) */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (cfg);
			const char* copy_src_ = (const char*) (def);
			int copy_len_ = (int) (n);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, cfg         ; edi = destination
			mov esi, def         ; esi = source
			mov ebx, n           ; ebx = byte count
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L1         ; too short for the aligned path: do it all bytewise
			rep movsb            ; copy one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep movsd            ; copy four bytes at a time
		L1:
			add ecx, ebx         ; ecx = remaining bytes
			rep movsb            ; copy one byte at a time
		}
		/* clang-format on */
#endif
	}
	h = io_OpenRegistryKey(key, 1);
	if (h != -1) {
		v = io_ReadRegistryDword(h, "d3_registry_version");
		if (v != 3) {
			io_CloseRegistryKey(h);
		}
		else {
			io_TryReadRegistryDword(h, "d3_screen_res_x", &cfg->res_x);
			io_TryReadRegistryDword(h, "d3_screen_res_y", &cfg->res_y);
			io_TryReadRegistryDword(h, "d3_screen_res_depth", &cfg->res_depth);
			if (io_TryReadRegistryDword(h, "d3d_windowed", &v) != 0) {
				cfg->windowed = v;
			}
			if (io_TryReadRegistryDword(h, "d3d_use_triple", &v) != 0) {
				cfg->use_triple = v;
			}
			io_TryReadRegistryDword(h, "d3_max_polys", &cfg->max_polys);
			io_TryReadRegistryDword(h, "d3_max_textures", &cfg->max_textures);
			io_TryReadRegistryDword(h, "d3d_max_mipmaps", &cfg->max_mipmaps);
			io_TryReadRegistryDword(h, "d3d_floortex_divider", &cfg->floortex_divider);
			io_TryReadRegistryDword(h, "d3d_z_buffer_depth", &cfg->z_buffer_depth);
			io_TryReadRegistryDword(h, "d3d_static_texture_fourcc", &cfg->static_tex_fourcc);
			if (io_ReadRegistryString(h, "d3io_LODMode", mode) != 0) {
				if (strcmpi(mode, "d3io_LOD_SWITCH") == 0) {
					d3_ModelDetailMode = 1;
				}
				else if (strcmpi(mode, "d3io_LOD_LOW") == 0) {
					d3_ModelDetailMode = 2;
				}
				else if (strcmpi(mode, "d3io_LOD_HIGH") == 0) {
					d3_ModelDetailMode = 4;
				}
			}
			io_TryReadRegistryFloat(h, "d3_window_width", &cfg->window_width);
			io_TryReadRegistryFloat(h, "d3_window_height", &cfg->window_height);
			io_TryReadRegistryFloat(h, "d3_window_x_offset", &cfg->window_x_offset);
			io_TryReadRegistryFloat(h, "d3_window_y_offset", &cfg->window_y_offset);
			io_TryReadRegistryFloat(h, "d3_window_near_z", &cfg->window_near_z);
			io_TryReadRegistryFloat(h, "d3_window_far_z", &cfg->window_far_z);
			io_TryReadRegistryFloat(h, "d3_window_viewdistance", &cfg->viewdistance);
			cfg->viewdistance = 0.0015625f * ((float) (unsigned int) cfg->res_x * 512.0f);
			io_CloseRegistryKey(h);
			return 1;
		}
	}
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
/* Layout scaffolding: shifts the next source object to its reference
 * VA. 0x90 filler, not reconstruction. Generated by the text lead pass. */
#pragma data_seg(".text")

#endif
