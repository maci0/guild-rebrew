#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdlib.h>
#include <string.h>

#define NO_SCORE 0x40000000
#define MIN(a, b) ((a) < (b) ? (a) : (b))

#pragma optimize("y", off)

/* Copies size bytes from src to dst. */
__inline static void copy0(void* dst, void* src, int count)
{
#ifdef NOASM
	{
		char* copy_dst_ = (char*) (dst);
		const char* copy_src_ = (const char*) (src);
		int copy_len_ = (int) (count);

		while (copy_len_-- > 0) {
			*copy_dst_++ = *copy_src_++;
		}
	}
#else
	/* Block copy: bytewise up to a 4-byte destination boundary, then dwords,
	 * then the tail. Clobbers ebx, ecx, esi and edi; the compiler saves those it
	 * sees used. Asm because the original likely used an inline asm copy macro,
	 * and no MSVC 6 memcpy spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst         ; edi = destination
		mov esi, src         ; esi = source
		mov ebx, count       ; ebx = byte count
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

/* Sets size bytes at dst to 0. */
__inline static void fill0(void* dst, int count)
{
	int n;

	n = count;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst         ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L2         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L2:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
}

/* Sets size bytes at dst to value. */
__inline static void fill_bytes(void* dst, int value, int count)
{
	int fill;

	fill = value;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (dst);
		int fill_len_ = (int) (count);

		while (fill_len_-- > 0) {
			*fill_dst_++ = (char) fill;
		}
	}
#else
	/* Block fill, split like the copy above. Clobbers eax, ebx, ecx and edi.
	 * Asm for the same reason (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, dst         ; edi = destination
		mov eax, fill        ; eax = fill value
		mov ebx, count       ; ebx = byte count
		mov ah, al           ; replicate the fill byte into ah
		shl eax, 0x10        ; move the two fill bytes to the high word
		mov ecx, eax         ; copy them
		shr ecx, 0x10        ; back down to the low word
		add eax, ecx         ; eax = fill byte in all four bytes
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
}

/* Index of the grid point at row r and column c of cell x, y. */
#define POINT(r, c) ((y * floor->floorCellSpan + (r)) * floor->heightGridSide + x * floor->floorCellSpan + (c))

/* A texture coordinate moved by up to jitter in both directions. */
#define JITTERED(point, jitter) ((point) * floor->textureStep + (jitter) * (rand() * 3.051851e-5f) * 2 - (jitter))

/* Sets the texture coordinates of a grid point. Points on the edge of the cell keep their place. */
#define SET_TEXTURE_COORDS(r, c, on_u_edge, on_v_edge)                                                                 \
	u = (on_u_edge) ? 0 : floor->textureJitter;                                                                        \
	v = (on_v_edge) ? 0 : floor->textureJitter;                                                                        \
	floor->textureCoords[POINT(r, c)].u = JITTERED(x * floor->floorCellSpan + (c), u);                                 \
	floor->textureCoords[POINT(r, c)].v = JITTERED(y * floor->floorCellSpan + (r), v)

#define SET_TEXTURE_COORDS2(r, c, on_u_edge, on_v_edge)                                                                \
	u2 = (on_u_edge) ? 0 : floor->textureJitter;                                                                       \
	v2 = (on_v_edge) ? 0 : floor->textureJitter;                                                                       \
	floor->textureCoords[POINT(r, c)].u = JITTERED(x * floor->floorCellSpan + (c), u2);                                \
	floor->textureCoords[POINT(r, c)].v = JITTERED(y * floor->floorCellSpan + (r), v2)

/* Builds the vertex and index lists of each texture for the 8 by 8 cells. A square with one texture goes to the
 * unique list of that texture, a square with several to the blend list of each. The texture set that draws the fewest
 * blended squares twice is searched first. */
/* ADDRESS: GOLDTL 0x0043c640 */
/* ADDRESS: GOLDDETL 0x00435210 */
void d3_BuildTerrainTileMeshes(D3_FLOOR_TL* floor)
{
	unsigned char* squares;
	unsigned char* overdraw;
	unsigned char* best_overdraw;
	int* vertex_map;
	D3_FLOOR_MESH* mesh;
	int* attributes;
	int x, y, i, texture;
	int mask, best_mask, best_score, score, bits;
	int unique_squares, blend_squares;
	int top_left, top_right, bottom_left, bottom_right;
	float u, v, u2, v2;

	for (y = 0; y < floor->heightGridSide - 1; y++) {
		for (x = 0; x < floor->heightGridSide - 1; x++) {
			if (floor->textureMap.up[y * floor->heightGridSide + x] !=
				floor->textureMap.up[(y + 1) * floor->heightGridSide + x + 1]) {
				floor->subdivision[y * floor->heightGridSide + x] |= 0x80;
			}
			else if (
				floor->textureMap.up[y * floor->heightGridSide + x + 1] !=
				floor->textureMap.up[(y + 1) * floor->heightGridSide + x]
			) {
				floor->subdivision[y * floor->heightGridSide + x] &= 0x7f;
			}
		}
	}
	squares = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:MaterialSubMap");
	overdraw = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:OverDrawSubMap");
	best_overdraw = m_alloc(floor->floorCellSpan * floor->floorCellSpan, "d3fl:BestOverDrawSubMap");
	vertex_map = m_alloc((floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int), "d3fl:VertexSubMap");
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			best_mask = -1;
			best_score = NO_SCORE;
			for (mask = 1; mask < 0x100 && best_score > 0; mask++) {
				int row, col;

				for (bits = mask, i = 0; bits > 0; bits >>= 1, i++) {
					if ((bits & 1) == 1 && floor->textureHandles[i] == 0) {
						break;
					}
				}
				if (bits == 0) {
					fill0(overdraw, floor->floorCellSpan * floor->floorCellSpan);
					for (row = y * floor->floorCellSpan;
						 row < MIN(floor->heightGridSide - 1, (y + 1) * floor->floorCellSpan);
						 row++) {
						for (col = x * floor->floorCellSpan;
							 col < MIN(floor->heightGridSide - 1, (x + 1) * floor->floorCellSpan);
							 col++) {
							for (bits = mask, i = 0; i < 8; bits >>= 1, i++) {
								if ((floor->textureMap.up[row * floor->heightGridSide + col] == i ||
									 floor->textureMap.up[row * floor->heightGridSide + col + 1] == i ||
									 floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == i ||
									 floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == i) &&
									!(floor->textureMap.up[row * floor->heightGridSide + col] == i &&
									  floor->textureMap.up[row * floor->heightGridSide + col + 1] == i &&
									  floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == i &&
									  floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == i)) {
									overdraw
										[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
										 x * floor->floorCellSpan] |= 0x10;
									if ((bits & 1) == 1) {
										overdraw
											[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
											 x * floor->floorCellSpan]++;
									}
								}
							}
						}
					}
					score = 0;
					for (row = 0; row < floor->floorCellSpan && score < NO_SCORE; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if ((overdraw[row * floor->floorCellSpan + col] & 0x10) == 0x10) {
								if ((overdraw[row * floor->floorCellSpan + col] & 0xf) == 0) {
									score = NO_SCORE;
									break;
								}
								score += (overdraw[row * floor->floorCellSpan + col] & 0xf) - 1;
							}
						}
					}
					if (score < best_score) {
						best_score = score;
						best_mask = mask;
						copy0(best_overdraw, overdraw, floor->floorCellSpan * floor->floorCellSpan);
					}
				}
			}
			for (i = 0; i < 8; i++) {
				floor->cells[y][x].meshes[i].state = 2;
			}
			if (best_score < NO_SCORE) {
				for (bits = best_mask, i = 0; bits > 0; bits >>= 1, i++) {
					floor->cells[y][x].meshes[i].state = (bits & 1) == 1 ? 1 : 2;
				}
			}
			for (texture = 0; texture < 8; texture++) {
				int row, col;

				mesh = &floor->cells[y][x].meshes[texture];
				blend_squares = 0;
				unique_squares = 0;
				mesh->blendVertexCount = 0;
				mesh->uniqueVertexCount = 0;
				mesh->blendFaceCount = 0;
				mesh->uniqueFaceCount = 0;
				if (mesh->uniqueVertices != 0) {
					m_FreeTracked(mesh->uniqueVertices);
					mesh->uniqueVertices = 0;
				}
				if (mesh->blendVertices != 0) {
					m_FreeTracked(mesh->blendVertices);
					mesh->blendVertices = 0;
				}
				if (mesh->blendVertices != 0) {
					m_FreeTracked(mesh->blendVertices);
					mesh->blendVertices = 0;
				}
				if (mesh->uniqueIndices != 0) {
					m_FreeTracked(mesh->uniqueIndices);
					mesh->uniqueIndices = 0;
				}
				if (mesh->blendIndices != 0) {
					m_FreeTracked(mesh->blendIndices);
					mesh->blendIndices = 0;
				}
				if (mesh->blendAttributes != 0) {
					m_FreeTracked(mesh->blendAttributes);
					mesh->blendAttributes = 0;
				}
				fill0(squares, floor->floorCellSpan * floor->floorCellSpan);
				for (row = y * floor->floorCellSpan;
					 row < MIN(floor->heightGridSide - 1, (y + 1) * floor->floorCellSpan);
					 row++) {
					for (col = x * floor->floorCellSpan;
						 col < MIN(floor->heightGridSide - 1, (x + 1) * floor->floorCellSpan);
						 col++) {
						if (floor->textureMap.up[row * floor->heightGridSide + col] == texture &&
							floor->textureMap.up[row * floor->heightGridSide + col + 1] == texture &&
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == texture &&
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == texture) {
							squares
								[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
								 x * floor->floorCellSpan] = 1;
							unique_squares++;
						}
						else if (
							floor->textureMap.up[row * floor->heightGridSide + col] == texture ||
							floor->textureMap.up[row * floor->heightGridSide + col + 1] == texture ||
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col] == texture ||
							floor->textureMap.up[(row + 1) * floor->heightGridSide + col + 1] == texture
						) {
							squares
								[(row - y * floor->floorCellSpan) * floor->floorCellSpan + col -
								 x * floor->floorCellSpan] = 2;
							blend_squares++;
						}
					}
				}
				if (unique_squares > 0) {
					int vertices, count, rows, cols;
					unsigned short* indices;

					vertices = unique_squares * 4;
					fill_bytes(vertex_map, -1, (floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int));
					for (row = 0; row < floor->floorCellSpan; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if (squares[row * floor->floorCellSpan + col] == 1) {
								if (col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[row * floor->floorCellSpan + col + 1] == 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 1) {
									vertices -= 3;
								}
								else if (
									col < floor->floorCellSpan - 1 && squares[row * floor->floorCellSpan + col + 1] == 1
								) { /* native keeps both branches; NOLINT(bugprone-branch-clone) */
									vertices -= 2;
								}
								else if (
									row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 1
								) {
									vertices -= 2;
								}
								else if (
									col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col + 1] == 1
								) {
									vertices -= 1;
								}
							}
						}
					}
					mesh->uniqueVertexCount = vertices;
					mesh->uniqueVertices = m_alloc(vertices * sizeof(int), "d3fl:UniqueVertexIndices");
					mesh->uniqueFaceCount = unique_squares * 2;
					mesh->uniqueIndices =
						m_alloc(mesh->uniqueFaceCount * 3 * sizeof(unsigned short), "d3fl:UniqueIndices");
					indices = mesh->uniqueIndices;
					if (x == 7) {
						cols = floor->floorCellSpan - 4;
					}
					else {
						cols = floor->floorCellSpan;
					}
					if (y == 7) {
						rows = floor->floorCellSpan - 4;
					}
					else {
						rows = floor->floorCellSpan;
					}
					count = 0;
					mesh->uniqueFaceCount = 0;
					for (row = 0; row < rows; row++) {
						for (col = 0; col < cols; col++) {
							if (squares[row * floor->floorCellSpan + col] == 1) {
								top_left = row * (floor->floorCellSpan + 1) + col;
								top_right = row * (floor->floorCellSpan + 1) + col + 1;
								bottom_left = (row + 1) * (floor->floorCellSpan + 1) + col;
								bottom_right = (row + 1) * (floor->floorCellSpan + 1) + col + 1;

								if (vertex_map[top_left] == -1) {
									mesh->uniqueVertices[count] = POINT(row, col) + 0xff000000;
									vertex_map[top_left] = count;
									count++;
									SET_TEXTURE_COORDS(row, col, col == 0, row == 0);
								}
								if (vertex_map[top_right] == -1) {
									mesh->uniqueVertices[count] = POINT(row, col + 1) + 0xff000000;
									vertex_map[top_right] = count;
									count++;
									SET_TEXTURE_COORDS(row, col + 1, col == floor->floorCellSpan - 1, row == 0);
								}
								if (vertex_map[bottom_left] == -1) {
									mesh->uniqueVertices[count] = POINT(row + 1, col) + 0xff000000;
									vertex_map[bottom_left] = count;
									count++;
									SET_TEXTURE_COORDS(row + 1, col, col == 0, row == floor->floorCellSpan - 1);
								}
								if (vertex_map[bottom_right] == -1) {
									mesh->uniqueVertices[count] = POINT(row + 1, col + 1) + 0xff000000;
									vertex_map[bottom_right] = count;
									count++;
									SET_TEXTURE_COORDS(
										row + 1,
										col + 1,
										col == floor->floorCellSpan - 1,
										row == floor->floorCellSpan - 1
									);
								}
								if (floor->subdivision[POINT(row, col)] & 0x80) {
									indices[0] = vertex_map[top_left];
									indices[1] = vertex_map[top_right];
									indices[2] = vertex_map[bottom_left];
									indices[3] = vertex_map[bottom_left];
									indices[4] = vertex_map[top_right];
									indices[5] = vertex_map[bottom_right];
									indices += 6;
								}
								else {
									indices[0] = vertex_map[bottom_left];
									indices[1] = vertex_map[top_left];
									indices[2] = vertex_map[bottom_right];
									indices[3] = vertex_map[bottom_right];
									indices[4] = vertex_map[top_left];
									indices[5] = vertex_map[top_right];
									indices += 6;
								}
								mesh->uniqueFaceCount += 2;
							}
						}
					}
					mesh->uniqueVertexCount = count;
				}
				if (blend_squares > 0) {
					int vertices, count, rows, cols;
					unsigned short* indices;

					vertices = blend_squares * 4;
					mesh->blended = 0;
					fill_bytes(vertex_map, -1, (floor->floorCellSpan + 1) * (floor->floorCellSpan + 1) * sizeof(int));
					for (row = 0; row < floor->floorCellSpan; row++) {
						for (col = 0; col < floor->floorCellSpan; col++) {
							if (squares[row * floor->floorCellSpan + col] == 2) {
								if (col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[row * floor->floorCellSpan + col + 1] == 2 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 2) {
									vertices -= 3;
								}
								else if (
									col < floor->floorCellSpan - 1 && squares[row * floor->floorCellSpan + col + 1] == 2
								) { /* native keeps both branches; NOLINT(bugprone-branch-clone) */
									vertices -= 2;
								}
								else if (
									row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col] == 2
								) {
									vertices -= 2;
								}
								else if (
									col < floor->floorCellSpan - 1 && row < floor->floorCellSpan - 1 &&
									squares[(row + 1) * floor->floorCellSpan + col + 1] == 2
								) {
									vertices -= 1;
								}
							}
						}
					}
					mesh->blendVertexCount = vertices;
					mesh->blendVertices = m_alloc(vertices * sizeof(int), "d3fl:BlendVertexIndices");
					mesh->blendFaceCount = blend_squares * 2;
					mesh->blendIndices =
						m_alloc(mesh->blendFaceCount * 3 * sizeof(unsigned short), "d3fl:BlendIndices");
					indices = mesh->blendIndices;
					mesh->blendAttributes = m_alloc(mesh->blendFaceCount * sizeof(int), "d3fl:BlendAttributes");
					attributes = mesh->blendAttributes;
					cols = x == 7 ? floor->floorCellSpan - 4 : floor->floorCellSpan;
					rows = y == 7 ? floor->floorCellSpan - 4 : floor->floorCellSpan;
					count = 0;
					mesh->blendFaceCount = 0;
					for (row = 0; row < rows; row++) {
						for (col = 0; col < cols; col++) {
							if (squares[row * floor->floorCellSpan + col] == 2) {
								top_left = row * (floor->floorCellSpan + 1) + col;
								top_right = row * (floor->floorCellSpan + 1) + col + 1;
								bottom_left = (row + 1) * (floor->floorCellSpan + 1) + col;
								bottom_right = (row + 1) * (floor->floorCellSpan + 1) + col + 1;

								if (vertex_map[top_left] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row, col)] == texture ? 0xff000000 : 0) +
										POINT(row, col);
									vertex_map[top_left] = count;
									count++;
									SET_TEXTURE_COORDS2(row, col, col == 0, row == 0);
								}
								if (vertex_map[top_right] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row, col + 1)] == texture ? 0xff000000 : 0) +
										POINT(row, col + 1);
									vertex_map[top_right] = count;
									count++;
									SET_TEXTURE_COORDS2(row, col + 1, col == floor->floorCellSpan - 1, row == 0);
								}
								if (vertex_map[bottom_left] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row + 1, col)] == texture ? 0xff000000 : 0) +
										POINT(row + 1, col);
									vertex_map[bottom_left] = count;
									count++;
									SET_TEXTURE_COORDS2(row + 1, col, col == 0, row == floor->floorCellSpan - 1);
								}
								if (vertex_map[bottom_right] == -1) {
									mesh->blendVertices[count] =
										(floor->textureMap.up[POINT(row + 1, col + 1)] == texture ? 0xff000000 : 0) +
										POINT(row + 1, col + 1);
									vertex_map[bottom_right] = count;
									count++;
									SET_TEXTURE_COORDS2(
										row + 1,
										col + 1,
										col == floor->floorCellSpan - 1,
										row == floor->floorCellSpan - 1
									);
								}
								if (mesh->state == 1 && (best_overdraw[row * floor->floorCellSpan + col] & 0xf) > 1) {
									best_overdraw[row * floor->floorCellSpan + col]--;
									attributes[1] = attributes[0] = 1;
									mesh->blended = 1;
								}
								attributes += 2;
								if (floor->subdivision[POINT(row, col)] & 0x80) {
									indices[0] = vertex_map[top_left];
									indices[1] = vertex_map[top_right];
									indices[2] = vertex_map[bottom_left];
									indices[3] = vertex_map[bottom_left];
									indices[4] = vertex_map[top_right];
									indices[5] = vertex_map[bottom_right];
									indices += 6;
								}
								else {
									indices[0] = vertex_map[bottom_left];
									indices[1] = vertex_map[top_left];
									indices[2] = vertex_map[bottom_right];
									indices[3] = vertex_map[bottom_right];
									indices[4] = vertex_map[top_left];
									indices[5] = vertex_map[top_right];
									indices += 6;
								}
								mesh->blendFaceCount += 2;
							}
						}
					}
					if (mesh->blended == 0) {
						m_FreeTracked(mesh->blendAttributes);
						mesh->blendAttributes = 0;
					}
					mesh->blendVertexCount = count;
				}
			}
		}
	}
	m_FreeTracked(vertex_map);
	m_FreeTracked(overdraw);
	m_FreeTracked(best_overdraw);
	m_FreeTracked(squares);
}

#pragma optimize("", on)
