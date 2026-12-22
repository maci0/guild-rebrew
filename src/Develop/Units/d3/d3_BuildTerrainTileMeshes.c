/*
 * Reconstructed from the native body at 0x0043c640.
 *
 * Per-tile material mesh builder: edge flags from the material map_ptr, a
 * 256-mask overdraw search per 8x8 region, then for every material slot of
 * every region the cell classification, index list and vertex emission.
 *
 * Tile layout: +0x000 W, +0x004 H, +0x014 material map_ptr, +0x020 vertex array,
 * +0x024 edge flags, +0x030 material slot table, +0x0a0 region table
 * (64 regions of 500 bytes, each holding 8 records of 0x34), +0x802c jitter
 * step, +0x8030 vertex step.
 */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
#include <string.h>
/* clang-format on */

#define MATERIALS 8
#define MASK_LIMIT 0x100
#define SCORE_LIMIT 0x40000000
#define REGION_STRIDE 500

typedef struct RegionRecord RegionRecord;
typedef struct Region Region;
typedef struct Tile Tile;

struct RegionRecord {
	void* base_ptr;      /* +0x00 */
	int* p04;            /* +0x04 */
	int* p08;            /* +0x08 */
	unsigned short* p0c; /* +0x0c */
	unsigned short* p10; /* +0x10 */
	int unk14;           /* +0x14 */
	int unk18;           /* +0x18 */
	int material;        /* +0x1c */
	int n20;             /* +0x20 */
	int n24;             /* +0x24 */
	int n28;             /* +0x28 */
	int n2c;             /* +0x2c */
	int n30;             /* +0x30 */
};

struct Region {
	RegionRecord rec[MATERIALS]; /* +0x000 */
	unsigned char tail[0x54];    /* +0x1a0 */
};

struct Tile {
	int W; /* +0x000 */
	int H; /* +0x004 */
	unsigned char gap08[0x0c];
	unsigned char* material_ptr; /* +0x014 */
	unsigned char gap18[8];
	float* verts;         /* +0x020 */
	unsigned char* flags; /* +0x024 */
	unsigned char gap28[8];
	int slot[MATERIALS]; /* +0x030 */
	unsigned char gap50[0x50];
	Region region[64]; /* +0x0a0 */
	unsigned char gap7da0[0x28c];
	float jitter; /* +0x802c */
	float vstep;  /* +0x8030 */
};

#pragma optimize("y", byte_offset)
extern char str_d3fl_BestOverDrawSubMap[24];
extern char str_d3fl_BlendAttributes[21];
extern char str_d3fl_BlendIndices[18];
extern char str_d3fl_BlendVertexIndices[24];
extern char str_d3fl_MaterialSubMap[20];
extern char str_d3fl_OverDrawSubMap[20];
extern char str_d3fl_UniqueIndices[19];
extern char str_d3fl_UniqueVertexIndices[25];
extern char str_d3fl_VertexSubMap[18];
#define MESH_STR_67A694 str_d3fl_MaterialSubMap
#define MESH_STR_67A680 str_d3fl_OverDrawSubMap
#define MESH_STR_67A668 str_d3fl_BestOverDrawSubMap
#define MESH_STR_67A654 str_d3fl_VertexSubMap
#define MESH_STR_67A638 str_d3fl_UniqueVertexIndices
#define MESH_STR_67A624 str_d3fl_UniqueIndices
#define MESH_STR_67A60C str_d3fl_BlendVertexIndices
#define MESH_STR_67A5F8 str_d3fl_BlendIndices
#define MESH_STR_67A5E0 str_d3fl_BlendAttributes

/* ADDRESS: GOLDTL 0x0043c640 */
/* ADDRESS: GOLDDETL 0x00435210 */
void d3_BuildTerrainTileMeshes(Tile* tile)
{
	int x;
	int y;
	RegionRecord* region;
	int* index_ptr;
	int next_row_vertex;
	int vertex0;
	float jitter_x;
	float jitter_y;
	float jitter_x2;
	float jitter_y2;
	int i;
	unsigned char* map_ptr;
	int vert_count;
	unsigned char* candidate;
	int count_b;
	int row_end;
	unsigned short* out_indices;
	int* base_ptr;
	unsigned char* best_map;
	int adj_count;
	int byte_offset;
	int* material_ptr;
	int cell_count;
	int fill_value;
	int nbytes;
	float scale;
	int half_height;
	int hx;
	int hy;

	for (y = 0; y < tile->W - 1; y++) {
		row_end = y + 1;
		for (x = 0; x < tile->W - 1; x++) {
			if (tile->material_ptr[y * tile->W + x] != tile->material_ptr[row_end * tile->W + x + 1]) {
				tile->flags[y * tile->W + x] |= 0x80;
			}
			else if (tile->material_ptr[y * tile->W + x + 1] != tile->material_ptr[row_end * tile->W + x]) {
				tile->flags[y * tile->W + x] &= 0x7f;
			}
		}
	}

	map_ptr = m_alloc(tile->H * tile->H, MESH_STR_67A694);
	candidate = m_alloc(tile->H * tile->H, MESH_STR_67A680);
	best_map = m_alloc(tile->H * tile->H, MESH_STR_67A668);
	index_ptr = m_alloc((tile->H + 1) * (tile->H + 1) * 4, MESH_STR_67A654);

	for (y = 0; y < MATERIALS; y++) {
		row_end = y + 1;
		for (x = 0; x < MATERIALS; x++) {
			int m;
			int bit;
			int* slot;
			int row;
			int col;
			int limitY;
			int limitX;
			unsigned char* p;

			vertex0 = -1;
			vert_count = 1;
			count_b = SCORE_LIMIT;
			for (; vert_count < MASK_LIMIT; vert_count++) {
				if (count_b <= 0) {
					break;
				}
				m = vert_count;
				slot = tile->slot;
				while (m > 0) {
					if ((m & 1) == 1 && *slot == 0) {
						break;
					}
					m >>= 1;
					slot++;
				}
				if (m != 0) {
					continue;
				}
				cell_count = tile->H * tile->H;
				/* align-up zero fill_value, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (candidate);
					int fill_len_ = (int) (cell_count);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill_value: zero (or, for the value variant, fill_value with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte vert_count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill_value macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, candidate        ; edi = destination
					mov ebx, cell_count       ; ebx = byte vert_count
					xor eax, eax         ; fill_value value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill_value one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill_value four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill_value one byte at a time
				}
				/* clang-format on */
#endif
				limitY = tile->H * row_end;
				if (tile->W - 1 < limitY) {
					limitY = tile->W - 1;
				}
				for (row = tile->H * y; row < limitY; row++) {
					limitX = tile->H * (x + 1);
					if (limitX >= (tile->W - 1) + 1) {
						limitX = tile->W - 1;
					}
					for (col = tile->H * x; col < limitX; col++) {
						m = vert_count;
						for (bit = 0; bit < 8; bit++) {
							if (tile->material_ptr[row * tile->W + col] == bit ||
								tile->material_ptr[row * tile->W + col + 1] == bit ||
								tile->material_ptr[(row + 1) * tile->W + col] == bit ||
								tile->material_ptr[(row + 1) * tile->W + col + 1] == bit) {
								if (tile->material_ptr[row * tile->W + col] != bit ||
									tile->material_ptr[row * tile->W + col + 1] != bit ||
									tile->material_ptr[(row + 1) * tile->W + col] != bit ||
									tile->material_ptr[(row + 1) * tile->W + col + 1] != bit) {
									adj_count = (row - tile->H * y) * tile->H + (col - tile->H * x);
									candidate[adj_count] |= 0x10;
									if ((m & 1) == 1) {
										candidate[adj_count]++;
									}
								}
							}
							m >>= 1;
						}
					}
				}
				adj_count = 0;
				p = candidate;
				for (row = 0; row < tile->H; row++) {
					if (adj_count >= SCORE_LIMIT) {
						break;
					}
					for (col = 0; col < tile->H; col++) {
						m = *p;
						if ((m & 0x10) == 0x10) {
							if ((m & 0xf) == 0) {
								adj_count = SCORE_LIMIT;
								break;
							}
							adj_count += (m & 0xf) - 1;
						}
						p++;
					}
				}
				if (adj_count < count_b) {
					count_b = adj_count;
					vertex0 = vert_count;
					cell_count = tile->H * tile->H;
					/* align-up copy prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
					{
						char* copy_dst_ = (char*) (best_map);
						const char* copy_src_ = (const char*) (candidate);
						int copy_len_ = (int) (cell_count);

						while (copy_len_-- > 0) {
							*copy_dst_++ = *copy_src_++;
						}
					}
#else
					/* Block copy: copy ebx bytes from esi to edi: bytewise up
					 * to a 4-byte destination boundary, then dwords, then the
					 * tail. Inputs: edi destination, esi source, ebx byte
					 * vert_count. Clobbers ebx, ecx, esi and edi; the compiler
					 * saves the ebx, esi and edi it sees used. Asm because the
					 * original likely used an inline asm copy macro, and no
					 * MSVC 6 memcpy spelling emits this sequence
					 * (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, best_map     ; edi = destination
						mov esi, candidate        ; esi = source
						mov ebx, cell_count       ; ebx = byte vert_count
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L2         ; too short for the aligned path: do it all bytewise
						rep movsb            ; copy one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep movsd            ; copy four bytes at a time
					L2:
						add ecx, ebx         ; ecx = remaining bytes
						rep movsb            ; copy one byte at a time
					}
					/* clang-format on */
#endif
				}
			}
			byte_offset = (x + y * MATERIALS) * REGION_STRIDE;
			material_ptr = (int*) ((char*) tile + byte_offset + 0xbc);
			for (i = MATERIALS; i != 0; i--) {
				*material_ptr = 2;
				material_ptr = (int*) ((char*) material_ptr + 0x34);
			}
			if (count_b < SCORE_LIMIT) {
				m = vertex0;
				material_ptr = (int*) ((char*) tile + byte_offset + 0xbc);
				for (; m > 0; m >>= 1) {
					*material_ptr = (m & 1) == 1 ? 1 : 2;
					material_ptr = (int*) ((char*) material_ptr + 0x34);
				}
			}
			for (i = 0; i < MATERIALS; i++) {
				int count1;
				int limitY2;
				int limitX2;

				region = &((Region*) ((char*) tile + byte_offset + 0xa0))->rec[i];
				count_b = 0;
				count1 = 0;
				region->n24 = 0;
				region->n20 = 0;
				region->n30 = 0;
				region->n2c = 0;
				if (region->p04 != 0) {
					m_FreeTracked(region->p04);
					region->p04 = 0;
				}
				if (region->p08 != 0) {
					m_FreeTracked(region->p08);
					region->p08 = 0;
				}
				if (region->p08 != 0) {
					m_FreeTracked(region->p08);
					region->p08 = 0;
				}
				if (region->p0c != 0) {
					m_FreeTracked(region->p0c);
					region->p0c = 0;
				}
				if (region->p10 != 0) {
					m_FreeTracked(region->p10);
					region->p10 = 0;
				}
				if (region->base_ptr != 0) {
					m_FreeTracked(region->base_ptr);
					region->base_ptr = 0;
				}
				cell_count = tile->H * tile->H;
				/* align-up zero fill_value, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (map_ptr);
					int fill_len_ = (int) (cell_count);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill_value: zero (or, for the value variant, fill_value with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte vert_count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill_value macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, map_ptr         ; edi = destination
					mov ebx, cell_count       ; ebx = byte vert_count
					xor eax, eax         ; fill_value value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill_value one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill_value four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill_value one byte at a time
				}
				/* clang-format on */
#endif
				limitY2 = tile->H * row_end;
				if (limitY2 > tile->W - 1) {
					limitY2 = tile->W - 1;
				}
				for (row = tile->H * y; row < limitY2; row++) {
					limitX2 = tile->H * (x + 1);
					if (tile->W - 1 < limitX2) {
						limitX2 = tile->W - 1;
					}
					for (col = tile->H * x; col < limitX2; col++) {
						p = &tile->material_ptr[row * tile->W + col];
						if (p[0] == i && p[1] == i && tile->material_ptr[(row + 1) * tile->W + col] == i &&
							tile->material_ptr[(row + 1) * tile->W + col + 1] == i) {
							map_ptr[(row - tile->H * y) * tile->H + (col - tile->H * x)] = 1;
							count1++;
						}
						else if (
							p[0] == i || p[1] == i || tile->material_ptr[(row + 1) * tile->W + col] == i ||
							tile->material_ptr[(row + 1) * tile->W + col + 1] == i
						) {
							map_ptr[(row - tile->H * y) * tile->H + (col - tile->H * x)] = 2;
							count_b++;
						}
					}
				}
				if (count1 > 0) {
					adj_count = count1 * 4;
					fill_value = -1;
					nbytes = (tile->H + 1) * (tile->H + 1) * 4;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (index_ptr);
						int fill_len_ = (int) (nbytes);

						while (fill_len_-- > 0) {
							*fill_dst_++ = (char) (fill_value);
						}
					}
#else
					/* Block fill_value: zero (or, for the value variant, fill_value with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte vert_count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill_value macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, index_ptr         ; edi = destination
						mov eax, fill_value        ; eax = fill_value value
						mov ebx, nbytes         ; ebx = byte vert_count
						mov ah, al           ; replicate the fill_value byte into ah
						shl eax, 0x10        ; move the two fill_value bytes to the high word
						mov ecx, eax         ; copy them
						shr ecx, 0x10        ; back down to the low word
						add eax, ecx         ; eax = fill_value byte in all four bytes
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L4         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill_value one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill_value four bytes at a time
					L4:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill_value one byte at a time
					}
					/* clang-format on */
#endif
					for (row = 0; row < tile->H; row++) {
						for (col = 0; col < tile->H; col++) {
							p = &map_ptr[row * tile->H + col];
							if (p[0] == 1) {
								/* NOLINTBEGIN(bugprone-branch-clone): native shared decrement bodies. */
								if (col < tile->H - 1 && row < tile->H - 1 && p[1] == 1 &&
									map_ptr[(row + 1) * tile->H + col] == 1) {
									adj_count -= 3;
								}
								else if (col < tile->H - 1 && p[1] == 1) {
									adj_count -= 2;
								}
								else if (row < tile->H - 1 && map_ptr[(row + 1) * tile->H + col] == 1) {
									adj_count -= 2;
								}
								else if (
									col < tile->H - 1 && row < tile->H - 1 &&
									map_ptr[(row + 1) * tile->H + col + 1] == 1
								) {
									adj_count -= 1;
								}
								/* NOLINTEND(bugprone-branch-clone) */
							}
						}
					}
					region->n20 = adj_count;
					region->p04 = m_alloc(adj_count * 4, MESH_STR_67A638);
					region->n2c = count1 * 2;
					region->p0c = m_alloc(region->n2c * 6, MESH_STR_67A624);
					out_indices = region->p0c;
					limitX2 = x == 7 ? tile->H - 4 : tile->H;
					limitY2 = y == 7 ? tile->H - 4 : tile->H;
					vert_count = 0;
					region->n2c = 0;
					for (row = 0; row < limitY2; row++) {
						for (col = 0; col < limitX2; col++) {
							if (map_ptr[row * tile->H + col] != 1) {
								continue;
							}
							next_row_vertex = (row + 1) * (tile->H + 1) + col;
							vertex0 = (tile->H + 1) * row + col;
							if (index_ptr[vertex0] == -1) {
								region->p04[vert_count] = tile->H * x + (row + tile->H * y) * tile->W + col - 0x1000000;
								index_ptr[vertex0] = vert_count;
								vert_count++;
								jitter_x = col != 0 ? tile->jitter : 0;
								jitter_y = row != 0 ? tile->jitter : 0;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x;
								tile->verts[2 * (tile->W * (row + half_height * y) + hx + col)] =
									((float) (hx + col) * tile->vstep + scale + scale) - jitter_x;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row;
								scale = (float) rand() * flt_inv_32767 * jitter_y;
								tile->verts[2 * (tile->W * (row + tile->H * y) + hx + col) + 1] =
									(hy * tile->vstep + scale + scale) - jitter_y;
							}
							if (index_ptr[vertex0 + 1] == -1) {
								region->p04[vert_count] =
									tile->H * x + (row + tile->H * y) * tile->W + col + 1 - 0x1000000;
								index_ptr[vertex0 + 1] = vert_count;
								vert_count++;
								jitter_x = col == tile->H - 1 ? 0 : tile->jitter;
								jitter_y = row != 0 ? tile->jitter : 0;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x;
								tile->verts[2 * (tile->W * (row + half_height * y) + hx + col) + 2] =
									((float) (hx + col + 1) * tile->vstep + scale + scale) - jitter_x;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row;
								scale = (float) rand() * flt_inv_32767 * jitter_y;
								tile->verts[2 * (tile->W * (row + tile->H * y) + hx + col) + 3] =
									(hy * tile->vstep + scale + scale) - jitter_y;
							}
							if (index_ptr[next_row_vertex] == -1) {
								region->p04[vert_count] =
									tile->H * x + (row + 1 + tile->H * y) * tile->W + col - 0x1000000;
								index_ptr[next_row_vertex] = vert_count;
								vert_count++;
								jitter_x = col != 0 ? tile->jitter : 0;
								jitter_y = row == tile->H - 1 ? 0 : tile->jitter;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x;
								tile->verts[2 * (tile->W * (row + 1 + half_height * y) + hx + col)] =
									((float) (hx + col) * tile->vstep + scale + scale) - jitter_x;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row + 1;
								scale = (float) rand() * flt_inv_32767 * jitter_y;
								tile->verts[2 * (tile->W * (row + 1 + tile->H * y) + hx + col) + 1] =
									(hy * tile->vstep + scale + scale) - jitter_y;
							}
							if (index_ptr[next_row_vertex + 1] == -1) {
								region->p04[vert_count] =
									tile->H * x + (row + 1 + tile->H * y) * tile->W + col + 1 - 0x1000000;
								index_ptr[next_row_vertex + 1] = vert_count;
								vert_count++;
								jitter_x = col == tile->H - 1 ? 0 : tile->jitter;
								jitter_y = row == tile->H - 1 ? 0 : tile->jitter;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x;
								tile->verts[2 * (tile->W * (row + 1 + half_height * y) + hx + col) + 2] =
									((float) (hx + col + 1) * tile->vstep + scale + scale) - jitter_x;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row + 1;
								scale = (float) rand() * flt_inv_32767 * jitter_y;
								tile->verts[2 * (tile->W * (row + 1 + tile->H * y) + hx + col) + 3] =
									(hy * tile->vstep + scale + scale) - jitter_y;
							}
							if ((signed char) tile->flags[tile->W * (row + tile->H * y) + tile->H * x + col] < 0) {
								out_indices[0] = index_ptr[vertex0];
								out_indices[1] = index_ptr[vertex0 + 1];
								out_indices[2] = index_ptr[next_row_vertex];
								out_indices[3] = index_ptr[next_row_vertex];
								out_indices[4] = index_ptr[vertex0 + 1];
								out_indices[5] = index_ptr[next_row_vertex + 1];
							}
							else {
								out_indices[0] = index_ptr[next_row_vertex];
								out_indices[1] = index_ptr[vertex0];
								out_indices[2] = index_ptr[next_row_vertex + 1];
								out_indices[3] = index_ptr[next_row_vertex + 1];
								out_indices[4] = index_ptr[vertex0];
								out_indices[5] = index_ptr[vertex0 + 1];
							}
							out_indices += 6;
							region->n2c += 2;
						}
					}
					region->n20 = vert_count;
				}
				if (count_b > 0) {
					int nn;
					unsigned char* v;

					region->n28 = 0;
					nbytes = (tile->H + 1) * (tile->H + 1) * 4;
					fill_value = -1;
					nn = count_b * 4;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (index_ptr);
						int fill_len_ = (int) (nbytes);

						while (fill_len_-- > 0) {
							*fill_dst_++ = (char) (fill_value);
						}
					}
#else
					/* Block fill_value: zero (or, for the value variant, fill_value with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte vert_count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill_value macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, index_ptr         ; edi = destination
						mov eax, fill_value        ; eax = fill_value value
						mov ebx, nbytes         ; ebx = byte vert_count
						mov ah, al           ; replicate the fill_value byte into ah
						shl eax, 0x10        ; move the two fill_value bytes to the high word
						mov ecx, eax         ; copy them
						shr ecx, 0x10        ; back down to the low word
						add eax, ecx         ; eax = fill_value byte in all four bytes
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L5         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill_value one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill_value four bytes at a time
					L5:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill_value one byte at a time
					}
					/* clang-format on */
#endif
					for (row = 0; row < tile->H; row++) {
						for (col = 0; col < tile->H; col++) {
							p = &map_ptr[row * tile->H + col];
							if (p[0] == 2) {
								/* NOLINTBEGIN(bugprone-branch-clone): native shared decrement bodies. */
								if (col < tile->H - 1 && row < tile->H - 1 && p[1] == 2 &&
									map_ptr[(row + 1) * tile->H + col] == 2) {
									nn -= 3;
								}
								else if (col < tile->H - 1 && p[1] == 2) {
									nn -= 2;
								}
								else if (row < tile->H - 1 && map_ptr[(row + 1) * tile->H + col] == 2) {
									nn -= 2;
								}
								else if (
									col < tile->H - 1 && row < tile->H - 1 &&
									map_ptr[(row + 1) * tile->H + col + 1] == 2
								) {
									nn -= 1;
								}
								/* NOLINTEND(bugprone-branch-clone) */
							}
						}
					}
					region->n24 = nn;
					region->p08 = m_alloc(nn * 4, MESH_STR_67A60C);
					region->n30 = count_b * 2;
					region->p10 = m_alloc(region->n30 * 6, MESH_STR_67A5F8);
					region->base_ptr = m_alloc(region->n30 * 4, MESH_STR_67A5E0);
					out_indices = region->p10;
					base_ptr = region->base_ptr;
					limitX2 = x == 7 ? tile->H - 4 : tile->H;
					limitY2 = y == 7 ? tile->H - 4 : tile->H;
					vert_count = 0;
					region->n30 = 0;
					for (row = 0; row < limitY2; row++) {
						for (col = 0; col < limitX2; col++) {
							if (map_ptr[row * tile->H + col] != 2) {
								continue;
							}
							vertex0 = (tile->H + 1) * row + col;
							next_row_vertex = (row + 1) * (tile->H + 1) + col;
							if (index_ptr[vertex0] == -1) {
								region->p08[vert_count] =
									(tile->material_ptr[(row + tile->H * y) * tile->W + tile->H * x + col] == i
										 ? 0xFF000000
										 : 0) +
									(row + tile->H * y) * tile->W + tile->H * x + col;
								index_ptr[vertex0] = vert_count;
								vert_count++;
								jitter_x2 = col != 0 ? tile->jitter : 0;
								jitter_y2 = row != 0 ? tile->jitter : 0;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x2;
								tile->verts[2 * (tile->W * (row + half_height * y) + hx + col)] =
									((float) (hx + col) * tile->vstep + scale + scale) - jitter_x2;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row;
								scale = (float) rand() * flt_inv_32767 * jitter_y2;
								tile->verts[2 * (tile->W * (row + tile->H * y) + hx + col) + 1] =
									(hy * tile->vstep + scale + scale) - jitter_y2;
							}
							if (index_ptr[vertex0 + 1] == -1) {
								region->p08[vert_count] =
									(tile->material_ptr[(row + tile->H * y) * tile->W + tile->H * x + col + 1] == i
										 ? 0xFF000000
										 : 0) +
									(row + tile->H * y) * tile->W + tile->H * x + col + 1;
								index_ptr[vertex0 + 1] = vert_count;
								vert_count++;
								jitter_x2 = col == tile->H - 1 ? 0 : tile->jitter;
								jitter_y2 = row != 0 ? tile->jitter : 0;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x2;
								tile->verts[2 * (tile->W * (row + half_height * y) + hx + col) + 2] =
									((float) (hx + col + 1) * tile->vstep + scale + scale) - jitter_x2;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row;
								scale = (float) rand() * flt_inv_32767 * jitter_y2;
								tile->verts[2 * (tile->W * (row + tile->H * y) + hx + col) + 3] =
									(hy * tile->vstep + scale + scale) - jitter_y2;
							}
							if (index_ptr[next_row_vertex] == -1) {
								region->p08[vert_count] =
									(tile->material_ptr[(row + 1 + tile->H * y) * tile->W + tile->H * x + col] == i
										 ? 0xFF000000
										 : 0) +
									(row + 1 + tile->H * y) * tile->W + tile->H * x + col;
								index_ptr[next_row_vertex] = vert_count;
								vert_count++;
								jitter_x2 = col != 0 ? tile->jitter : 0;
								jitter_y2 = row == tile->H - 1 ? 0 : tile->jitter;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x2;
								tile->verts[2 * (tile->W * (row + 1 + half_height * y) + hx + col)] =
									((float) (hx + col) * tile->vstep + scale + scale) - jitter_x2;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row + 1;
								scale = (float) rand() * flt_inv_32767 * jitter_y2;
								tile->verts[2 * (tile->W * (row + 1 + tile->H * y) + hx + col) + 1] =
									(hy * tile->vstep + scale + scale) - jitter_y2;
							}
							if (index_ptr[next_row_vertex + 1] == -1) {
								region->p08[vert_count] =
									(tile->material_ptr[(row + 1 + tile->H * y) * tile->W + tile->H * x + col + 1] == i
										 ? 0xFF000000
										 : 0) +
									(row + 1 + tile->H * y) * tile->W + tile->H * x + col + 1;
								index_ptr[next_row_vertex + 1] = vert_count;
								vert_count++;
								jitter_x2 = col == tile->H - 1 ? 0 : tile->jitter;
								jitter_y2 = row == tile->H - 1 ? 0 : tile->jitter;
								half_height = tile->H;
								hx = half_height * x;
								scale = (float) rand() * flt_inv_32767 * jitter_x2;
								tile->verts[2 * (tile->W * (row + 1 + half_height * y) + hx + col) + 2] =
									((float) (hx + col + 1) * tile->vstep + scale + scale) - jitter_x2;
								half_height = tile->H;
								hx = half_height * x;
								hy = half_height * y + row + 1;
								scale = (float) rand() * flt_inv_32767 * jitter_y2;
								tile->verts[2 * (tile->W * (row + 1 + tile->H * y) + hx + col) + 3] =
									(hy * tile->vstep + scale + scale) - jitter_y2;
							}
							if (region->material == 1) {
								v = &best_map[row * tile->H + col];
								if ((*v & 0xf) > 1) {
									(*v)--;
									base_ptr[0] = 1;
									base_ptr[1] = 1;
									region->n28 = 1;
								}
							}
							base_ptr += 2;
							if ((signed char) tile->flags[tile->W * (row + tile->H * y) + tile->H * x + col] < 0) {
								out_indices[0] = index_ptr[vertex0];
								out_indices[1] = index_ptr[vertex0 + 1];
								out_indices[2] = index_ptr[next_row_vertex];
								out_indices[3] = index_ptr[next_row_vertex];
								out_indices[4] = index_ptr[vertex0 + 1];
								out_indices[5] = index_ptr[next_row_vertex + 1];
							}
							else {
								out_indices[0] = index_ptr[next_row_vertex];
								out_indices[1] = index_ptr[vertex0];
								out_indices[2] = index_ptr[next_row_vertex + 1];
								out_indices[3] = index_ptr[next_row_vertex + 1];
								out_indices[4] = index_ptr[vertex0];
								out_indices[5] = index_ptr[vertex0 + 1];
							}
							out_indices += 6;
							region->n30 += 2;
						}
					}
					if (region->n28 == 0) {
						m_FreeTracked(region->base_ptr);
						region->base_ptr = 0;
					}
					region->n24 = vert_count;
				}
			}
		}
	}
	m_FreeTracked(index_ptr);
	m_FreeTracked(candidate);
	m_FreeTracked(best_map);
	m_FreeTracked(map_ptr);
}
#pragma optimize("", on)
