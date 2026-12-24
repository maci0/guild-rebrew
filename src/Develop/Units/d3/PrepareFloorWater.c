#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_chunk.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
static char str_d3_fl_Water_strips[] = "d3_fl:Water(strips)";
static char str_d3fl_TileRegions[] = "d3fl:TileRegions";

char* d3_FindTextureByName(const char* name);
#if !defined(REBREW_GOLD)
int d3_LoadOrReuseTexture(char* name, unsigned int style, unsigned int flags, unsigned int control);
#endif
void d3_LoadTextureSurfaceTl(void* obj);
void d3_AddRefTexture(void* tex, char all);

extern int d3_Direct3DDevice8;
extern unsigned long d3_LastReleaseRefCount;

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/* ADDRESS: GOLDTL 0x0043c0d0 */
/* ADDRESS: GOLDDETL 0x00434d90 */
/* ADDRESS: GOLD 0x004402f0 */
/* ADDRESS: GOLDDE 0x004402f0 */
void d3_InterpolateByteSpan(unsigned char* buf, int x0, int x1, unsigned char c0, unsigned char c1)
{
	float schritt;
	float wert;
	int i;

	schritt = (float) (c1 - c0) / (x1 - x0);
	wert = c0;
	for (i = x0; i <= x1; i++) {
		buf[i] = (wert + 0.5f);
		wert += schritt;
	}
}

#pragma optimize("y", off)

typedef union WATER_TEXTURE_STYLE {
	unsigned int value;
	unsigned char alpha;
} WATER_TEXTURE_STYLE;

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
	void* d;
	int n;

	n = count;
	d = dst;
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d);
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
		mov edi, d         ; edi = destination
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

#if !defined(REBREW_GOLD)
/* The fields of a texture this function reads. */
typedef struct WATER_TEXTURE {
	char pad00[0x58];
	unsigned int style;
} WATER_TEXTURE;

typedef struct WATER_DEVICE_VIEW WATER_DEVICE_VIEW;

typedef struct WATER_DEVICE_VTABLE {
	void* methods00[24];
	long(__stdcall* CreateIndexBuffer)(WATER_DEVICE_VIEW*, unsigned int, unsigned long, int, int, D3_INDEX_BUFFER**);
} WATER_DEVICE_VTABLE;

struct WATER_DEVICE_VIEW {
	WATER_DEVICE_VTABLE* vtbl;
};

#define WATER_DEVICE ((WATER_DEVICE_VIEW*) d3_Direct3DDevice8)

/* ADDRESS: GOLDTL 0x0043db70 */
/* ADDRESS: GOLDDETL 0x00436740 */
void PrepareFloorWater(D3_FLOOR_TL* floor)
{
	char name[64];
	char text[256];
	unsigned char used[256];
	D3_FLOOR_MATERIAL* materials;
	D3_FLOOR_CELL* cell;
	D3_FLOOR_WATER_ROW* strip;
	WATER_DRAW_RECORD* records;
	WATER_TEXTURE* texture;
	WATER_TEXTURE_STYLE style;
	unsigned char* water_mask;
	unsigned char* regions;
	unsigned char found;
	unsigned char open;
	unsigned char inside;
	unsigned char value;
	unsigned char start_value;
	unsigned char end_value;
	int old_count;
	int first;
	int row;
	int col;
	int x;
	int y;
	int i;
	int pos;
	int index;
	int start;
	int cell_col;
	int cell_row;
	unsigned char corners;
	int last_x;
	int last_y;
	int vertex_count;
	int face_count;
	int size;
	int draw_count;
	int region;
	unsigned int tag;
	int index_count;
	int first_index;
	int minimum;
	int maximum;
	int a;
	int b;
	int c;

	old_count = floor->waterRegionCount;
	floor->waterRegionCount = 0;
	if (floor->waterTextureSlot == 0xff) {
		for (i = 0; i < 8; i++) {
			strcpy(name, floor->textureNames + i * 0x40);
			_strupr(name);
			if (strstr(name, "WASSER")) {
				floor->waterTextureSlot = i;
				break;
			}
		}
	}
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			floor->cells[y][x].waterCellEnabled = 0;
		}
	}
	if (floor->waterTextureSlot < 0xff) {
		found = 0;
		water_mask = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(water_mask)");
		for (y = 0; y < floor->heightGridSide - 4; y++) {
			for (x = 0; x < floor->heightGridSide - 4; x++) {
				pos = y * floor->heightGridSide + x;
				if (floor->textureMap.up[pos] == floor->waterTextureSlot) {
					found = 1;
					i = y / floor->floorCellSpan;
					cell_col = x / floor->floorCellSpan;
					cell = &floor->cells[i][cell_col];
					cell->waterCellEnabled = 1;
					if (y % floor->floorCellSpan == 0 && y > 0) {
						floor->cells[i - 1][cell_col].waterCellEnabled = 1;
					}
					if (x % floor->floorCellSpan == 0 && x > 0) {
						floor->cells[i][cell_col - 1].waterCellEnabled = 1;
					}
					if (x % floor->floorCellSpan == 0 && x > 0 && y % floor->floorCellSpan == 0 && y > 0) {
						floor->cells[i - 1][cell_col - 1].waterCellEnabled = 1;
					}
					water_mask[pos] = 0xff;
					index = y * floor->heightGridSide + ((x - 1) & floor->gridWrapMask);
					water_mask[index] = 0xff;
					water_mask[((x + 1) & floor->gridWrapMask) + y * floor->heightGridSide] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide + ((x - 1) & floor->gridWrapMask)] =
							0xff;
					(water_mask + ((y - 1) & floor->gridWrapMask) * floor->heightGridSide)[x] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide + ((x + 1) & floor->gridWrapMask)] =
							0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide + ((x - 1) & floor->gridWrapMask)] =
							0xff;
					(water_mask + ((y + 1) & floor->gridWrapMask) * floor->heightGridSide)[x] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide + ((x + 1) & floor->gridWrapMask)] =
							0xff;
				}
			}
		}
		if (found) {
			if (floor->waterHeightMap.up) {
				for (index = 0; index < floor->heightGridSide * floor->heightGridSide; index++) {
					floor->waterHeightMap.up[index] &= water_mask[index];
					if (water_mask[index] == 0xff && floor->waterHeightMap.up[index] == 0) {
						floor->waterHeightMap.up[index] = 0xff;
					}
				}
			}
			else {
				floor->waterHeightMap.vp =
					m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(height)");
				copy0(floor->waterHeightMap.vp, water_mask, floor->heightGridSide * floor->heightGridSide);
			}
			for (row = 0; row < floor->heightGridSide; row++) {
				open = 0;
				for (col = 0; col < floor->heightGridSide; col++) {
					index = row * floor->heightGridSide + col;
					if (floor->waterHeightMap.up[index] == 0xff && !open) {
						open = 1;
						start = col;
						if (col > 0 && floor->waterHeightMap.up[index - 1] > 0) {
							start_value = MAX(1, floor->waterHeightMap.up[index - 1]);
						}
						else {
							start_value = MAX(1, floor->heightMap.up[index] - 2);
						}
					}
					else if (floor->waterHeightMap.up[index] != 0xff && open) {
						open = 0;
						if (floor->waterHeightMap.up[index] > 0) {
							end_value = MAX(1, floor->waterHeightMap.up[index]);
						}
						else {
							end_value = MAX(1, floor->heightMap.up[index - 1] - 2);
						}
						d3_InterpolateByteSpan(
							floor->waterHeightMap.up + row * floor->heightGridSide,
							start,
							col - 1,
							start_value,
							end_value
						);
					}
				}
				if (open) {
					end_value = MAX(1, floor->heightMap.up[(row + 1) * floor->heightGridSide - 1] - 2);
					d3_InterpolateByteSpan(
						floor->waterHeightMap.up + row * floor->heightGridSide,
						start,
						floor->heightGridSide - 1,
						start_value,
						end_value
					);
				}
			}
			for (row = 0; row < floor->heightGridSide; row++) {
				for (col = 0; col < floor->heightGridSide; col++) {
					corners = floor->textureMap.up[row * floor->heightGridSide + col] == floor->waterTextureSlot;
					corners = (corners << 1) |
							  (floor->textureMap.up[((row + 1) & floor->gridWrapMask) * floor->heightGridSide + col] ==
							   floor->waterTextureSlot);
					corners = (corners << 1) |
							  (floor->textureMap.up[row * floor->heightGridSide + ((col + 1) & floor->gridWrapMask)] ==
							   floor->waterTextureSlot);
					corners = (corners << 1) | (floor->textureMap
													.up[((row + 1) & floor->gridWrapMask) * floor->heightGridSide +
														((col + 1) & floor->gridWrapMask)] == floor->waterTextureSlot);
					switch (corners) {
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						floor->subdivision[row * floor->heightGridSide + col] &= 0x7f;
						break;
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						floor->subdivision[row * floor->heightGridSide + col] |= 0x80;
						break;
					}
				}
			}
			regions = m_alloc(floor->heightGridSide * floor->heightGridSide, "d3_fl:Water(CalcRegions)");
			fill_bytes(regions, 0xff, floor->heightGridSide * floor->heightGridSide);
			for (y = 0; y < floor->heightGridSide - 1; y++) {
				for (x = 0; x < floor->heightGridSide - 1; x++) {
					if (regions[y * floor->heightGridSide + x] == 0xff &&
						floor->waterHeightMap.up[y * floor->heightGridSide + x] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide + x] > 0 &&
						floor->waterHeightMap.up[y * floor->heightGridSide + x + 1] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide + x + 1] > 0) {
						pos = y * floor->heightGridSide + x;
						regions[pos] = 0xfe;
					}
				}
			}
			for (y = 0; y < floor->heightGridSide - 1; y++) {
				for (x = 0; x < floor->heightGridSide - 1; x++) {
					if (regions[y * floor->heightGridSide + x] == 0xfe) {
						d3_FillWaterRegion(regions, floor->heightGridSide, x, y, 0xfe, floor->waterRegionCount++);
					}
				}
			}
			if (floor->waterRegionCount != old_count) {
				materials = m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(Regions)");
				if (old_count > floor->waterRegionCount) {
					copy0(materials, (void*) floor->waterRegions, floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL));
				}
				else {
					first = 0;
					if (old_count > 0) {
						copy0(materials, (void*) floor->waterRegions, old_count * sizeof(D3_FLOOR_MATERIAL));
						first = old_count;
					}
					texture = (WATER_TEXTURE*) d3_FindTextureByName("EF_WASS_06A_2T_W_AN0");
					if (!texture) {
						style.value = 0;
						style.alpha = 0xac;
						texture = (WATER_TEXTURE*) d3_LoadOrReuseTexture("EF_WASS_06A_2T_W_AN0", style.value, 0, 0);
						if (texture) {
							d3_LoadTextureSurfaceTl(texture);
						}
					}
					for (row = first; row < floor->waterRegionCount; row++) {
						materials[row].active_texture = (int) texture;
						materials[row].base_texture = (char*) texture;
						if (texture) {
							*(int*) &materials[row].brightness_base = *(int*) &texture->style;
							if (first < floor->waterRegionCount - 1) {
								d3_AddRefTexture(texture, 1);
							}
						}
						else {
							*(int*) &materials[row].brightness_base = 0;
						}
						materials[row].brightness_scale = 63.0f;
						materials[row].wave_phase_rate[0] = 0.023f;
						materials[row].wave_phase_rate[1] = 0.02f;
						materials[row].wave_phase_rate[2] = 0.027f;
						materials[row].wave_phase_rate[3] = 0.03f;
						materials[row].wave_amplitude[0] = 1.0f;
						materials[row].wave_amplitude[1] = 1.0f;
						materials[row].wave_amplitude[2] = 1.0f;
						materials[row].wave_amplitude[3] = 31.0f;
						materials[row].u_scroll_rate = 0.0f;
						materials[row].v_scroll_rate = 0.0f;
						materials[row].last_update_time = gm_GameTicks;
						materials[row].v_scroll = 0.0f;
						materials[row].u_scroll = 0.0f;
						materials[row].wave_phase[0] = 0.0f;
						materials[row].wave_phase[1] = 0.0f;
						materials[row].wave_phase[2] = 0.0f;
						materials[row].wave_phase[3] = 0.0f;
					}
				}
				if (floor->waterRegions) {
					m_FreeTracked((void*) floor->waterRegions);
					floor->waterRegions = 0;
				}
				floor->waterRegions = (int) materials;
			}
			for (row = 0; row < 8; row++) {
				for (col = 0; col < 8; col++) {
					if (floor->cells[row][col].waterCellEnabled) {
						unsigned short* indices;

						cell = &floor->cells[row][col];
						if (!cell->waterSpanMap) {
							cell->waterSpanMap = m_alloc(
								floor->floorCellSpan * floor->floorCellSpan / 2 * sizeof(D3_FLOOR_WATER_ROW),
								str_d3_fl_Water_strips
							);
						}
						strip = cell->waterSpanMap;
						vertex_count = 0;
						face_count = 0;
						last_y = row == 7 ? floor->heightGridSide - 4 : (row + 1) * floor->floorCellSpan;
						for (y = row * floor->floorCellSpan; y <= last_y; y++) {
							inside = 0;
							last_x = col == 7 ? floor->heightGridSide - 4 : (col + 1) * floor->floorCellSpan;
							for (x = col * floor->floorCellSpan; x <= last_x; x++) {
								index = (y & floor->gridWrapMask) * floor->heightGridSide + (x & floor->gridWrapMask);
								if (!inside) {
									if (floor->waterHeightMap.up[index] > 0 &&
										((y < (row + 1) * floor->floorCellSpan &&
										  x < (col + 1) * floor->floorCellSpan && regions[index] < 0xff) ||
										 (y > row * floor->floorCellSpan &&
										  regions[index - floor->heightGridSide] < 0xff) ||
										 (x > col * floor->floorCellSpan && regions[index - 1] < 0xff))) {
										inside = 1;
										strip->row = y;
										strip->first = x;
										strip->f00 = vertex_count;
										strip->material = 0xff;
									}
								}
								else if (floor->waterHeightMap.up[index] == 0) {
									inside = 0;
									strip->last = x - 1;
									if (strip->first < strip->last) {
										vertex_count += strip->last - strip->first + 1;
										strip++;
									}
								}
								if (y < (row + 1) * floor->floorCellSpan && x < (col + 1) * floor->floorCellSpan &&
									regions[index] < 0xff) {
									face_count += 2;
								}
							}
							if (inside) {
								strip->last = (col + 1) * floor->floorCellSpan;
								if (strip->first < strip->last) {
									vertex_count += strip->last - strip->first + 1;
									strip++;
								}
							}
						}
						strip->row = -1;
						if (cell->vertexBuffer && cell->waterVertexCount != vertex_count) {
							d3_LastReleaseRefCount = cell->vertexBuffer->vtbl->Release(cell->vertexBuffer);
							cell->vertexBuffer = 0;
						}
						cell->waterVertexCount = vertex_count;
						if (cell->indexBuffer && cell->waterFaceCount != face_count) {
							d3_LastReleaseRefCount = cell->indexBuffer->vtbl->Release(cell->indexBuffer);
							cell->indexBuffer = 0;
						}
						cell->waterFaceCount = face_count;
						if (!cell->indexBuffer) {
							WATER_DEVICE->vtbl->CreateIndexBuffer(
								WATER_DEVICE,
								face_count * 3 * sizeof(short),
								8,
								0x65,
								1,
								&cell->indexBuffer
							);
						}
						fill0(used, sizeof(used));
						draw_count = 0;
						for (y = row * floor->floorCellSpan; y < (row + 1) * floor->floorCellSpan; y++) {
							for (x = col * floor->floorCellSpan; x < (col + 1) * floor->floorCellSpan; x++) {
								index = (y & floor->gridWrapMask) * floor->heightGridSide + (x & floor->gridWrapMask);
								tag = regions[index];
								if (!used[tag]) {
									used[tag] = 1;
									if (tag < 0xff) {
										draw_count++;
									}
								}
							}
						}
						if (cell->waterDrawRecords && cell->waterDrawRecordCount != draw_count) {
							m_FreeTracked(cell->waterDrawRecords);
							cell->waterDrawRecords = 0;
						}
						cell->waterDrawRecordCount = draw_count;
						if (!cell->waterDrawRecords) {
							cell->waterDrawRecords =
								m_alloc(draw_count * sizeof(WATER_DRAW_RECORD), str_d3fl_TileRegions);
						}
						index_count = 0;
						cell->indexBuffer->vtbl->Lock(cell->indexBuffer, 0, 0, &indices, 0);
						i = 0;
						for (region = 0; region < 0xff; region++) {
							if (used[region]) {
								first_index = index_count;
								minimum = 0x40000000;
								maximum = 0;
								for (y = row * floor->floorCellSpan; y < (row + 1) * floor->floorCellSpan; y++) {
									for (x = col * floor->floorCellSpan; x < (col + 1) * floor->floorCellSpan; x++) {
										index = (y & floor->gridWrapMask) * floor->heightGridSide +
												(x & floor->gridWrapMask);
										if (regions[index] == region) {
											a = d3_MapWaterRangeIndex((char*) cell, x, y, regions[index]);
											b = d3_MapWaterRangeIndex((char*) cell, x + 1, y + 1, regions[index]);
											c = d3_MapWaterRangeIndex((char*) cell, x, y + 1, regions[index]);
											minimum = MIN(a, MIN(b, MIN(c, minimum)));
											maximum = MAX(a, MAX(b, MAX(c, maximum)));
											indices[0] = a;
											indices[1] = b;
											indices[2] = c;
											a = d3_MapWaterRangeIndex((char*) cell, x, y, regions[index]);
											b = d3_MapWaterRangeIndex((char*) cell, x + 1, y, regions[index]);
											c = d3_MapWaterRangeIndex((char*) cell, x + 1, y + 1, regions[index]);
											minimum = MIN(a, MIN(b, MIN(c, minimum)));
											maximum = MAX(a, MAX(b, MAX(c, maximum)));
											indices[3] = a;
											indices[4] = b;
											indices[5] = c;
											indices += 6;
											index_count += 6;
										}
									}
								}
								cell->waterDrawRecords[i].first_index = first_index;
								cell->waterDrawRecords[i].face_count = (index_count - first_index) / 3;
								cell->waterDrawRecords[i].first_vertex = minimum;
								cell->waterDrawRecords[i].vertex_count = maximum - minimum + 1;
								cell->waterDrawRecords[i].material = (D3_FLOOR_MATERIAL*) floor->waterRegions + region;
								i++;
							}
						}
						cell->indexBuffer->vtbl->Unlock(cell->indexBuffer);
						size = floor->floorCellSpan * floor->floorCellSpan / 2;
						strip = cell->waterSpanMap;
						i = 0;
						while (strip->row != -1) {
							if (strip->material == 0xff) {
								sprintf(
									text,
									"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
									strip->row,
									strip->first,
									strip->last,
									strip->f00,
									floor->heightGridSide
								);
								memmove(strip, strip + 1, (size - (i + 1)) * sizeof(D3_FLOOR_WATER_ROW));
								size--;
							}
							else {
								strip++;
								i++;
							}
						}
					}
				}
			}
			m_FreeTracked(regions);
		}
		else {
			floor->waterTextureSlot = 0xff;
		}
		m_FreeTracked(water_mask);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			cell = &floor->cells[row][col];
			if (!cell->waterCellEnabled) {
				if (cell->waterSpanMap) {
					m_FreeTracked(cell->waterSpanMap);
					cell->waterSpanMap = 0;
				}
				if (cell->waterDrawRecords) {
					m_FreeTracked(cell->waterDrawRecords);
					cell->waterDrawRecords = 0;
				}
				if (cell->indexBuffer) {
					d3_LastReleaseRefCount = cell->indexBuffer->vtbl->Release(cell->indexBuffer);
					cell->indexBuffer = 0;
				}
				if (cell->vertexBuffer) {
					d3_LastReleaseRefCount = cell->vertexBuffer->vtbl->Release(cell->vertexBuffer);
					cell->vertexBuffer = 0;
				}
			}
		}
	}
	if (floor->waterTextureSlot == 0xff) {
		if (floor->waterRegions) {
			for (i = 0; i < floor->waterRegionCount; i++) {
				d3_ReleaseTexture((int) ((D3_FLOOR_MATERIAL*) floor->waterRegions)[i].base_texture);
			}
			m_FreeTracked((void*) floor->waterRegions);
			floor->waterRegions = 0;
		}
		floor->waterRegionCount = 0;
		if (floor->waterHeightMap.vp) {
			m_FreeTracked(floor->waterHeightMap.vp);
			floor->waterHeightMap.vp = 0;
		}
	}
	floor->renderFlags |= 1;
}
#else
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_material.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

char* d3_FindTextureByName(const char* name);
void d3_AddRefTexture(void* texture, char all);

/* Sets up a water face over the grid corners a, b and c. */
#define WATER_FACE(face, xa, ya, xb, yb, xc, yc, coords)                                                               \
	(face)->material = regions[index];                                                                                 \
	(face)->texture = 0;                                                                                               \
	(face)->v_scroll = 0.0f;                                                                                           \
	(face)->u_scroll = 0.0f;                                                                                           \
	(face)->flags = 0;                                                                                                 \
	(face)->f18 = 16.0f;                                                                                               \
	(face)->vertices[0] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xa, ya, (face)->material);             \
	(face)->vertices[1] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xb, yb, (face)->material);             \
	(face)->vertices[2] = (D3_FLOOR_VERTEX*) d3_FindMappedVertex((char*) chunk, xc, yc, (face)->material);             \
	(face)->uv = (coords)

/* Attested name; Gold's tiles own raw geometry rather than TL's COM buffers. */
/* ADDRESS: GOLD 0x00440360 */
/* ADDRESS: GOLDDE 0x00440360 */
void PrepareFloorWater(D3_FLOOR_GOLD* floor)
{
	char name[64];
	char text[256];
	D3_FLOOR_MATERIAL* materials;
	D3_FLOOR_CHUNK* chunk;
	D3_FLOOR_WATER_ROW* strip;
	D3_FLOOR_VERTEX* vertices;
	D3_FLOOR_FACE* face;
	SCENE_RESOURCE* texture;
	WATER_TEXTURE_STYLE style;
	unsigned char* water_mask;
	unsigned char* regions;
	unsigned char found;
	unsigned char open;
	unsigned char inside;
	unsigned char value;
	unsigned char start_value;
	unsigned char end_value;
	int old_count;
	int first;
	int row;
	int col;
	int x;
	int y;
	int i;
	int index;
	int start;
	int cell_col;
	int cell_row;
	unsigned char corners;
	int last_x;
	int last_y;
	int vertex_count;
	int face_count;
	int size;
	int offset;

	old_count = floor->waterRegionCount;
	floor->waterRegionCount = 0;
	if (floor->waterTextureSlot.u8 == 0xff) {
		for (i = 0; i < 8; i++) {
			strcpy(name, floor->textureNames + i * 0x40);
			_strupr(name);
			if (strstr(name, "WASSER")) {
				floor->waterTextureSlot.u8 = i;
				break;
			}
		}
	}
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			floor->chunks[y][x].has_water = 0;
		}
	}
	if (floor->waterTextureSlot.u8 < 0xff) {
		found = 0;
		water_mask = m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(water_mask)");
		for (y = 0; y < floor->heightGridSide.s32 - 4; y++) {
			for (x = 0; x < floor->heightGridSide.s32 - 4; x++) {
				index = y * floor->heightGridSide.u32 + x;
				if (floor->textureMap[index] == floor->waterTextureSlot.u8) {
					found = 1;
					cell_row = y / floor->floorCellSpan.s32;
					cell_col = x / floor->floorCellSpan.s32;
					floor->chunks[cell_row][cell_col].has_water = 1;
					if (y % floor->floorCellSpan.s32 == 0 && y > 0) {
						floor->chunks[cell_row - 1][cell_col].has_water = 1;
					}
					if (x % floor->floorCellSpan.s32 == 0 && x > 0) {
						floor->chunks[cell_row][cell_col - 1].has_water = 1;
					}
					if (x % floor->floorCellSpan.s32 == 0 && x > 0 && y % floor->floorCellSpan.s32 == 0 && y > 0) {
						floor->chunks[cell_row - 1][cell_col - 1].has_water = 1;
					}
					water_mask[index] = 0xff;
					water_mask[((x - 1) & floor->gridWrapMask) + y * floor->heightGridSide.u32] = 0xff;
					water_mask[((x + 1) & floor->gridWrapMask) + y * floor->heightGridSide.u32] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x - 1) & floor->gridWrapMask)] = 0xff;
					(water_mask + ((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32)[x] = 0xff;
					water_mask
						[((y - 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x + 1) & floor->gridWrapMask)] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x - 1) & floor->gridWrapMask)] = 0xff;
					(water_mask + ((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32)[x] = 0xff;
					water_mask
						[((y + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
						 ((x + 1) & floor->gridWrapMask)] = 0xff;
				}
			}
		}
		if (found) {
			if (floor->waterHeightMap.up) {
				for (index = 0; index < floor->heightGridSide.s32 * floor->heightGridSide.s32; index++) {
					floor->waterHeightMap.up[index] &= water_mask[index];
					if (water_mask[index] == 0xff && floor->waterHeightMap.up[index] == 0) {
						floor->waterHeightMap.up[index] = 0xff;
					}
				}
			}
			else {
				floor->waterHeightMap.vp =
					m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(height)");
				copy0(floor->waterHeightMap.vp, water_mask, floor->heightGridSide.s32 * floor->heightGridSide.s32);
			}
			for (row = 0; row < floor->heightGridSide.s32; row++) {
				open = 0;
				for (col = 0; col < floor->heightGridSide.s32; col++) {
					index = row * floor->heightGridSide.u32 + col;
					if (floor->waterHeightMap.up[index] == 0xff && !open) {
						open = 1;
						start = col;
						if (col > 0 && floor->waterHeightMap.up[index - 1] > 0) {
							start_value = MAX(1, floor->waterHeightMap.up[index - 1]);
						}
						else {
							start_value = MAX(1, floor->heightMap.up[index] - 2);
						}
					}
					else if (floor->waterHeightMap.up[index] != 0xff && open) {
						open = 0;
						if (floor->waterHeightMap.up[index] > 0) {
							end_value = MAX(1, floor->waterHeightMap.up[index]);
						}
						else {
							end_value = MAX(1, floor->heightMap.up[index - 1] - 2);
						}
						d3_InterpolateByteSpan(
							floor->waterHeightMap.up + row * floor->heightGridSide.u32,
							start,
							col - 1,
							start_value,
							end_value
						);
					}
				}
				if (open) {
					end_value = MAX(1, floor->heightMap.up[(row + 1) * floor->heightGridSide.u32 - 1] - 2);
					d3_InterpolateByteSpan(
						floor->waterHeightMap.up + row * floor->heightGridSide.u32,
						start,
						floor->heightGridSide.u32 - 1,
						start_value,
						end_value
					);
				}
			}
			for (row = 0; row < floor->heightGridSide.s32; row++) {
				for (col = 0; col < floor->heightGridSide.s32; col++) {
					corners = floor->textureMap[row * floor->heightGridSide.u32 + col] == floor->waterTextureSlot.u8;
					corners = (corners << 1) |
							  (floor->textureMap[((row + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 + col] ==
							   floor->waterTextureSlot.u8);
					corners = (corners << 1) |
							  (floor->textureMap[row * floor->heightGridSide.u32 + ((col + 1) & floor->gridWrapMask)] ==
							   floor->waterTextureSlot.u8);
					corners = (corners << 1) | (floor->textureMap
													[((row + 1) & floor->gridWrapMask) * floor->heightGridSide.u32 +
													 ((col + 1) & floor->gridWrapMask)] == floor->waterTextureSlot.u8);
					switch (corners) {
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						floor->fullResolutionSubdivision.up[row * floor->heightGridSide.u32 + col] &= 0x7f;
						break;
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						floor->fullResolutionSubdivision.up[row * floor->heightGridSide.u32 + col] |= 0x80;
						break;
					}
				}
			}
			regions = m_alloc(floor->heightGridSide.s32 * floor->heightGridSide.s32, "d3_fl:Water(CalcRegions)");
			fill_bytes(regions, 0xff, floor->heightGridSide.s32 * floor->heightGridSide.s32);
			for (y = 0; y < floor->heightGridSide.s32 - 1; y++) {
				for (x = 0; x < floor->heightGridSide.s32 - 1; x++) {
					if (regions[y * floor->heightGridSide.u32 + x] == 0xff &&
						floor->waterHeightMap.up[y * floor->heightGridSide.u32 + x] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide.u32 + x] > 0 &&
						floor->waterHeightMap.up[y * floor->heightGridSide.u32 + x + 1] > 0 &&
						floor->waterHeightMap.up[(y + 1) * floor->heightGridSide.u32 + x + 1] > 0) {
						regions[y * floor->heightGridSide.u32 + x] = 0xfe;
					}
				}
			}
			for (y = 0; y < floor->heightGridSide.s32 - 1; y++) {
				for (col = 0; col < floor->heightGridSide.s32 - 1; col++) {
					if (regions[y * floor->heightGridSide.u32 + col] == 0xfe) {
						d3_FillWaterRegion(regions, floor->heightGridSide.s32, col, y, 0xfe, floor->waterRegionCount++);
					}
				}
			}
			if (floor->waterRegionCount != old_count) {
				materials = m_alloc(floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL), "d3_fl:Water(Regions)");
				if (old_count > floor->waterRegionCount) {
					copy0(materials, floor->waterRegions.vp, floor->waterRegionCount * sizeof(D3_FLOOR_MATERIAL));
				}
				else {
					first = 0;
					if (old_count > 0) {
						copy0(materials, floor->waterRegions.vp, old_count * sizeof(D3_FLOOR_MATERIAL));
						first = old_count;
					}
					texture = (SCENE_RESOURCE*) d3_FindTextureByName("EF_WASS_06A_2T_W_AN0");
					if (!texture) {
						style.value = 0;
						style.alpha = 0xac;
						texture = d3_LoadOrReuseTexture("EF_WASS_06A_2T_W_AN0", style.value, 0, 0);
						if (texture) {
							d3_LoadTextureSurface(texture, 0);
						}
					}
					for (row = first; row < floor->waterRegionCount; row++) {
						materials[row].active_texture = (int) texture;
						materials[row].base_texture = (char*) texture;
						if (texture) {
							*(int*) &materials[row].brightness_base = *(int*) &texture->alpha;
							if (first < floor->waterRegionCount - 1) {
								d3_AddRefTexture(texture, 1);
							}
						}
						else {
							*(int*) &materials[row].brightness_base = 0;
						}
						materials[row].brightness_scale = 63.0f;
						materials[row].wave_phase_rate[0] = 0.023f;
						materials[row].wave_phase_rate[1] = 0.02f;
						materials[row].wave_phase_rate[2] = 0.027f;
						materials[row].wave_phase_rate[3] = 0.03f;
						materials[row].wave_amplitude[0] = 1.0f;
						materials[row].wave_amplitude[1] = 1.0f;
						materials[row].wave_amplitude[2] = 1.0f;
						materials[row].wave_amplitude[3] = 31.0f;
						materials[row].u_scroll_rate = 0.0f;
						materials[row].v_scroll_rate = 0.0f;
						materials[row].last_update_time = gm_GameTicks;
						materials[row].v_scroll = 0.0f;
						materials[row].u_scroll = 0.0f;
						materials[row].wave_phase[0] = 0.0f;
						materials[row].wave_phase[1] = 0.0f;
						materials[row].wave_phase[2] = 0.0f;
						materials[row].wave_phase[3] = 0.0f;
					}
				}
				if (floor->waterRegions.vp) {
					m_FreeTracked(floor->waterRegions.vp);
					floor->waterRegions.vp = 0;
				}
				floor->waterRegions.vp = materials;
			}
			for (row = 0; row < 8; row++) {
				for (col = 0; col < 8; col++) {
					if (floor->chunks[row][col].has_water) {
						chunk = &floor->chunks[row][col];
						if (!chunk->water_rows) {
							chunk->water_rows = m_alloc(
								floor->floorCellSpan.s32 * floor->floorCellSpan.s32 / 2 * sizeof(D3_FLOOR_WATER_ROW),
								str_d3_fl_Water_strips
							);
						}
						strip = chunk->water_rows;
						vertex_count = 0;
						face_count = 0;
						last_y = row == 7 ? floor->heightGridSide.u32 - 4 : (row + 1) * floor->floorCellSpan.u32;
						for (y = row * floor->floorCellSpan.u32; y <= last_y; y++) {
							inside = 0;
							last_x = col == 7 ? floor->heightGridSide.u32 - 4 : (col + 1) * floor->floorCellSpan.u32;
							for (x = col * floor->floorCellSpan.u32; x <= last_x; x++) {
								index =
									(y & floor->gridWrapMask) * floor->heightGridSide.u32 + (x & floor->gridWrapMask);
								if (!inside) {
									if (floor->waterHeightMap.up[index] > 0 &&
										((y < (row + 1) * floor->floorCellSpan.s32 &&
										  x < (col + 1) * floor->floorCellSpan.s32 && regions[index] < 0xff) ||
										 (y > row * floor->floorCellSpan.s32 &&
										  regions[index - floor->heightGridSide.u32] < 0xff) ||
										 (x > col * floor->floorCellSpan.s32 && regions[index - 1] < 0xff))) {
										inside = 1;
										strip->row = y;
										strip->first = x;
										strip->f00 = vertex_count;
										strip->material = 0xff;
									}
								}
								else if (floor->waterHeightMap.up[index] == 0) {
									inside = 0;
									strip->last = x - 1;
									if (strip->first < strip->last) {
										vertex_count += strip->last - strip->first + 1;
										strip++;
									}
								}
								if (y < (row + 1) * floor->floorCellSpan.s32 &&
									x < (col + 1) * floor->floorCellSpan.s32 && regions[index] < 0xff) {
									face_count += 2;
								}
							}
							if (inside) {
								strip->last = (col + 1) * floor->floorCellSpan.u32;
								if (strip->first < strip->last) {
									vertex_count += strip->last - strip->first + 1;
									strip++;
								}
							}
						}
						strip->row = -1;
						if (chunk->water_vertices && chunk->water_vertex_count != vertex_count) {
							m_FreeTracked(chunk->water_vertices);
							chunk->water_vertices = 0;
						}
						chunk->water_vertex_count = vertex_count;
						if (!chunk->water_vertices) {
							chunk->water_vertices =
								m_alloc(vertex_count * sizeof(D3_FLOOR_VERTEX), "d3_fl:Water(points)");
						}
						else {
							fill0(chunk->water_vertices, vertex_count * sizeof(D3_FLOOR_VERTEX));
						}
						vertices = chunk->water_vertices;
						for (i = 0; i < chunk->water_vertex_count; i++) {
							vertices[i].f48 = 0;
							vertices[i].flags = 0;
							vertices[i].diffuse.color = vertices[i].specular = 0x7fffffff;
						}
						if (chunk->water_faces && chunk->water_face_count != face_count) {
							m_FreeTracked(chunk->water_faces);
							chunk->water_faces = 0;
						}
						chunk->water_face_count = face_count;
						if (!chunk->water_faces) {
							chunk->water_faces = m_alloc(face_count * sizeof(D3_FLOOR_FACE), "d3_fl:Water(polys)");
						}
						else {
							fill0(chunk->water_faces, face_count * sizeof(D3_FLOOR_FACE));
						}
						face = chunk->water_faces;
						for (y = row * floor->floorCellSpan.u32; y < (row + 1) * floor->floorCellSpan.s32; y++) {
							for (x = col * floor->floorCellSpan.u32; x < (col + 1) * floor->floorCellSpan.s32; x++) {
								index =
									(y & floor->gridWrapMask) * floor->heightGridSide.u32 + (x & floor->gridWrapMask);
								if (regions[index] < 0xff) {
									WATER_FACE(face, x, y, x + 1, y + 1, x, y + 1, &d3_FloorWaterLowerUv);
									face++;
									WATER_FACE(face, x, y, x + 1, y, x + 1, y + 1, &d3_FloorWaterUpperUv);
									face++;
								}
							}
						}
						size = floor->floorCellSpan.s32 * floor->floorCellSpan.s32 / 2;
						strip = chunk->water_rows;
						i = 0;
						while (strip->row != -1) {
							if (strip->material == 0xff) {
								sprintf(
									text,
									"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
									strip->row,
									strip->first,
									strip->last,
									strip->f00,
									floor->heightGridSide.s32
								);
								memmove(strip, strip + 1, (size - (i + 1)) * sizeof(D3_FLOOR_WATER_ROW));
								size--;
							}
							else {
								strip++;
								i++;
							}
						}
					}
				}
			}
			m_FreeTracked(regions);
		}
		else {
			floor->waterTextureSlot.u8 = 0xff;
		}
		m_FreeTracked(water_mask);
	}
	for (row = 0; row < 8; row++) {
		for (col = 0; col < 8; col++) {
			if (!floor->chunks[row][col].has_water) {
				if (floor->chunks[row][col].water_rows) {
					m_FreeTracked(floor->chunks[row][col].water_rows);
					floor->chunks[row][col].water_rows = 0;
				}
				if (floor->chunks[row][col].water_vertices) {
					m_FreeTracked(floor->chunks[row][col].water_vertices);
					floor->chunks[row][col].water_vertices = 0;
				}
				if (floor->chunks[row][col].water_faces) {
					m_FreeTracked(floor->chunks[row][col].water_faces);
					floor->chunks[row][col].water_faces = 0;
				}
			}
		}
	}
	if (floor->waterTextureSlot.u8 == 0xff) {
		if (floor->waterRegions.vp) {
			for (i = 0; i < floor->waterRegionCount; i++) {
				d3_ReleaseTexture((SCENE_RESOURCE*) ((D3_FLOOR_MATERIAL*) floor->waterRegions.vp)[i].base_texture);
			}
			m_FreeTracked(floor->waterRegions.vp);
			floor->waterRegions.vp = 0;
		}
		floor->waterRegionCount = 0;
		if (floor->waterHeightMap.vp) {
			m_FreeTracked(floor->waterHeightMap.vp);
			floor->waterHeightMap.vp = 0;
		}
	}
	floor->renderFlags.u8 |= 1;
}
#endif
