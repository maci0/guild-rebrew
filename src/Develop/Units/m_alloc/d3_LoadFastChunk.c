#include "Develop/Units/d3/d3_mesh.h"
typedef struct {
	unsigned char a;
	unsigned char b;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} Col44f250;

#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/vfs/vfs.h"
void* vfs_OpenFastChunk(unsigned int a0);
void vfs_ReadDwordTL(void* a0, void* a1);
void* d3_LoadOrReuseTexture(void* a0, Col44f250 a1, unsigned int a2, unsigned int a3);

extern char* d3_TextureBank;

/* ADDRESS: GOLDTL 0x0044f250 */
/* ADDRESS: GOLDDE 0x00444e70 */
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
	int v10;
	int v11;
	int v25;
	int v28;
	int triangle_byte_offset;
	unsigned int v15;
	char v16[64];
	char v18[64];
	char v17[64];
	unsigned char v19;
	unsigned char v20;
	unsigned char v21;
	unsigned int v22;
	unsigned char v23;
	unsigned char v24[31];
	Col44f250 v27;
	unsigned char v31;
	unsigned char v32;
	unsigned char v33;
	unsigned char uses_shared_texture_names;
	char* v6;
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
			v28 = 0;
			v10 = 0;
			if (chunk->vertexCount + 8 > 0) {
				do {
					vfs_ReadVec3(inputStream, (void*) (chunk->f_40 + v10));
					vfs_ReadVec3(inputStream, (void*) (chunk->f_40 + v10 + 0xc));
					v28 += 1;
					v10 += 0x18;
				} while (v28 < chunk->vertexCount + 8);
			}
		}
		vfs_ReadDword(inputStream, ((unsigned char*) chunk) + 0x1d4);
		v11 = chunk->triangleCount;
		*(unsigned int*) (((unsigned char*) chunk) + 0x48) =
			(unsigned int) m_alloc(v11 * 0x38, "d3_io_fl:LoadFastChunk(poi)");
		v11 = 0;
		if (chunk->triangleCount > 0) {
			do {
				v10 = v11 * 0x38;
				vfs_ReadDwordTL(inputStream, (void*) (v10 + 0x18 + chunk->f_48));
				vfs_ReadDwordTL(inputStream, (void*) (v10 + 0x1c + chunk->f_48));
				vfs_ReadDwordTL(inputStream, (void*) (v10 + 0x20 + chunk->f_48));
				vfs_ReadVec3(inputStream, v16);
				*(float*) (v10 + chunk->f_48) = *(float*) v16;
				*(float*) (v10 + 8 + chunk->f_48) = *(float*) (v16 + 8);
				*(float*) (v10 + 0x10 + chunk->f_48) = *(float*) (v16 + 0x10);
				vfs_ReadVec3(inputStream, v16);
				*(float*) (v10 + 4 + chunk->f_48) = *(float*) v16;
				*(float*) (v10 + 0xc + chunk->f_48) = *(float*) (v16 + 8);
				*(float*) (v10 + 0x14 + chunk->f_48) = *(float*) (v16 + 0x10);
				vfs_ReadVec3(inputStream, (void*) (v10 + 0x2c + chunk->f_48));
				*(unsigned int*) (v10 + 0x24 + chunk->f_48) = 0xffffffff;
				if (chunk->f_1e4 > 0xfe) {
					vfs_ReadDwordTL(inputStream, (void*) (v10 + 0x28 + chunk->f_48));
				}
				else {
					vfs_ReadByte(inputStream, &v15);
					if ((unsigned char) v15 == 0xff) {
						*(unsigned int*) (v10 + 0x28 + chunk->f_48) = 0xffffffff;
					}
					else {
						*(unsigned int*) (v10 + 0x28 + chunk->f_48) = (unsigned char) v15;
					}
				}
				v11 += 1;
			} while (v11 < chunk->triangleCount);
		}
		v28 = 0;
		v10 = v28;
		if ((texture_name_table != v28) && (texture_name_stride > v28) && (texture_name_count == chunk->f_1e4)) {
			chunk->f_1e8.s32 = texture_name_stride;
			chunk->f_200 = (void*) texture_name_table;
			uses_shared_texture_names = 1;
		}
		else {
			chunk->f_1e8.u32 = 1;
			chunk->f_200 = m_alloc(chunk->f_1e4 << 6, "d3_io_fl:LoadFastChunk(texset)");
		}
		v28 = 0;
		if (chunk->f_1e4 > 0) {
			v6 = (char*) v15;
			do {
				vfs_ReadCString(inputStream, v16);
				vfs_ReadCString(inputStream, v17);
				vfs_ReadCString(inputStream, v18);
				vfs_ReadByte(inputStream, &v19);
				vfs_ReadByte(inputStream, &v20);
				vfs_ReadByte(inputStream, &v21);
				vfs_ReadByte(inputStream, &v22);
				vfs_ReadByte(inputStream, &v23);
				vfs_ReadByte(inputStream, v24);
				*(unsigned int*) &v27 = 0;
				v27.a = 0xff;
				if (v19 > 0) {
					v27.a = v20;
					if (v19 == 2) {
						v27.c0 = 1;
					}
				}
				v27.c1 = v21 & 1;
				v32 = (v21 >> 1) & 1;
				v33 = (v21 >> 2) & 0xf;
				v31 = (v21 >> 6) & 1;
				v31 = (unsigned char) (((v31 << 4) | v33) << 1 | v32);
				v31 = (unsigned char) (v31 << 1);
				v32 = (v23 << 4) | v24[0];
				if (v17[0] != 0) {
					if (!uses_shared_texture_names) {
						copy_source_or_triangle_record = v17;
						name_write_cursor = (char*) ((int) chunk->f_200 + v10);
						while (*name_write_cursor++ = *copy_source_or_triangle_record++)
							;
					}
					v6 = d3_LoadOrReuseTexture(
						(void*) ((int) chunk->f_200 + v10),
						v27,
						(unsigned char) (v31 | 1),
						(unsigned char) v32
					);
				}
				else if (v16[0] != 0) {
					if (!uses_shared_texture_names) {
						copy_source_or_triangle_record = v16;
						name_write_cursor = (char*) ((int) chunk->f_200 + v10);
						while (*name_write_cursor++ = *copy_source_or_triangle_record++)
							;
					}
					v6 = d3_LoadOrReuseTexture(
						(void*) ((int) chunk->f_200 + v10),
						v27,
						(unsigned char) v31,
						(unsigned char) v32
					);
				}
				else if ((v18[0] != 0) && (!uses_shared_texture_names)) {
					copy_source_or_triangle_record = v18;
					name_write_cursor = (char*) ((int) chunk->f_200 + v10);
					while (*name_write_cursor++ = *copy_source_or_triangle_record++)
						;
				}
				if (v6 != 0) {
					v25 = (v6 - d3_TextureBank) / 0x70;
				}
				else {
					v25 = -1;
				}
				v11 = 0;
				if (chunk->triangleCount > 0) {
					triangle_byte_offset = 0;
					do {
						copy_source_or_triangle_record = (char*) (chunk->f_48 + triangle_byte_offset);
						if (v28 == *(int*) (copy_source_or_triangle_record + 0x28)) {
							*(int*) (copy_source_or_triangle_record + 0x24) = v25;
						}
						v11 += 1;
						triangle_byte_offset += 0x38;
					} while (v11 < chunk->triangleCount);
				}
				v28 += 1;
				v10 += 0x40;
			} while (v28 < chunk->f_1e4);
		}
		vfs_ReadDwordTL(inputStream, &v25);
		chunk->f_2a0 = (v25 & 0xff);
		v11 = 0;
		if (v25 > 0) {
			v10 = (int) (((unsigned char*) chunk) + 0xb4);
			do {
				vfs_ReadCString(inputStream, (char*) (v10 - 0x40));
				vfs_ReadVec3(inputStream, (void*) v10);
				vfs_ReadVec3(inputStream, (void*) (v10 + 0xc));
				v11 += 1;
				v10 += 0x58;
			} while (v11 < v25);
		}
		CloseVfsStream(inputStream);
	}
	return (int) chunk;
}
