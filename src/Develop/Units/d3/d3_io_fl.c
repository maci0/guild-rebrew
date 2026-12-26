/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_mesh.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/Units/d3/d3_object.h"
#include <math.h>
#include <string.h>
/* clang-format on */

#define FAST_CHUNK_MODE "rb"
#define FAST_CHUNK_ROOT vfs_RootDir

#if defined(REBREW_GOLD)
/* Material count of a mesh. */
#define MESH_MATERIAL_COUNT_OFF 0x1e0
#endif

#if !defined(REBREW_GOLD)
/* Material count of a mesh. */
#define MESH_MATERIAL_COUNT_OFF 0x1e4
#endif

#if defined(REBREW_GOLD)
/* SIZE 0x20c */
typedef struct FAST_CHUNK_MESH {
	unsigned char pad_0[0x40];
	int f_40;
	int vertexCount;
	int f_48;
	int triangleCount;
	unsigned char pad_50[0x24];
	unsigned char pad_74[0x160];
	float f_1d4;
	unsigned char pad_1d8[8];
	int f_1e4;
	union {
		int s32;
		unsigned int u32;
	} f_1e8;
	unsigned char pad_1e8[0x1c];
	void* f_200;
	char f_2a0;
	unsigned char pad_209[3];
} FAST_CHUNK_MESH;

#endif

#if !defined(REBREW_GOLD)
typedef D3_MESH FAST_CHUNK_MESH;

#endif
typedef struct {
	unsigned char alpha;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char force_full_resolution : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_FAST_CHUNK_TEXTURE_STYLE;

typedef struct {
	float position[3];
	float normal[3];
} D3_FAST_CHUNK_POINT;

typedef struct {
	float uv[3][2];
	int corner[3];
	int texture_bank_index;
	int texture_index;
	float normal[3];
} D3_FAST_CHUNK_POLYGON;

typedef struct {
	char name[64];
	float position[3];
	float direction[3];
} D3_FAST_CHUNK_RECORD;

/* One slot of d3_TextureBank. */
typedef struct {
#ifdef REBREW_GOLD
	char bytes[0x80];
#else
	char bytes[0x70];
#endif
} D3_FAST_CHUNK_BANK_ENTRY;

/* One texture record of the stream, as unpacked on the stack. */
typedef struct {
	char primary_name[64];
	char fallback_name[64];
	char flagged_name[64];
	unsigned char tint_mode;
	unsigned char tint_value;
	unsigned char packed_flags;
	unsigned char flag_bit_6;
	unsigned char unused_byte;
	unsigned char flag_bit_1;
	unsigned char flag_nibble;
	unsigned char pad_c7;
	unsigned char control_high;
	unsigned char control_low;
	unsigned char pad_ca[0x16];
} D3_FAST_CHUNK_TEXTURE;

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

typedef struct Vert_d3_ComputeBoundsAndBox {
	float x;
	float y;
	float z;
	char padc[0xc];
} Vert_d3_ComputeBoundsAndBox;

/* SIZE 0x58 */
typedef struct Bone {
	char name[0x40];
	float a[3];
	float b[3];
} Bone;

/* SIZE 0x18 */
typedef struct FL_POI {
	float pos[3];
	float unbekannt[3];
} FL_POI;

/* SIZE 0x38 */
typedef struct FL_POL {
	float ecke[3][2];
	int idx[3];
	int material_tmp;
	int material;
	float normal[3];
} FL_POL;

/* SIZE 0x58 */
typedef struct FL_BONE {
	char name[0x40];
	float a[3];
	float b[3];
} FL_BONE;

/* SIZE 0xe0 - material entry. The three name blocks and the packed flag
 * bytes at 0xc0 keep offset names; their original meanings are unidentified. */
typedef struct FL_MAT {
	char str00[0x40];
	char str40[0x40];
	char str80[0x40];
	unsigned char b_c0;
	unsigned char b_c1;
	unsigned char b_c2;
	unsigned char b_c3;
	unsigned char b_c4;
	unsigned char b_c5;
	unsigned char b_c6;
	unsigned char b_c7;
	unsigned char b_c8;
	unsigned char b_c9;
	char pad_ca[2];
	float f_cc;
	float f_d0;
	float f_d4;
	float f_d8;
	float winkel;
} FL_MAT;

/* SIZE 0x198 - chunk description decoded by d3_LoadFlInfoChunks (GOLDTL 0x0044e190) */
typedef struct FL_INFO {
	char pad00[1];
	char f01;
	char pad02[0xa];
	int anzahl_mat;
	FL_MAT* mat;
	char pad14[8];
	int anzahl_pol;
	FL_POL* pol;
	char pad24[8];
	int anzahl_poi;
	FL_POI* poi;
	int anzahl_bone;
	FL_BONE bone[4];
} FL_INFO;

/* SIZE 0x2a4 (GOLD: 0x20c) - chunk object: 0x40-byte header followed by the
 * model arrays. In GOLD the material count sits 4 bytes earlier. */
typedef struct FL_OBJ {
	char kopf[0x40];
	FL_POI* poi;
	int anzahl_poi;
	FL_POL* pol;
	int anzahl_pol;
	char pad50[0x184];
	float radius;
#ifdef REBREW_GOLD
	char pad1d8[0x8];
	int anzahl_mat;
	int f1e8;
	char pad1e8[0x24];
#else
	char pad1d8[0xc];
	int anzahl_mat;
	int f1e8;
	char pad1ec[0xb8];
#endif
} FL_OBJ;

/* SIZE 0x10 */
typedef struct FL_VEC {
	float x;
	float y;
	float z;
	float w;
} FL_VEC;

int vfs_ReadData(char* buf, int size, int count, char* stream);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int vfs_ReadDwordTL(void* a, void* x);
int vfs_fseek(char* s, int off, int whence);
#endif

#if !defined(REBREW_GOLD)
int vfs_ReadDwordTL(void* stream, void* dst);
#endif

#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
int vfs_fseek(void*, int, int);
#endif
void* d3_LoadOrReuseTexture(void* name, unsigned int style, unsigned char flags, unsigned char control);
extern char* d3_TextureBank;
void d3_LoadFlInfoChunks(void*, void*);
void vfs_WriteByte(void*, unsigned char);
void vfs_WriteCString(void*, void*);
void vfs_WriteInt32(void*, int);
void vfs_WriteVec3(void*, void*);
void vfs_WriteInt(void*, int);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x0044f010 */
int vfs_SeekFastChunkOffset(char* pathOrChunkSize)
{
	char* stream;
	int local[2];
	int result;
	int marker;

	stream = vfs_Tfopen(pathOrChunkSize, "rb", vfs_RootDir);
	if (stream == 0) {
		return -1;
	}
	vfs_ReadData((char*) &local[1], 4, 1, stream);
	for (;;) {
		result = vfs_TellStream(stream);
		marker = vfs_ReadStreamToken(stream);
		if (marker == 0x2d) {
			vfs_ReadDwordTL(stream, &pathOrChunkSize);
			vfs_ReadDwordTL(stream, &local[0]);
			if (local[0] == 0xfab50005) {
				CloseVfsStream(stream);
				return result;
			}
			vfs_fseek(stream, (int) (pathOrChunkSize - 4), 1);
		}
		else if (marker == 0x2b) {
			CloseVfsStream(stream);
			return -1;
		}
		else {
			vfs_ReadDwordTL(stream, &pathOrChunkSize);
			vfs_fseek(stream, (int) pathOrChunkSize, 1);
		}
	}
}

#endif
#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
/* ADDRESS: GOLDDETL 0x00444d00 */
/* ADDRESS: GOLDDE 0x004506f0 */
char d3_CheckVfsHeaderFlag(char* name)
{
	int v;
	int magic;
	char c;
	char ok;
	void* h;

	ok = 1;
	h = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (h != 0) {
		vfs_ReadData((char*) &magic, 4, 1, h);
		vfs_ReadByte(h, &c);
		vfs_ReadDwordTL(h, &v);
		vfs_ReadByte(h, &c);
		vfs_ReadDwordTL(h, &v);
		vfs_ReadByte(h, &c);
		if (c == 2) {
			vfs_ReadByte(h, &c);
			if ((c & 2) == 2) {
				ok = 0;
			}
		}
		CloseVfsStream(h);
	}
	return ok;
}
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

#if defined(REBREW_GOLD)
/* GOLD 0x4507dc/0x4507e7/0x45081a call 0x4011d0 (vfs_ReadDword), not 0x4011f0. */
#define vfs_ReadDwordTL vfs_ReadDword
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define vfs_fseek ((int (*)(void*, int, int)) vfs_fseek)
#endif
/* ADDRESS: GOLDDETL 0x00444db0 */
/* ADDRESS: GOLDDE 0x004507a0 */
void* vfs_OpenFastChunk(char* asset_path)
{
	int file_header_dword;
	int chunk_id;
	int chunk_payload_size;
	int stream_token;
	void* stream;

	stream = vfs_Tfopen(asset_path, FAST_CHUNK_MODE, FAST_CHUNK_ROOT);
	if (stream == 0) {
		return 0;
	}
	vfs_ReadData((char*) &file_header_dword, 4, 1, stream);
	for (;;) {
		stream_token = vfs_ReadStreamToken(stream);
		if (stream_token == 0x2d) {
			vfs_ReadDwordTL(stream, &chunk_payload_size);
			vfs_ReadDwordTL(stream, &chunk_id);
			if (chunk_id == 0xfab50005) {
				return stream;
			}
			vfs_fseek(stream, chunk_payload_size - 4, 1);
		}
		else {
			if (stream_token == 0x2b) {
				CloseVfsStream(stream);
				return 0;
			}
			vfs_ReadDwordTL(stream, &chunk_payload_size);
			vfs_fseek(stream, chunk_payload_size, 1);
		}
	}
}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef vfs_fseek
#endif
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

#if defined(REBREW_GOLD)
#define vfs_ReadDwordTL vfs_ReadDword
#endif
#if !defined(REBREW_GOLD)
#define vfs_ReadDwordTL ((void (*)(void*, void*)) vfs_ReadDwordTL)
#endif
/* ADDRESS: GOLDTL 0x0044f250 */
/* ADDRESS: GOLD 0x00450850 */
/* ADDRESS: GOLDDE 0x00450860 */
/* ADDRESS: GOLDDETL 0x00444e70 */
int d3_LoadFastChunk(
	unsigned int chunkPath,
	unsigned int chunkName,
	int texture_name_table,
	int texture_name_stride,
	int texture_name_count
)
{
	FAST_CHUNK_MESH* chunk;
	void* inputStream;
	int i;
	int j;
	int count;
	unsigned char compact_texture_index;
	float vec[4];
	D3_FAST_CHUNK_TEXTURE texture;
	D3_FAST_CHUNK_TEXTURE_STYLE texture_tint;
	unsigned char uses_shared_texture_names;

	chunk = 0;
	uses_shared_texture_names = 0;
	inputStream = vfs_OpenFastChunk(chunkPath);
	if (inputStream != 0) {
		chunk = m_alloc(sizeof(FAST_CHUNK_MESH), "d3_io_fl:LoadFastChunk(obj)");
		strncpy((char*) chunk, (char*) chunkName, 0x3f);
		vfs_ReadDwordTL(inputStream, &chunk->f_1e4);
		vfs_ReadDwordTL(inputStream, &chunk->vertexCount);
		vfs_ReadDwordTL(inputStream, &chunk->triangleCount);
		if (chunk->vertexCount > 0) {
			chunk->f_40 = (int) m_alloc((chunk->vertexCount + 8) * 0x18, "d3_io_fl:LoadFastChunk(poi)");
			for (i = 0; i < chunk->vertexCount + 8; i++) {
				vfs_ReadVec3(inputStream, ((D3_FAST_CHUNK_POINT*) chunk->f_40)[i].position);
				vfs_ReadVec3(inputStream, ((D3_FAST_CHUNK_POINT*) chunk->f_40)[i].normal);
			}
		}
		vfs_ReadDword(inputStream, &chunk->f_1d4);
		chunk->f_48 = (int) m_alloc(chunk->triangleCount * 0x38, "d3_io_fl:LoadFastChunk(pol)");
		for (j = 0; j < chunk->triangleCount; j++) {
			vfs_ReadDwordTL(inputStream, &((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].corner[0]);
			vfs_ReadDwordTL(inputStream, &((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].corner[1]);
			vfs_ReadDwordTL(inputStream, &((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].corner[2]);
			vfs_ReadVec3(inputStream, vec);
			((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].uv[0][0] = vec[0];
			((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].uv[1][0] = vec[1];
			((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].uv[2][0] = vec[2];
			vfs_ReadVec3(inputStream, vec);
			((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].uv[0][1] = vec[0];
			((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].uv[1][1] = vec[1];
			((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].uv[2][1] = vec[2];
			vfs_ReadVec3(inputStream, ((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].normal);
			((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].texture_bank_index = -1;
			if (chunk->f_1e4 > 0xfe) {
				vfs_ReadDwordTL(inputStream, &((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].texture_index);
			}
			else {
				vfs_ReadByte(inputStream, &compact_texture_index);
				if (compact_texture_index == 0xff) {
					((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].texture_index = -1;
				}
				else {
					((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].texture_index = compact_texture_index;
				}
			}
		}
		if (texture_name_table != 0 && texture_name_stride > 0 && texture_name_count == chunk->f_1e4) {
			chunk->f_1e8.s32 = texture_name_stride;
			chunk->f_200 = (void*) texture_name_table;
			uses_shared_texture_names = 1;
		}
		else {
			chunk->f_1e8.s32 = 1;
			chunk->f_200 = m_alloc(chunk->f_1e4 * 64, "d3_io_fl:LoadFastChunk(texset)");
		}
		for (i = 0; i < chunk->f_1e4; i++) {
			char* loaded_texture;
			char* source;
			char* target;
			char c;

			vfs_ReadCString(inputStream, texture.primary_name);
			vfs_ReadCString(inputStream, texture.flagged_name);
			vfs_ReadCString(inputStream, texture.fallback_name);
			vfs_ReadByte(inputStream, &texture.tint_mode);
			vfs_ReadByte(inputStream, &texture.tint_value);
			vfs_ReadByte(inputStream, &texture.packed_flags);
			vfs_ReadByte(inputStream, &texture.unused_byte);
			vfs_ReadByte(inputStream, &texture.control_high);
			vfs_ReadByte(inputStream, &texture.control_low);
			*(unsigned int*) &texture_tint = 0;
			texture_tint.alpha = 0xff;
			if (texture.tint_mode > 0) {
				texture_tint.alpha = texture.tint_value;
				if (texture.tint_mode == 2) {
					texture_tint.c0 = 1;
				}
			}
			texture.flag_bit_1 = (texture.packed_flags >> 1) & 1;
			texture_tint.force_full_resolution = texture.packed_flags & 1;
			texture.flag_nibble = (texture.packed_flags >> 2) & 0xf;
			texture.flag_bit_6 = (texture.packed_flags >> 6) & 1;
			if (texture.flagged_name[0] != 0) {
				if (!uses_shared_texture_names) {
					source = texture.flagged_name;
					target = ((char (*)[64]) chunk->f_200)[i];
					do {
						c = *source++;
						*target++ = c;
					} while (c != 0);
				}
				loaded_texture = d3_LoadOrReuseTexture(
					((char (*)[64]) chunk->f_200)[i],
					*(unsigned int*) &texture_tint,
					(unsigned char) ((((texture.flag_bit_6 << 4 | texture.flag_nibble) << 1 | texture.flag_bit_1)
									  << 1) |
									 1),
					(unsigned char) (texture.control_high << 4 | texture.control_low)
				);
			}
			else if (texture.primary_name[0] != 0) {
				if (!uses_shared_texture_names) {
					source = texture.primary_name;
					target = ((char (*)[64]) chunk->f_200)[i];
					do {
						c = *source++;
						*target++ = c;
					} while (c != 0);
				}
				loaded_texture = d3_LoadOrReuseTexture(
					((char (*)[64]) chunk->f_200)[i],
					*(unsigned int*) &texture_tint,
					(unsigned char) (((texture.flag_bit_6 << 4 | texture.flag_nibble) << 1 | texture.flag_bit_1) << 1),
					(unsigned char) (texture.control_high << 4 | texture.control_low)
				);
			}
			else if (texture.fallback_name[0] != 0) {
				if (!uses_shared_texture_names) {
					source = texture.fallback_name;
					target = ((char (*)[64]) chunk->f_200)[i];
					do {
						c = *source++;
						*target++ = c;
					} while (c != 0);
				}
			}
			if (loaded_texture != 0) {
				count = (D3_FAST_CHUNK_BANK_ENTRY*) loaded_texture - (D3_FAST_CHUNK_BANK_ENTRY*) d3_TextureBank;
			}
			else {
				count = -1;
			}
			for (j = 0; j < chunk->triangleCount; j++) {
				int texture_index;

				texture_index = ((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].texture_index;
				if (texture_index == i) {
					((D3_FAST_CHUNK_POLYGON*) chunk->f_48)[j].texture_bank_index = count;
				}
			}
		}
		vfs_ReadDwordTL(inputStream, &count);
		chunk->f_2a0 = (char) count;
		for (j = 0; j < count; j++) {
			vfs_ReadCString(inputStream, ((D3_FAST_CHUNK_RECORD*) chunk->pad_74)[j].name);
			vfs_ReadVec3(inputStream, ((D3_FAST_CHUNK_RECORD*) chunk->pad_74)[j].position);
			vfs_ReadVec3(inputStream, ((D3_FAST_CHUNK_RECORD*) chunk->pad_74)[j].direction);
		}
		CloseVfsStream(inputStream);
	}
	return (int) chunk;
}
#if !defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif
#if defined(REBREW_GOLD)
#undef vfs_ReadDwordTL
#endif

/* ADDRESS: GOLDTL 0x0044f7e0 */
/* ADDRESS: GOLDDETL 0x00445400 */
/* ADDRESS: GOLDDE 0x00450dc0 */
void d3_CalculateMeshNormals(char* m)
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

/* SIZE 0x18 */
/* Stores the bounding radius of o's vertices at 0x1d4 and appends the eight
 * corners of their bounding box after the last vertex. */
/* ADDRESS: GOLDTL 0x0044f8e0 */
/* ADDRESS: GOLDDETL 0x00445500 */
/* ADDRESS: GOLDDE 0x00450ec0 */
void d3_ComputeBoundsAndBox(D3_MESH* o)
{
	float bb[6];
	float r;
	float d;
	Vert_d3_ComputeBoundsAndBox* v;
	int i;

	r = 0.0f;
	for (i = 0; i < o->vertexCount; i++) {
		v = &(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[i];
		d = sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
		if (d > r) {
			r = d;
		}
	}
	o->f_1d4 = r;
	if (o->vertexCount <= 0) {
		return;
	}
	for (i = 0; i < 6; i++) {
		if (i & 1) {
			bb[i] = -1e10f;
		}
		else {
			bb[i] = 1e10f;
		}
	}
	for (i = 0; i < o->vertexCount; i++) {
		v = &(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[i];
		if (v->x < bb[0]) {
			bb[0] = v->x;
		}
		if (v->x > bb[1]) {
			bb[1] = v->x;
		}
		if (v->y < bb[2]) {
			bb[2] = v->y;
		}
		if (v->y > bb[3]) {
			bb[3] = v->y;
		}
		if (v->z < bb[4]) {
			bb[4] = v->z;
		}
		if (v->z > bb[5]) {
			bb[5] = v->z;
		}
	}
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount].x = bb[0];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount].y = bb[2];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount].z = bb[4];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 1].x = bb[1];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 1].y = bb[2];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 1].z = bb[4];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 2].x = bb[0];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 2].y = bb[3];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 2].z = bb[4];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 3].x = bb[1];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 3].y = bb[3];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 3].z = bb[4];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 4].x = bb[0];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 4].y = bb[2];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 4].z = bb[5];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 5].x = bb[1];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 5].y = bb[2];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 5].z = bb[5];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 6].x = bb[0];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 6].y = bb[3];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 6].z = bb[5];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 7].x = bb[1];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 7].y = bb[3];
	(*(Vert_d3_ComputeBoundsAndBox**) (((char*) o) + 0x40))[o->vertexCount + 7].z = bb[5];
}

/* ADDRESS: GOLDDETL 0x004457c0 */
/* ADDRESS: GOLDDE 0x00451180 */
int d3_CalcMeshBinarySize(char* mesh, char* obj)
{
	int sz;
	int n;
	int i;
	char* p;
	char* q;

	sz = 0x18;
	if (*(int*) (mesh + 0x44) > 0) {
		sz = (*(int*) (mesh + 0x44) * 3 + 0x1b) * 8;
	}
	n = *(int*) (mesh + MESH_MATERIAL_COUNT_OFF);
	if (n > 0xfe) {
		sz += *(int*) (mesh + 0x4c) * 52;
	}
	else {
		sz += *(int*) (mesh + 0x4c) * 49;
	}
	sz += n * 6;
	if (n > 0) {
		p = *(char**) (obj + 0x10);
		q = p + 0x40;
		for (i = 0; i < n; i++) {
			sz += strlen(p) + strlen(q) + strlen(q + 0x40) + 3;
			p += 0xe0;
			q += 0xe0;
		}
	}
	n = *(int*) (obj + 0x34);
	sz += n * 24;
	for (i = 0; i < n; i++) {
		sz += strlen(((Bone*) (obj + 0x38))[i].name) + 1;
	}
	return sz;
}

#pragma optimize("y", off)
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#define vfs_fseek ((int (*)(char*, int, int)) vfs_fseek)
#endif
/* ADDRESS: GOLD 0x00451240 */
/* ADDRESS: GOLDTL 0x0044fc70 */
/* ADDRESS: GOLDDETL 0x00445890 */
/* ADDRESS: GOLDDE 0x00451250 */
void d3_AddFLChunk(char* name, char flag)
{
	FL_INFO info;
	char pfad[0x100];
	FL_OBJ* obj;
	void* stream;
	char* marker;
	FL_MAT* tmpmat;
	int i;
	int j;
	int k;
	int n;
	int material;
	int len;
	char* buf;
	float cosa;
	float sina;
	float cosb;
	float sinb;
	float x1;
	float z1;

	strcpy(pfad, name);
	{
		int block_count = sizeof(info);
		void* block_dst = &info;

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
        jle short L_tail_info ; too short for the aligned path: do it all bytewise
        rep stosb             ; fill one byte at a time
        mov ecx, ebx          ; ecx = bytes after the head
        and ebx, 3            ; ebx = tail bytes
        shr ecx, 2            ; ecx = whole dwords
        rep stosd             ; fill four bytes at a time
    L_tail_info:
        add ecx, ebx          ; ecx = remaining bytes
        rep stosb             ; fill one byte at a time
	}
	/* clang-format on */
#endif
	}
	stream = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (stream == 0) {
		return;
	}
	d3_LoadFlInfoChunks(stream, &info);
	if (info.anzahl_pol > 0 && info.anzahl_poi > 0) {
		obj = m_alloc(sizeof(FL_OBJ), "d3_io_fl:AddFLChunk(obj)");
		if (info.f01 == 0 && flag != 0) {
			for (i = 0; i < info.anzahl_poi; i++) {
				for (j = 0; j < info.anzahl_poi;) {
					if (i != j && CompareVector3WithinTolerance(info.poi[i].pos, info.poi[j].pos, 0.001f)) {
						for (k = 0; k < info.anzahl_pol; k++) {
							for (n = 0; n < 3; n++) {
								if (info.pol[k].idx[n] == j) {
									info.pol[k].idx[n] = i;
								}
								else if (info.pol[k].idx[n] > j) {
									info.pol[k].idx[n]--;
								}
							}
						}
						info.anzahl_poi--;
						memmove(&info.poi[j], &info.poi[j + 1], (info.anzahl_poi - j) * sizeof(FL_POI));
					}
					else {
						j++;
					}
				}
			}
		}
		obj->anzahl_poi = info.anzahl_poi;
		obj->poi = m_alloc((info.anzahl_poi * 3 + 0x18) * 8, "d3_io_fs:AddFLChunk(poi)");
		sina = sin(-1.5707963705062866);
		cosa = cos(-1.5707963705062866);
		sinb = sin(3.1415927410125732);
		cosb = cos(3.1415927410125732);
		for (i = 0; i < obj->anzahl_poi; i++) {
			float v[4];
			FL_VEC rot;

			v[0] = info.poi[i].pos[0];
			v[1] = cosa * info.poi[i].pos[1] - sina * info.poi[i].pos[2];
			v[2] = cosa * info.poi[i].pos[2] + sina * info.poi[i].pos[1];
			rot.x = v[0] * cosb + v[2] * sinb;
			rot.y = v[1];
			rot.z = v[2] * cosb - v[0] * sinb;
			rot.x = rot.x * -1.0;
			obj->poi[i].pos[0] = (float) (rot.x * cosb) + rot.z * sinb;
			obj->poi[i].pos[1] = rot.y;
			obj->poi[i].pos[2] = rot.z * cosb - rot.x * sinb;
		}
		if (info.anzahl_mat > 0) {
			marker = m_alloc(info.anzahl_mat, "d3_io_fs:RemoveDoubleMaterials");
			for (j = 0; j < info.anzahl_mat; j++) {
				if (marker[j] == 0) {
					marker[j] = 1;
					for (i = j + 1; i < info.anzahl_mat; i++) {
						if (memcmp(&info.mat[j], &info.mat[i], sizeof(FL_MAT)) == 0) {
							for (n = 0; n < info.anzahl_pol; n++) {
								if (info.pol[n].material == i) {
									info.pol[n].material = j;
								}
							}
							marker[i] = 1;
						}
					}
				}
			}
#define block_dst marker
#define block_count info.anzahl_mat

#ifdef NOASM
			{
				char* fill_dst_ = (char*) (block_dst);
				int fill_len_ = (int) (block_count);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
	__asm {
        mov edi, block_dst      ; edi = destination
        mov ebx, block_count    ; ebx = byte count
        xor eax, eax            ; fill value 0
        lea ecx, [edi+edi*2]    ; ecx = 3 * destination
        and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
        sub ebx, ecx            ; bytes left after the head
        jle short L_tail_marker ; too short for the aligned path: do it all bytewise
        rep stosb               ; fill one byte at a time
        mov ecx, ebx            ; ecx = bytes after the head
        and ebx, 3              ; ebx = tail bytes
        shr ecx, 2              ; ecx = whole dwords
        rep stosd               ; fill four bytes at a time
    L_tail_marker:
        add ecx, ebx            ; ecx = remaining bytes
        rep stosb               ; fill one byte at a time
	}
	/* clang-format on */
#endif
#undef block_dst
#undef block_count
			k = info.anzahl_mat;
			for (i = 0; i < info.anzahl_pol; i++) {
				if (info.pol[i].material >= 0) {
					marker[info.pol[i].material] = 1;
				}
			}
			for (i = 0; i < k;) {
				if (marker[i] == 0) {
					for (n = 0; n < info.anzahl_pol; n++) {
						if (info.pol[n].material > i) {
							info.pol[n].material--;
						}
					}
					k--;
					memmove(&info.mat[i], &info.mat[i + 1], (k - i) * sizeof(FL_MAT));
					memmove(&marker[i], &marker[i + 1], k - i);
				}
				else {
					i++;
				}
			}
			info.anzahl_mat = k;
			m_FreeTracked(marker);
		}
		obj->anzahl_pol = info.anzahl_pol;
		obj->pol = m_alloc(info.anzahl_pol * 0x38, "d3_io_fs:AddFLChunk(pol)");
		{
			int block_count = obj->anzahl_pol * sizeof(FL_POL);
			void* block_dst = obj->pol;
#define block_src info.pol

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
		marker = m_alloc(info.anzahl_mat, "d3_io_fs:Materials(bool)");
		tmpmat = m_alloc(info.anzahl_mat * 0xe0, "d3_io_fs:TempMat[ReOrder]");
		{
			int block_count = info.anzahl_mat * sizeof(FL_MAT);
#define block_src info.mat
#define block_dst tmpmat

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
		j = 0;
		for (i = 0; i < obj->anzahl_pol; i++) {
			k = info.pol[i].material;
			if (k <= -1 || marker[k] != 0) {
				continue;
			}
			marker[k] = 1;
			for (n = 0; n < obj->anzahl_pol; n++) {
				if (info.pol[n].material == k) {
					obj->pol[n].material = j;
				}
			}
			{
				int block_count = sizeof(FL_MAT);
				void* block_src = &tmpmat[k];
				void* block_dst = &info.mat[j];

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
			j++;
		}
		m_FreeTracked(tmpmat);
		m_FreeTracked(marker);
		for (i = 0; i < obj->anzahl_pol; i++) {
			material = obj->pol[i].material;
			if (material < 0) {
				continue;
			}
			for (n = 0; n < 3; n++) {
				float c;
				float s;
				float w;
				float c2;
				float s2;
				float u;
				float v;

				u = obj->pol[i].ecke[n][0];
				x1 = u * info.mat[material].f_cc + 0.5f - info.mat[material].f_cc * 0.5f;
				v = obj->pol[i].ecke[n][1];
				z1 = v * info.mat[material].f_d0 + 0.5f - info.mat[material].f_d0 * 0.5f;
				c = cos(info.mat[material].winkel);
				s = sin(info.mat[material].winkel);
				obj->pol[i].ecke[n][0] = c * x1 - s * z1 + info.mat[material].f_d4;
				w = info.mat[material].winkel + 3.1415927f;
				c2 = cos(w);
				s2 = sin(w);
				obj->pol[i].ecke[n][1] = c2 * z1 + s2 * x1 + info.mat[material].f_d8;
			}
		}
		obj->anzahl_mat = info.anzahl_mat;
		obj->f1e8 = 0;
		d3_ComputeBoundsAndBox((char*) obj);
		d3_CalculateMeshNormals((char*) obj);
		len = 1;
	}
	else {
		CloseVfsStream(stream);
		len = 0;
	}
	if (len == 0) {
		return;
	}
	len = vfs_TellStream(stream);
	vfs_fseek(stream, 0, 0);
	buf = m_alloc(len, "d3_io_fl:NotMyChunkBufferStart");
	vfs_ReadData(buf, len, 1, stream);
	CloseVfsStream(stream);
	stream = vfs_Tfopen(pfad, "wb", vfs_RootDir);
	vfs_fwrite(buf, len, 1, stream);
	m_FreeTracked(buf);
	vfs_WriteByte(stream, 0x2d);
	vfs_WriteInt(stream, d3_CalcMeshBinarySize((char*) obj, (char*) &info));
	vfs_WriteInt(stream, 0xfab50005);
	vfs_WriteInt(stream, obj->anzahl_mat);
	vfs_WriteInt(stream, obj->anzahl_poi);
	vfs_WriteInt(stream, obj->anzahl_pol);
	if (obj->anzahl_poi > 0) {
		for (i = 0; i < obj->anzahl_poi + 8; i++) {
			vfs_WriteVec3(stream, obj->poi[i].pos);
			vfs_WriteVec3(stream, obj->poi[i].unbekannt);
		}
	}
#ifdef REBREW_GOLD
	vfs_WriteInt(stream, *(int*) &obj->radius);
#else
	vfs_WriteInt32(stream, *(int*) &obj->radius);
#endif
	for (i = 0; i < obj->anzahl_pol; i++) {
		FL_VEC tmp;

		vfs_WriteInt(stream, obj->pol[i].idx[0]);
		vfs_WriteInt(stream, obj->pol[i].idx[1]);
		vfs_WriteInt(stream, obj->pol[i].idx[2]);
		tmp.x = obj->pol[i].ecke[0][0];
		tmp.y = obj->pol[i].ecke[1][0];
		tmp.z = obj->pol[i].ecke[2][0];
		vfs_WriteVec3(stream, &tmp);
		tmp.x = obj->pol[i].ecke[0][1];
		tmp.y = obj->pol[i].ecke[1][1];
		tmp.z = obj->pol[i].ecke[2][1];
		vfs_WriteVec3(stream, &tmp);
		vfs_WriteVec3(stream, obj->pol[i].normal);
		if (obj->anzahl_mat > 0xfe) {
			vfs_WriteInt(stream, obj->pol[i].material);
		}
		else {
			if (obj->pol[i].material == -1) {
				vfs_WriteByte(stream, 0xff);
			}
			else {
				vfs_WriteByte(stream, obj->pol[i].material);
			}
		}
	}
	for (i = 0; i < obj->anzahl_mat; i++) {
		vfs_WriteCString(stream, info.mat[i].str00);
		vfs_WriteCString(stream, info.mat[i].str80);
		vfs_WriteCString(stream, info.mat[i].str40);
		vfs_WriteByte(stream, info.mat[i].b_c0);
		vfs_WriteByte(stream, info.mat[i].b_c1);
		vfs_WriteByte(
			stream,
			(((((info.mat[i].b_c3 << 4) | info.mat[i].b_c6) << 1) | info.mat[i].b_c5) << 1 | info.mat[i].b_c2)
		);
		vfs_WriteByte(stream, ((info.mat[i].b_c7 & 0xfe) | info.mat[i].b_c4));
		vfs_WriteByte(stream, info.mat[i].b_c8);
		vfs_WriteByte(stream, info.mat[i].b_c9);
	}
	vfs_WriteInt(stream, info.anzahl_bone);
	for (i = 0; i < info.anzahl_bone; i++) {
		vfs_WriteCString(stream, info.bone[i].name);
		vfs_WriteVec3(stream, info.bone[i].a);
		vfs_WriteVec3(stream, info.bone[i].b);
	}
	vfs_WriteByte(stream, 0x2f);
	vfs_TellStream(stream);
	CloseVfsStream(stream);
	if (info.anzahl_mat > 0 && info.mat != 0) {
		m_FreeTracked(info.mat);
		info.mat = 0;
	}
	if (obj->anzahl_pol > 0 && obj->pol != 0) {
		m_FreeTracked(obj->pol);
		obj->pol = 0;
	}
	if (info.anzahl_pol > 0 && info.pol != 0) {
		m_FreeTracked(info.pol);
		info.pol = 0;
	}
	if (obj->anzahl_poi > 0 && obj->poi != 0) {
		m_FreeTracked(obj->poi);
		obj->poi = 0;
	}
	if (info.anzahl_poi > 0 && info.poi != 0) {
		m_FreeTracked(info.poi);
		info.poi = 0;
	}
	m_FreeTracked(obj);
}
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
#undef vfs_fseek
#endif
#pragma optimize("", on)
