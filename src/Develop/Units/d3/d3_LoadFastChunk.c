#ifdef REBREW_GOLD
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
#else
#include "Develop/Units/d3/d3_mesh.h"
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

#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
void* vfs_OpenFastChunk(unsigned int asset_path);
#ifdef REBREW_GOLD
#define vfs_ReadDwordTL vfs_ReadDword
#else
void vfs_ReadDwordTL(void* file, void* destination);
#endif
void* d3_LoadOrReuseTexture(void* name, unsigned int style, unsigned char flags, unsigned char control);

extern char* d3_TextureBank;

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
