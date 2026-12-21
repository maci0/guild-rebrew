#include "Develop/Units/d3/d3_mesh.h"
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
void vfs_ReadDwordTL(void* file, void* destination);
void* d3_LoadOrReuseTexture(void* name, D3_FAST_CHUNK_TEXTURE_STYLE style, unsigned int flags, unsigned int control);

extern char* d3_TextureBank;

/* ADDRESS: GOLDTL 0x0044f250 */
/* ADDRESS: GOLDDETL 0x00444e70 */
int d3_LoadFastChunk(
	unsigned int chunkPath,
	unsigned int chunkName,
	int texture_name_table,
	int texture_name_stride,
	int texture_name_count
)
{
	D3_MESH* chunk;
	void* inputStream;
	int record_offset_or_address;
	int triangle_or_record_index;
	int texture_bank_index_or_record_count;
	int vertex_or_texture_index;
	int triangle_byte_offset;
	unsigned int compact_texture_index;
	char uv_component_or_primary_texture_name[64];
	char fallback_texture_name[64];
	char flagged_texture_name[64];
	unsigned char tint_mode;
	unsigned char tint_value;
	unsigned char packed_texture_flags;
	unsigned int unused_texture_byte;
	unsigned char secondary_flags_high_bits;
	unsigned char secondary_flags_low_byte[31];
	D3_FAST_CHUNK_TEXTURE_STYLE texture_tint;
	unsigned char texture_load_flags;
	unsigned char low_flag_bit_or_secondary_flags;
	unsigned char texture_flag_nibble;
	unsigned char uses_shared_texture_names;
	char* loaded_texture;
	char* copy_source_or_triangle_record;
	char* name_write_cursor;

	chunk = 0;
	uses_shared_texture_names = 0;
	inputStream = vfs_OpenFastChunk(chunkPath);
	if (inputStream != 0) {
		chunk = m_alloc(0x2a4, "d3_io_fl:LoadFastChunk(obj)");
		strncpy((char*) chunk, (char*) chunkName, 0x3f);
		vfs_ReadDwordTL(inputStream, ((unsigned char*) chunk) + 0x1e4);
		vfs_ReadDwordTL(inputStream, ((unsigned char*) chunk) + 0x44);
		vfs_ReadDwordTL(inputStream, ((unsigned char*) chunk) + 0x4c);
		if (chunk->vertexCount > 0) {
			*(unsigned int*) (((unsigned char*) chunk) + 0x40) =
				(unsigned int) m_alloc((chunk->vertexCount * 3 + 0x18) * 8, "d3_io_fl:LoadFastChunk(pol)");
			vertex_or_texture_index = 0;
			record_offset_or_address = 0;
			if (chunk->vertexCount + 8 > 0) {
				do {
					vfs_ReadVec3(inputStream, (void*) (chunk->f_40 + record_offset_or_address));
					vfs_ReadVec3(inputStream, (void*) (chunk->f_40 + record_offset_or_address + 0xc));
					vertex_or_texture_index += 1;
					record_offset_or_address += 0x18;
				} while (vertex_or_texture_index < chunk->vertexCount + 8);
			}
		}
		vfs_ReadDword(inputStream, ((unsigned char*) chunk) + 0x1d4);
		triangle_or_record_index = chunk->triangleCount;
		*(unsigned int*) (((unsigned char*) chunk) + 0x48) =
			(unsigned int) m_alloc(triangle_or_record_index * 0x38, "d3_io_fl:LoadFastChunk(poi)");
		triangle_or_record_index = 0;
		if (chunk->triangleCount > 0) {
			do {
				record_offset_or_address = triangle_or_record_index * 0x38;
				vfs_ReadDwordTL(inputStream, (void*) (record_offset_or_address + 0x18 + chunk->f_48));
				vfs_ReadDwordTL(inputStream, (void*) (record_offset_or_address + 0x1c + chunk->f_48));
				vfs_ReadDwordTL(inputStream, (void*) (record_offset_or_address + 0x20 + chunk->f_48));
				vfs_ReadVec3(inputStream, uv_component_or_primary_texture_name);
				*(float*) (record_offset_or_address + chunk->f_48) = *(float*) uv_component_or_primary_texture_name;
				*(float*) (record_offset_or_address + 8 + chunk->f_48) =
					*(float*) (uv_component_or_primary_texture_name + 8);
				*(float*) (record_offset_or_address + 0x10 + chunk->f_48) =
					*(float*) (uv_component_or_primary_texture_name + 0x10);
				vfs_ReadVec3(inputStream, uv_component_or_primary_texture_name);
				*(float*) (record_offset_or_address + 4 + chunk->f_48) = *(float*) uv_component_or_primary_texture_name;
				*(float*) (record_offset_or_address + 0xc + chunk->f_48) =
					*(float*) (uv_component_or_primary_texture_name + 8);
				*(float*) (record_offset_or_address + 0x14 + chunk->f_48) =
					*(float*) (uv_component_or_primary_texture_name + 0x10);
				vfs_ReadVec3(inputStream, (void*) (record_offset_or_address + 0x2c + chunk->f_48));
				*(unsigned int*) (record_offset_or_address + 0x24 + chunk->f_48) = 0xffffffff;
				if (chunk->f_1e4 > 0xfe) {
					vfs_ReadDwordTL(inputStream, (void*) (record_offset_or_address + 0x28 + chunk->f_48));
				}
				else {
					vfs_ReadByte(inputStream, &compact_texture_index);
					if ((unsigned char) compact_texture_index == 0xff) {
						*(unsigned int*) (record_offset_or_address + 0x28 + chunk->f_48) = 0xffffffff;
					}
					else {
						*(unsigned int*) (record_offset_or_address + 0x28 + chunk->f_48) =
							(unsigned char) compact_texture_index;
					}
				}
				triangle_or_record_index += 1;
			} while (triangle_or_record_index < chunk->triangleCount);
		}
		vertex_or_texture_index = 0;
		record_offset_or_address = vertex_or_texture_index;
		if ((texture_name_table != vertex_or_texture_index) && (texture_name_stride > vertex_or_texture_index) &&
			(texture_name_count == chunk->f_1e4)) {
			chunk->f_1e8.s32 = texture_name_stride;
			chunk->f_200 = (void*) texture_name_table;
			uses_shared_texture_names = 1;
		}
		else {
			chunk->f_1e8.u32 = 1;
			chunk->f_200 = m_alloc(chunk->f_1e4 << 6, "d3_io_fl:LoadFastChunk(texset)");
		}
		vertex_or_texture_index = 0;
		if (chunk->f_1e4 > 0) {
			loaded_texture = (char*) compact_texture_index;
			do {
				vfs_ReadCString(inputStream, uv_component_or_primary_texture_name);
				vfs_ReadCString(inputStream, flagged_texture_name);
				vfs_ReadCString(inputStream, fallback_texture_name);
				vfs_ReadByte(inputStream, &tint_mode);
				vfs_ReadByte(inputStream, &tint_value);
				vfs_ReadByte(inputStream, &packed_texture_flags);
				vfs_ReadByte(inputStream, &unused_texture_byte);
				vfs_ReadByte(inputStream, &secondary_flags_high_bits);
				vfs_ReadByte(inputStream, secondary_flags_low_byte);
				*(unsigned int*) &texture_tint = 0;
				texture_tint.alpha = 0xff;
				if (tint_mode > 0) {
					texture_tint.alpha = tint_value;
					if (tint_mode == 2) {
						texture_tint.c0 = 1;
					}
				}
				texture_tint.force_full_resolution = packed_texture_flags & 1;
				low_flag_bit_or_secondary_flags = (packed_texture_flags >> 1) & 1;
				texture_flag_nibble = (packed_texture_flags >> 2) & 0xf;
				texture_load_flags = (packed_texture_flags >> 6) & 1;
				texture_load_flags = (unsigned char) (((texture_load_flags << 4) | texture_flag_nibble) << 1 |
													  low_flag_bit_or_secondary_flags);
				texture_load_flags = (unsigned char) (texture_load_flags << 1);
				low_flag_bit_or_secondary_flags = (secondary_flags_high_bits << 4) | secondary_flags_low_byte[0];
				if (flagged_texture_name[0] != 0) {
					if (!uses_shared_texture_names) {
						copy_source_or_triangle_record = flagged_texture_name;
						name_write_cursor = (char*) ((int) chunk->f_200 + record_offset_or_address);
						while (*name_write_cursor++ = *copy_source_or_triangle_record++)
							;
					}
					loaded_texture = d3_LoadOrReuseTexture(
						(void*) ((int) chunk->f_200 + record_offset_or_address),
						texture_tint,
						(unsigned char) (texture_load_flags | 1),
						(unsigned char) low_flag_bit_or_secondary_flags
					);
				}
				else if (uv_component_or_primary_texture_name[0] != 0) {
					if (!uses_shared_texture_names) {
						copy_source_or_triangle_record = uv_component_or_primary_texture_name;
						name_write_cursor = (char*) ((int) chunk->f_200 + record_offset_or_address);
						while (*name_write_cursor++ = *copy_source_or_triangle_record++)
							;
					}
					loaded_texture = d3_LoadOrReuseTexture(
						(void*) ((int) chunk->f_200 + record_offset_or_address),
						texture_tint,
						(unsigned char) texture_load_flags,
						(unsigned char) low_flag_bit_or_secondary_flags
					);
				}
				else if ((fallback_texture_name[0] != 0) && (!uses_shared_texture_names)) {
					copy_source_or_triangle_record = fallback_texture_name;
					name_write_cursor = (char*) ((int) chunk->f_200 + record_offset_or_address);
					while (*name_write_cursor++ = *copy_source_or_triangle_record++)
						;
				}
				if (loaded_texture != 0) {
					texture_bank_index_or_record_count = (loaded_texture - d3_TextureBank) / 0x70;
				}
				else {
					texture_bank_index_or_record_count = -1;
				}
				triangle_or_record_index = 0;
				if (chunk->triangleCount > 0) {
					triangle_byte_offset = 0;
					do {
						copy_source_or_triangle_record = (char*) (chunk->f_48 + triangle_byte_offset);
						if (vertex_or_texture_index == *(int*) (copy_source_or_triangle_record + 0x28)) {
							*(int*) (copy_source_or_triangle_record + 0x24) = texture_bank_index_or_record_count;
						}
						triangle_or_record_index += 1;
						triangle_byte_offset += 0x38;
					} while (triangle_or_record_index < chunk->triangleCount);
				}
				vertex_or_texture_index += 1;
				record_offset_or_address += 0x40;
			} while (vertex_or_texture_index < chunk->f_1e4);
		}
		vfs_ReadDwordTL(inputStream, &texture_bank_index_or_record_count);
		chunk->f_2a0 = (texture_bank_index_or_record_count & 0xff);
		triangle_or_record_index = 0;
		if (texture_bank_index_or_record_count > 0) {
			record_offset_or_address = (int) (((unsigned char*) chunk) + 0xb4);
			do {
				vfs_ReadCString(inputStream, (char*) (record_offset_or_address - 0x40));
				vfs_ReadVec3(inputStream, (void*) record_offset_or_address);
				vfs_ReadVec3(inputStream, (void*) (record_offset_or_address + 0xc));
				triangle_or_record_index += 1;
				record_offset_or_address += 0x58;
			} while (triangle_or_record_index < texture_bank_index_or_record_count);
		}
		CloseVfsStream(inputStream);
	}
	return (int) chunk;
}
