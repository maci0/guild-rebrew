/*
 * Reconstructed from the native body at 0x0043c640.
 *
 * Per-tile material mesh builder: edge flags from the material map, a
 * 256-mask overdraw search per 8x8 region, then for every material slot of
 * every region the cell classification, index list and vertex emission.
 *
 * Tile layout: +0x000 W, +0x004 H, +0x014 material map, +0x020 vertex array,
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
	void* p00;           /* +0x00 */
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
	unsigned char* mat; /* +0x014 */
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

#pragma optimize("y", off)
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
void d3_BuildTerrainTileMeshes(Tile* t)
{
	int x;
	int y;
	RegionRecord* r;
	int* idx;
	int nextRowVertex;
	int v0;
	float jx;
	float jy;
	float jx2;
	float jy2;
	int i;
	unsigned char* map;
	int count;
	unsigned char* cand;
	int count2;
	int y1;
	unsigned short* out;
	int* p00;
	unsigned char* bestmap;
	int n;
	int off;
	int* mat;
	int cells;
	int fill;
	int len;
	float f;
	int hh;
	int hx;
	int hy;

	for (y = 0; y < t->W - 1; y++) {
		y1 = y + 1;
		for (x = 0; x < t->W - 1; x++) {
			if (t->mat[y * t->W + x] != t->mat[y1 * t->W + x + 1]) {
				t->flags[y * t->W + x] |= 0x80;
			}
			else if (t->mat[y * t->W + x + 1] != t->mat[y1 * t->W + x]) {
				t->flags[y * t->W + x] &= 0x7f;
			}
		}
	}

	map = m_alloc(t->H * t->H, MESH_STR_67A694);
	cand = m_alloc(t->H * t->H, MESH_STR_67A680);
	bestmap = m_alloc(t->H * t->H, MESH_STR_67A668);
	idx = m_alloc((t->H + 1) * (t->H + 1) * 4, MESH_STR_67A654);

	for (y = 0; y < MATERIALS; y++) {
		y1 = y + 1;
		for (x = 0; x < MATERIALS; x++) {
			int m;
			int bit;
			int* slot;
			int row;
			int col;
			int limitY;
			int limitX;
			unsigned char* p;

			v0 = -1;
			count2 = SCORE_LIMIT;
			count = 1;
			for (; count < MASK_LIMIT; count++) {
				if (count2 <= 0) {
					break;
				}
				m = count;
				slot = t->slot;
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
				cells = t->H * t->H;
				/* align-up zero fill, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (cand);
					int fill_len_ = (int) (cells);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, cand        ; edi = destination
					mov ebx, cells       ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L1         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L1:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
				limitY = t->H * y1;
				if (limitY > t->W - 1) {
					limitY = t->W - 1;
				}
				for (row = t->H * y; row < limitY; row++) {
					limitX = t->H * (x + 1);
					if (limitX > t->W - 1) {
						limitX = t->W - 1;
					}
					for (col = t->H * x; col < limitX; col++) {
						m = count;
						for (bit = 0; bit < 8; bit++) {
							if (t->mat[row * t->W + col] == bit || t->mat[row * t->W + col + 1] == bit ||
								t->mat[(row + 1) * t->W + col] == bit || t->mat[(row + 1) * t->W + col + 1] == bit) {
								if (t->mat[row * t->W + col] != bit || t->mat[row * t->W + col + 1] != bit ||
									t->mat[(row + 1) * t->W + col] != bit ||
									t->mat[(row + 1) * t->W + col + 1] != bit) {
									n = (row - t->H * y) * t->H + (col - t->H * x);
									cand[n] |= 0x10;
									if ((m & 1) == 1) {
										cand[n]++;
									}
								}
							}
							m >>= 1;
						}
					}
				}
				n = 0;
				p = cand;
				for (row = 0; row < t->H; row++) {
					if (n >= SCORE_LIMIT) {
						break;
					}
					for (col = 0; col < t->H; col++) {
						m = *p;
						if ((m & 0x10) == 0x10) {
							if ((m & 0xf) == 0) {
								n = SCORE_LIMIT;
								break;
							}
							n += (m & 0xf) - 1;
						}
						p++;
					}
				}
				if (n < count2) {
					count2 = n;
					v0 = count;
					cells = t->H * t->H;
					/* align-up copy prelude, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
					{
						char* copy_dst_ = (char*) (bestmap);
						const char* copy_src_ = (const char*) (cand);
						int copy_len_ = (int) (cells);

						while (copy_len_-- > 0) {
							*copy_dst_++ = *copy_src_++;
						}
					}
#else
					/* Block copy: copy ebx bytes from esi to edi: bytewise up
					 * to a 4-byte destination boundary, then dwords, then the
					 * tail. Inputs: edi destination, esi source, ebx byte
					 * count. Clobbers ebx, ecx, esi and edi; the compiler
					 * saves the ebx, esi and edi it sees used. Asm because the
					 * original likely used an inline asm copy macro, and no
					 * MSVC 6 memcpy spelling emits this sequence
					 * (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, bestmap     ; edi = destination
						mov esi, cand        ; esi = source
						mov ebx, cells       ; ebx = byte count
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
			off = (x + y * MATERIALS) * REGION_STRIDE;
			mat = (int*) ((char*) t + off + 0xbc);
			for (i = MATERIALS; i != 0; i--) {
				*mat = 2;
				mat = (int*) ((char*) mat + 0x34);
			}
			if (count2 < SCORE_LIMIT) {
				m = v0;
				mat = (int*) ((char*) t + off + 0xbc);
				for (; m > 0; m >>= 1) {
					*mat = (m & 1) == 1 ? 1 : 2;
					mat = (int*) ((char*) mat + 0x34);
				}
			}
			for (i = 0; i < MATERIALS; i++) {
				int count1;
				int limitY2;
				int limitX2;

				r = &((Region*) ((char*) t + off + 0xa0))->rec[i];
				count2 = 0;
				count1 = 0;
				r->n24 = 0;
				r->n20 = 0;
				r->n30 = 0;
				r->n2c = 0;
				if (r->p04 != 0) {
					m_FreeTracked(r->p04);
					r->p04 = 0;
				}
				if (r->p08 != 0) {
					m_FreeTracked(r->p08);
					r->p08 = 0;
				}
				if (r->p08 != 0) {
					m_FreeTracked(r->p08);
					r->p08 = 0;
				}
				if (r->p0c != 0) {
					m_FreeTracked(r->p0c);
					r->p0c = 0;
				}
				if (r->p10 != 0) {
					m_FreeTracked(r->p10);
					r->p10 = 0;
				}
				if (r->p00 != 0) {
					m_FreeTracked(r->p00);
					r->p00 = 0;
				}
				cells = t->H * t->H;
				/* align-up zero fill, see archived docs/codegen-walls.md section 6b */
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (map);
					int fill_len_ = (int) (cells);

					while (fill_len_-- > 0) {
						*fill_dst_++ = 0;
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the
				 * low byte of eax) the ebx bytes at edi: bytewise up to a
				 * 4-byte boundary, then dwords, then the tail. Inputs: edi
				 * destination, ebx byte count. Clobbers eax, ebx, ecx and edi;
				 * the compiler saves the ebx and edi it sees used. Asm because
				 * the original likely used an inline asm fill macro, and no
				 * MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, map         ; edi = destination
					mov ebx, cells       ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
				}
				/* clang-format on */
#endif
				limitY2 = t->H * y1;
				if (limitY2 > t->W - 1) {
					limitY2 = t->W - 1;
				}
				for (row = t->H * y; row < limitY2; row++) {
					limitX2 = t->H * (x + 1);
					if (limitX2 > t->W - 1) {
						limitX2 = t->W - 1;
					}
					for (col = t->H * x; col < limitX2; col++) {
						p = &t->mat[row * t->W + col];
						if (p[0] == i && p[1] == i && t->mat[(row + 1) * t->W + col] == i &&
							t->mat[(row + 1) * t->W + col + 1] == i) {
							map[(row - t->H * y) * t->H + (col - t->H * x)] = 1;
							count1++;
						}
						else if (
							p[0] == i || p[1] == i || t->mat[(row + 1) * t->W + col] == i ||
							t->mat[(row + 1) * t->W + col + 1] == i
						) {
							map[(row - t->H * y) * t->H + (col - t->H * x)] = 2;
							count2++;
						}
					}
				}
				if (count1 > 0) {
					n = count1 * 4;
					fill = -1;
					len = (t->H + 1) * (t->H + 1) * 4;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (idx);
						int fill_len_ = (int) (len);

						while (fill_len_-- > 0) {
							*fill_dst_++ = (char) (fill);
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, idx         ; edi = destination
						mov eax, fill        ; eax = fill value
						mov ebx, len         ; ebx = byte count
						mov ah, al           ; replicate the fill byte into ah
						shl eax, 0x10        ; move the two fill bytes to the high word
						mov ecx, eax         ; copy them
						shr ecx, 0x10        ; back down to the low word
						add eax, ecx         ; eax = fill byte in all four bytes
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L4         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L4:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
					for (row = 0; row < t->H; row++)
					{
						for (col = 0; col < t->H; col++) {
							p = &map[row * t->H + col];
							if (p[0] == 1) {
								if (col < t->H - 1 && row < t->H - 1 && p[1] == 1 && map[(row + 1) * t->H + col] == 1) {
									n -= 3;
								}
								else if (col < t->H - 1 && p[1] == 1) {
									n -= 2;
								}
								else if (row < t->H - 1 && map[(row + 1) * t->H + col] == 1) {
									n -= 2;
								}
								else if (col < t->H - 1 && row < t->H - 1 && map[(row + 1) * t->H + col + 1] == 1) {
									n -= 1;
								}
							}
						}
					}
					r->n20 = n;
					r->p04 = m_alloc(n * 4, MESH_STR_67A638);
					r->n2c = count1 * 2;
					r->p0c = m_alloc(r->n2c * 6, MESH_STR_67A624);
					out = r->p0c;
					limitX2 = x == 7 ? t->H - 4 : t->H;
					limitY2 = y == 7 ? t->H - 4 : t->H;
					count = 0;
					r->n2c = 0;
					for (row = 0; row < limitY2; row++) {
						for (col = 0; col < limitX2; col++) {
							if (map[row * t->H + col] != 1) {
								continue;
							}
							v0 = (t->H + 1) * row + col;
							nextRowVertex = (row + 1) * (t->H + 1) + col;
							if (idx[v0] == -1) {
								r->p04[count] = t->H * x + (row + t->H * y) * t->W + col - 0x1000000;
								idx[v0] = count;
								count++;
								jx = col != 0 ? t->jitter : 0;
								jy = row != 0 ? t->jitter : 0;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx;
								t->verts[2 * (t->W * (row + hh * y) + hx + col)] =
									((float) (hx + col) * t->vstep + f + f) - jx;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row;
								f = (float) rand() * flt_inv_32767 * jy;
								t->verts[2 * (t->W * (row + t->H * y) + hx + col) + 1] = (hy * t->vstep + f + f) - jy;
							}
							if (idx[v0 + 1] == -1) {
								r->p04[count] = t->H * x + (row + t->H * y) * t->W + col + 1 - 0x1000000;
								idx[v0 + 1] = count;
								count++;
								jx = col == t->H - 1 ? 0 : t->jitter;
								jy = row != 0 ? t->jitter : 0;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx;
								t->verts[2 * (t->W * (row + hh * y) + hx + col) + 2] =
									((float) (hx + col + 1) * t->vstep + f + f) - jx;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row;
								f = (float) rand() * flt_inv_32767 * jy;
								t->verts[2 * (t->W * (row + t->H * y) + hx + col) + 3] = (hy * t->vstep + f + f) - jy;
							}
							if (idx[nextRowVertex] == -1) {
								r->p04[count] = t->H * x + (row + 1 + t->H * y) * t->W + col - 0x1000000;
								idx[nextRowVertex] = count;
								count++;
								jx = col != 0 ? t->jitter : 0;
								jy = row == t->H - 1 ? 0 : t->jitter;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx;
								t->verts[2 * (t->W * (row + 1 + hh * y) + hx + col)] =
									((float) (hx + col) * t->vstep + f + f) - jx;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row + 1;
								f = (float) rand() * flt_inv_32767 * jy;
								t->verts[2 * (t->W * (row + 1 + t->H * y) + hx + col) + 1] =
									(hy * t->vstep + f + f) - jy;
							}
							if (idx[nextRowVertex + 1] == -1) {
								r->p04[count] = t->H * x + (row + 1 + t->H * y) * t->W + col + 1 - 0x1000000;
								idx[nextRowVertex + 1] = count;
								count++;
								jx = col == t->H - 1 ? 0 : t->jitter;
								jy = row == t->H - 1 ? 0 : t->jitter;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx;
								t->verts[2 * (t->W * (row + 1 + hh * y) + hx + col) + 2] =
									((float) (hx + col + 1) * t->vstep + f + f) - jx;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row + 1;
								f = (float) rand() * flt_inv_32767 * jy;
								t->verts[2 * (t->W * (row + 1 + t->H * y) + hx + col) + 3] =
									(hy * t->vstep + f + f) - jy;
							}
							if ((signed char) t->flags[t->W * (row + t->H * y) + t->H * x + col] < 0) {
								out[0] = idx[v0];
								out[1] = idx[v0 + 1];
								out[2] = idx[nextRowVertex];
								out[3] = idx[nextRowVertex];
								out[4] = idx[v0 + 1];
								out[5] = idx[nextRowVertex + 1];
							}
							else {
								out[0] = idx[nextRowVertex];
								out[1] = idx[v0];
								out[2] = idx[nextRowVertex + 1];
								out[3] = idx[nextRowVertex + 1];
								out[4] = idx[v0];
								out[5] = idx[v0 + 1];
							}
							out += 6;
							r->n2c += 2;
						}
					}
					r->n20 = count;
				}
				if (count2 > 0) {
					int nn;
					unsigned char* v;

					r->n28 = 0;
					nn = count2 * 4;
					fill = -1;
					len = (t->H + 1) * (t->H + 1) * 4;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) (idx);
						int fill_len_ = (int) (len);

						while (fill_len_-- > 0) {
							*fill_dst_++ = (char) (fill);
						}
					}
#else
					/* Block fill: zero (or, for the value variant, fill with
					 * the low byte of eax) the ebx bytes at edi: bytewise up
					 * to a 4-byte boundary, then dwords, then the tail.
					 * Inputs: edi destination, ebx byte count. Clobbers eax,
					 * ebx, ecx and edi; the compiler saves the ebx and edi it
					 * sees used. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling
					 * emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, idx         ; edi = destination
						mov eax, fill        ; eax = fill value
						mov ebx, len         ; ebx = byte count
						mov ah, al           ; replicate the fill byte into ah
						shl eax, 0x10        ; move the two fill bytes to the high word
						mov ecx, eax         ; copy them
						shr ecx, 0x10        ; back down to the low word
						add eax, ecx         ; eax = fill byte in all four bytes
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L5         ; too short for the aligned path: do it all bytewise
						rep stosb            ; fill one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep stosd            ; fill four bytes at a time
					L5:
						add ecx, ebx         ; ecx = remaining bytes
						rep stosb            ; fill one byte at a time
					}
					/* clang-format on */
#endif
					for (row = 0; row < t->H; row++)
					{
						for (col = 0; col < t->H; col++) {
							p = &map[row * t->H + col];
							if (p[0] == 2) {
								if (col < t->H - 1 && row < t->H - 1 && p[1] == 2 && map[(row + 1) * t->H + col] == 2) {
									nn -= 3;
								}
								else if (col < t->H - 1 && p[1] == 2) {
									nn -= 2;
								}
								else if (row < t->H - 1 && map[(row + 1) * t->H + col] == 2) {
									nn -= 2;
								}
								else if (col < t->H - 1 && row < t->H - 1 && map[(row + 1) * t->H + col + 1] == 2) {
									nn -= 1;
								}
							}
						}
					}
					r->n24 = nn;
					r->p08 = m_alloc(nn * 4, MESH_STR_67A60C);
					r->n30 = count2 * 2;
					r->p10 = m_alloc(r->n30 * 6, MESH_STR_67A5F8);
					r->p00 = m_alloc(r->n30 * 4, MESH_STR_67A5E0);
					p00 = r->p00;
					out = r->p10;
					limitX2 = x == 7 ? t->H - 4 : t->H;
					limitY2 = y == 7 ? t->H - 4 : t->H;
					count = 0;
					r->n30 = 0;
					for (row = 0; row < limitY2; row++) {
						for (col = 0; col < limitX2; col++) {
							if (map[row * t->H + col] != 2) {
								continue;
							}
							v0 = (t->H + 1) * row + col;
							nextRowVertex = (row + 1) * (t->H + 1) + col;
							if (idx[v0] == -1) {
								r->p08[count] =
									(t->mat[(row + t->H * y) * t->W + t->H * x + col] == i ? 0xFF000000 : 0) +
									(row + t->H * y) * t->W + t->H * x + col;
								idx[v0] = count;
								count++;
								jx2 = col != 0 ? t->jitter : 0;
								jy2 = row != 0 ? t->jitter : 0;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx2;
								t->verts[2 * (t->W * (row + hh * y) + hx + col)] =
									((float) (hx + col) * t->vstep + f + f) - jx2;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row;
								f = (float) rand() * flt_inv_32767 * jy2;
								t->verts[2 * (t->W * (row + t->H * y) + hx + col) + 1] = (hy * t->vstep + f + f) - jy2;
							}
							if (idx[v0 + 1] == -1) {
								r->p08[count] =
									(t->mat[(row + t->H * y) * t->W + t->H * x + col + 1] == i ? 0xFF000000 : 0) +
									(row + t->H * y) * t->W + t->H * x + col + 1;
								idx[v0 + 1] = count;
								count++;
								jx2 = col == t->H - 1 ? 0 : t->jitter;
								jy2 = row != 0 ? t->jitter : 0;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx2;
								t->verts[2 * (t->W * (row + hh * y) + hx + col) + 2] =
									((float) (hx + col + 1) * t->vstep + f + f) - jx2;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row;
								f = (float) rand() * flt_inv_32767 * jy2;
								t->verts[2 * (t->W * (row + t->H * y) + hx + col) + 3] = (hy * t->vstep + f + f) - jy2;
							}
							if (idx[nextRowVertex] == -1) {
								r->p08[count] =
									(t->mat[(row + 1 + t->H * y) * t->W + t->H * x + col] == i ? 0xFF000000 : 0) +
									(row + 1 + t->H * y) * t->W + t->H * x + col;
								idx[nextRowVertex] = count;
								count++;
								jx2 = col != 0 ? t->jitter : 0;
								jy2 = row == t->H - 1 ? 0 : t->jitter;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx2;
								t->verts[2 * (t->W * (row + 1 + hh * y) + hx + col)] =
									((float) (hx + col) * t->vstep + f + f) - jx2;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row + 1;
								f = (float) rand() * flt_inv_32767 * jy2;
								t->verts[2 * (t->W * (row + 1 + t->H * y) + hx + col) + 1] =
									(hy * t->vstep + f + f) - jy2;
							}
							if (idx[nextRowVertex + 1] == -1) {
								r->p08[count] =
									(t->mat[(row + 1 + t->H * y) * t->W + t->H * x + col + 1] == i ? 0xFF000000 : 0) +
									(row + 1 + t->H * y) * t->W + t->H * x + col + 1;
								idx[nextRowVertex + 1] = count;
								count++;
								jx2 = col == t->H - 1 ? 0 : t->jitter;
								jy2 = row == t->H - 1 ? 0 : t->jitter;
								hh = t->H;
								hx = hh * x;
								f = (float) rand() * flt_inv_32767 * jx2;
								t->verts[2 * (t->W * (row + 1 + hh * y) + hx + col) + 2] =
									((float) (hx + col + 1) * t->vstep + f + f) - jx2;
								hh = t->H;
								hx = hh * x;
								hy = hh * y + row + 1;
								f = (float) rand() * flt_inv_32767 * jy2;
								t->verts[2 * (t->W * (row + 1 + t->H * y) + hx + col) + 3] =
									(hy * t->vstep + f + f) - jy2;
							}
							if (r->material == 1) {
								v = &bestmap[row * t->H + col];
								if ((*v & 0xf) > 1) {
									(*v)--;
									p00[0] = 1;
									p00[1] = 1;
									r->n28 = 1;
								}
							}
							p00 += 2;
							if ((signed char) t->flags[t->W * (row + t->H * y) + t->H * x + col] < 0) {
								out[0] = idx[v0];
								out[1] = idx[v0 + 1];
								out[2] = idx[nextRowVertex];
								out[3] = idx[nextRowVertex];
								out[4] = idx[v0 + 1];
								out[5] = idx[nextRowVertex + 1];
							}
							else {
								out[0] = idx[nextRowVertex];
								out[1] = idx[v0];
								out[2] = idx[nextRowVertex + 1];
								out[3] = idx[nextRowVertex + 1];
								out[4] = idx[v0];
								out[5] = idx[v0 + 1];
							}
							out += 6;
							r->n30 += 2;
						}
					}
					if (r->n28 == 0) {
						m_FreeTracked(r->p00);
						r->p00 = 0;
					}
					r->n24 = count;
				}
			}
		}
	}
	m_FreeTracked(idx);
	m_FreeTracked(cand);
	m_FreeTracked(bestmap);
	m_FreeTracked(map);
}
#pragma optimize("", on)
