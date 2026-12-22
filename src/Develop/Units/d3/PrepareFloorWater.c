#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>
extern char str_EF_WASS_06A_2T_W_AN0[21];
extern char str_WASSER[7];
extern char str_d3_fl_Water_CalcRegions[25];
extern char str_d3_fl_Water_Regions[21];
extern char str_d3_fl_Water_height[20];
extern char str_d3_fl_Water_strips[20];
extern char str_d3_fl_Water_water_mask[24];
extern char str_d3fl_TileRegions[17];
extern char str_d3_fl_Water_points[20];
extern char str_d3_fl_Water_polys[19];
extern char str_PrepareFloorWater_removed_region[69];

/*
 * Floor-water layer build for one tile.
 *
 * Resolves the "WASSER" name slot, converts the water mask (n*n bytes) into
 * 8x8 strip regions, merges the water heights, cuts the alpha texture into
 * horizontal strip runs and turns the water-mask bits of the texture. Then
 * rebuilds the region pool and the per-tile strip/region tables.
 *
 * Transcribed from the native listing in address order, including the
 * per-label min/max triple pass at 0x43e7f1 and the tile teardown loop at
 * 0x43ebf7. The frame is 0x28c, matching native. The remaining prologue
 * difference is register allocation: native keeps the tile pointer in esi
 * with the name-slot counter in ebx, while this build gives the tile
 * pointer ebx and spills the counter.
 */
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

#if !defined(REBREW_GOLD)

/* ADDRESS: GOLDTL 0x0043db70 */
/* ADDRESS: GOLDDETL 0x00436740 */
void PrepareFloorWater(char* floor)
{
	char texture_slot_or_open_span;
	int grid_or_region_cursor, mask_or_region_value, sample_or_cell_cursor, column_index, outer_index,
		span_end_value_or_grid_size, column_or_index_count, span_start_value_or_region_table, row_or_region_index,
		neighbor_or_vertex_count, scan_limit_or_buffer, floor_cell_address, old_region_count_or_sample_index,
		mask_byte_or_vertex_index, next_strip_byte_offset, span_cursor_or_device;
	int region_label, region_record_byte_offset, written_index_count, draw_record_byte_offset, first_index,
		minimum_vertex_index, maximum_vertex_index, grid_y, grid_x, next_grid_x, first_vertex_index,
		second_vertex_index;
	char *region_labels, *water_mask, *index_write_cursor;
	char textur_name[0x40];
	unsigned char used_region_labels[0x100];
	char* datensatz;
	char diagnose_text[0x100];

	old_region_count_or_sample_index = ((D3_FLOOR_TL*) floor)->waterRegionCount;
	((D3_FLOOR_TL*) floor)->waterRegionCount = 0;
	if (((D3_FLOOR_TL*) floor)->waterTextureSlot == 0xff) {
		texture_slot_or_open_span = 0;
		do {
			strcpy(textur_name, ((D3_FLOOR_TL*) floor)->textureNames + texture_slot_or_open_span * 0x40);
			_strupr(textur_name);
			if (strstr(textur_name, str_WASSER) != 0) {
				((D3_FLOOR_TL*) floor)->waterTextureSlot = texture_slot_or_open_span;
				break;
			}
			texture_slot_or_open_span++;
		} while (texture_slot_or_open_span < 8);
	}
	datensatz = floor + 0x25c;
	outer_index = 8;
	do {
		column_index = 8;
		do {
			*(unsigned char*) datensatz = 0;
			datensatz += 0x1f4;
			column_index--;
		} while (column_index != 0);
		outer_index--;
	} while (outer_index != 0);
	if (((D3_FLOOR_TL*) floor)->waterTextureSlot >= 0xff) {
		goto teardown;
	}

	water_mask = m_alloc(
		((D3_FLOOR_TL*) floor)->heightGridSide * ((D3_FLOOR_TL*) floor)->heightGridSide,
		str_d3_fl_Water_water_mask
	);
	row_or_region_index = 0;
	texture_slot_or_open_span = 0;
	if (((D3_FLOOR_TL*) floor)->heightGridSide - 4 > 0) {
		do {
			column_or_index_count = 0;
			if (((D3_FLOOR_TL*) floor)->heightGridSide - 4 > 0) {
				do {
					grid_or_region_cursor =
						((D3_FLOOR_TL*) floor)->heightGridSide * row_or_region_index + column_or_index_count;
					if (*(unsigned char*) (((D3_FLOOR_TL*) floor)->textureMap.s32 + grid_or_region_cursor) ==
						((D3_FLOOR_TL*) floor)->waterTextureSlot) {
						texture_slot_or_open_span = 1;
						sample_or_cell_cursor = row_or_region_index / ((D3_FLOOR_TL*) floor)->floorCellSpan;
						sample_or_cell_cursor =
							(int) (floor + ((column_or_index_count / ((D3_FLOOR_TL*) floor)->floorCellSpan) +
											sample_or_cell_cursor * 8) *
											   0x1f4);
						*(unsigned char*) (sample_or_cell_cursor + 0x25c) = 1;
						if (row_or_region_index % ((D3_FLOOR_TL*) floor)->floorCellSpan == 0 &&
							row_or_region_index > 0) {
							*(unsigned char*) (sample_or_cell_cursor - 0xd44) = 1;
						}
						if (column_or_index_count % ((D3_FLOOR_TL*) floor)->floorCellSpan == 0 &&
							column_or_index_count > 0) {
							*(unsigned char*) (sample_or_cell_cursor + 0x68) = 1;
						}
						if (column_or_index_count % ((D3_FLOOR_TL*) floor)->floorCellSpan == 0 &&
							column_or_index_count > 0 &&
							row_or_region_index % ((D3_FLOOR_TL*) floor)->floorCellSpan == 0 &&
							row_or_region_index > 0) {
							*(unsigned char*) (sample_or_cell_cursor - 0xf38) = 1;
						}
						water_mask[grid_or_region_cursor] = 0xff;
						neighbor_or_vertex_count = column_or_index_count + 1;
						grid_or_region_cursor = column_or_index_count - 1;
						water_mask
							[((D3_FLOOR_TL*) floor)->heightGridSide * row_or_region_index +
							 (grid_or_region_cursor & ((D3_FLOOR_TL*) floor)->gridWrapMask)] = 0xff;
						water_mask
							[((D3_FLOOR_TL*) floor)->heightGridSide * row_or_region_index +
							 (neighbor_or_vertex_count & ((D3_FLOOR_TL*) floor)->gridWrapMask)] = 0xff;
						water_mask
							[((row_or_region_index - 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask) *
								 ((D3_FLOOR_TL*) floor)->heightGridSide +
							 (grid_or_region_cursor & ((D3_FLOOR_TL*) floor)->gridWrapMask)] = 0xff;
						water_mask
							[((row_or_region_index - 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask) *
								 ((D3_FLOOR_TL*) floor)->heightGridSide +
							 column_or_index_count] = 0xff;
						water_mask
							[((row_or_region_index - 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask) *
								 ((D3_FLOOR_TL*) floor)->heightGridSide +
							 (neighbor_or_vertex_count & ((D3_FLOOR_TL*) floor)->gridWrapMask)] = 0xff;
						water_mask
							[((row_or_region_index + 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask) *
								 ((D3_FLOOR_TL*) floor)->heightGridSide +
							 (grid_or_region_cursor & ((D3_FLOOR_TL*) floor)->gridWrapMask)] = 0xff;
						water_mask
							[((row_or_region_index + 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask) *
								 ((D3_FLOOR_TL*) floor)->heightGridSide +
							 column_or_index_count] = 0xff;
						water_mask
							[((row_or_region_index + 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask) *
								 ((D3_FLOOR_TL*) floor)->heightGridSide +
							 (neighbor_or_vertex_count & ((D3_FLOOR_TL*) floor)->gridWrapMask)] = 0xff;
					}
					column_or_index_count++;
				} while (column_or_index_count < ((D3_FLOOR_TL*) floor)->heightGridSide - 4);
			}
			row_or_region_index++;
		} while (row_or_region_index < ((D3_FLOOR_TL*) floor)->heightGridSide - 4);
	}

	if (!texture_slot_or_open_span) {
		((D3_FLOOR_TL*) floor)->waterTextureSlot = 0xff;
		goto free_water_mask;
	}
	if (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 != 0) {
		for (sample_or_cell_cursor = 0;
			 sample_or_cell_cursor < ((D3_FLOOR_TL*) floor)->heightGridSide * ((D3_FLOOR_TL*) floor)->heightGridSide;
			 sample_or_cell_cursor++) {
			*(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 + sample_or_cell_cursor) &=
				water_mask[sample_or_cell_cursor];
			if (water_mask[sample_or_cell_cursor] == 0xff &&
				*(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 + sample_or_cell_cursor) == 0) {
				*(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 + sample_or_cell_cursor) = 0xff;
			}
		}
	}
	else {
		((D3_FLOOR_TL*) floor)->waterHeightMap.s32 = (int) m_alloc(
			((D3_FLOOR_TL*) floor)->heightGridSide * ((D3_FLOOR_TL*) floor)->heightGridSide,
			str_d3_fl_Water_height
		);
		{
			char* dst;
			char* src;
			int n;
			n = (int) (((D3_FLOOR_TL*) floor)->heightGridSide * ((D3_FLOOR_TL*) floor)->heightGridSide);
			src = (char*) water_mask;
			dst = (char*) ((void*) ((D3_FLOOR_TL*) floor)->waterHeightMap.s32);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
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
	}

	outer_index = 0;
	if (0 < ((D3_FLOOR_TL*) floor)->heightGridSide) {
		do {
			texture_slot_or_open_span = 0;
			column_index = 0;
			if (((D3_FLOOR_TL*) floor)->heightGridSide > 0) {
				do {
					grid_or_region_cursor = ((D3_FLOOR_TL*) floor)->heightGridSide * outer_index + column_index;
					mask_or_region_value =
						*(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 + grid_or_region_cursor);
					if (mask_or_region_value == 0xff && !texture_slot_or_open_span) {
						sample_or_cell_cursor = column_index;
						texture_slot_or_open_span = 1;
						if (column_index > 0 && *(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 +
																   grid_or_region_cursor - 1) > 0) {
							span_start_value_or_region_table =
								MAX(1, *(unsigned char*) (*(int*) (floor + 0x18) + grid_or_region_cursor - 1));
						}
						else {
							span_start_value_or_region_table =
								MAX(1, *(unsigned char*) (*(int*) (floor + 0x10) + grid_or_region_cursor) - 2);
						}
					}
					else if (mask_or_region_value == 0xff) {
					}
					else if (texture_slot_or_open_span) {
						texture_slot_or_open_span = 0;
						if (mask_or_region_value > 0) {
							span_end_value_or_grid_size = MAX(1, mask_or_region_value);
						}
						else {
							span_end_value_or_grid_size =
								MAX(1, *(unsigned char*) (*(int*) (floor + 0x10) + grid_or_region_cursor - 1) - 2);
						}
						d3_InterpolateByteSpan(
							(unsigned char*) water_mask + ((D3_FLOOR_TL*) floor)->heightGridSide * outer_index,
							sample_or_cell_cursor,
							column_index - 1,
							span_start_value_or_region_table,
							span_end_value_or_grid_size
						);
					}
					column_index++;
				} while (column_index < ((D3_FLOOR_TL*) floor)->heightGridSide);
			}
			if (texture_slot_or_open_span) {
				span_end_value_or_grid_size =
					MAX(1, *(unsigned char*) (*(int*) (floor + 0x10) + (outer_index + 1) * *(int*) floor - 1) - 2);
				d3_InterpolateByteSpan(
					(unsigned char*) water_mask + ((D3_FLOOR_TL*) floor)->heightGridSide * outer_index,
					sample_or_cell_cursor,
					((D3_FLOOR_TL*) floor)->heightGridSide - 1,
					span_start_value_or_region_table,
					span_end_value_or_grid_size
				);
			}
			outer_index++;
		} while (outer_index < ((D3_FLOOR_TL*) floor)->heightGridSide);
	}

	outer_index = 0;
	if (((D3_FLOOR_TL*) floor)->heightGridSide > 0) {
		do {
			column_index = 0;
			if (((D3_FLOOR_TL*) floor)->heightGridSide > 0) {
				do {
					neighbor_or_vertex_count = (column_index + 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask;
					span_end_value_or_grid_size = (outer_index + 1) & ((D3_FLOOR_TL*) floor)->gridWrapMask;
					scan_limit_or_buffer = ((D3_FLOOR_TL*) floor)->heightGridSide * outer_index;
					mask_or_region_value =
						(*(unsigned char*) (((D3_FLOOR_TL*) floor)->textureMap.s32 + scan_limit_or_buffer +
											column_index) == ((D3_FLOOR_TL*) floor)->waterTextureSlot);
					mask_or_region_value =
						(mask_or_region_value << 1) |
						(*(unsigned char*) (((D3_FLOOR_TL*) floor)->textureMap.s32 +
											span_end_value_or_grid_size * ((D3_FLOOR_TL*) floor)->heightGridSide +
											column_index) == ((D3_FLOOR_TL*) floor)->waterTextureSlot);
					mask_or_region_value =
						(mask_or_region_value << 1) |
						(*(unsigned char*) (((D3_FLOOR_TL*) floor)->textureMap.s32 + scan_limit_or_buffer +
											neighbor_or_vertex_count) == ((D3_FLOOR_TL*) floor)->waterTextureSlot);
					mask_or_region_value =
						(mask_or_region_value << 1) |
						(*(unsigned char*) (((D3_FLOOR_TL*) floor)->textureMap.s32 +
												span_end_value_or_grid_size * ((D3_FLOOR_TL*) floor)->heightGridSide +
												((D3_FLOOR_TL*) floor)->waterTextureSlot ==
											neighbor_or_vertex_count));
					switch (mask_or_region_value) {
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						*(unsigned char*) (((D3_FLOOR_TL*) floor)->f_24 + scan_limit_or_buffer + column_index) |= 0x80;
						break;
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						*(unsigned char*) (((D3_FLOOR_TL*) floor)->f_24 + scan_limit_or_buffer + column_index) &= 0x7f;
						break;
					}
					column_index++;
				} while (column_index < ((D3_FLOOR_TL*) floor)->heightGridSide);
			}
			outer_index++;
		} while (outer_index < ((D3_FLOOR_TL*) floor)->heightGridSide);
	}

	region_labels = m_alloc(
		((D3_FLOOR_TL*) floor)->heightGridSide * ((D3_FLOOR_TL*) floor)->heightGridSide,
		str_d3_fl_Water_CalcRegions
	);
	memset(region_labels, 0xff, ((D3_FLOOR_TL*) floor)->heightGridSide * ((D3_FLOOR_TL*) floor)->heightGridSide);
	outer_index = 0;
	grid_or_region_cursor = ((D3_FLOOR_TL*) floor)->heightGridSide - 1;
	if (grid_or_region_cursor > 0) {
		do {
			column_index = 0;
			if (grid_or_region_cursor > 0) {
				do {
					neighbor_or_vertex_count =
						(int) (region_labels + ((D3_FLOOR_TL*) floor)->heightGridSide * outer_index + column_index);
					if (*(unsigned char*) neighbor_or_vertex_count == 0xff &&
						*(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 +
										   ((D3_FLOOR_TL*) floor)->heightGridSide * outer_index + column_index) > 0 &&
						*(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 +
										   (outer_index + 1) * ((D3_FLOOR_TL*) floor)->heightGridSide + column_index) >
							0 &&
						*(unsigned char*) (*(int*) (floor + 0x18) +
										   ((D3_FLOOR_TL*) floor)->heightGridSide * outer_index + column_index + 1) >
							0 &&
						*(unsigned char*) (*(int*) (floor + 0x18) +
										   (outer_index + 1) * ((D3_FLOOR_TL*) floor)->heightGridSide + column_index +
										   1) > 0) {
						*(unsigned char*) neighbor_or_vertex_count = 0xfe;
					}
					column_index++;
					grid_or_region_cursor = ((D3_FLOOR_TL*) floor)->heightGridSide - 1;
				} while (column_index < grid_or_region_cursor);
			}
			outer_index++;
			grid_or_region_cursor = ((D3_FLOOR_TL*) floor)->heightGridSide - 1;
		} while (outer_index < grid_or_region_cursor);
	}

	outer_index = 0;
	grid_or_region_cursor = ((D3_FLOOR_TL*) floor)->heightGridSide - 1;
	if (grid_or_region_cursor > 0) {
		do {
			column_index = 0;
			if (grid_or_region_cursor > 0) {
				do {
					if ((
							unsigned char
						) region_labels[((D3_FLOOR_TL*) floor)->heightGridSide * outer_index + column_index] == 0xfe) {
						d3_FillWaterRegion(
							(unsigned char*) region_labels,
							((D3_FLOOR_TL*) floor)->heightGridSide,
							column_index,
							outer_index,
							0xfe,
							(((D3_FLOOR_TL*) floor)->waterRegionCount)++
						);
					}
					column_index++;
					grid_or_region_cursor = ((D3_FLOOR_TL*) floor)->heightGridSide - 1;
				} while (column_index < grid_or_region_cursor);
			}
			outer_index++;
			grid_or_region_cursor = ((D3_FLOOR_TL*) floor)->heightGridSide - 1;
		} while (outer_index < grid_or_region_cursor);
	}

	if (((D3_FLOOR_TL*) floor)->waterRegionCount != old_region_count_or_sample_index) {
		span_start_value_or_region_table =
			(int) m_alloc(((D3_FLOOR_TL*) floor)->waterRegionCount * 0x158, str_d3_fl_Water_Regions);
		if (!(!(old_region_count_or_sample_index > ((D3_FLOOR_TL*) floor)->waterRegionCount))) {
			{
				char* dst;
				char* src;
				int n;
				dst = (char*) ((void*) span_start_value_or_region_table);
				src = (char*) ((void*) ((D3_FLOOR_TL*) floor)->waterRegions);
				n = (int) (((D3_FLOOR_TL*) floor)->waterRegionCount * 0x158);
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
				 * destination boundary, then dwords, then the tail. Inputs: edi
				 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
				 * edi. Asm because the original likely used an inline asm copy macro, and
				 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, n           ; ebx = byte count
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L3         ; too short for the aligned path: do it all bytewise
					rep movsb            ; copy one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep movsd            ; copy four bytes at a time
				L3:
					add ecx, ebx         ; ecx = remaining bytes
					rep movsb            ; copy one byte at a time
				}
				/* clang-format on */
#endif
			}
		}
		else {
			row_or_region_index = 0;
			if (old_region_count_or_sample_index > 0) {
				{
					char* dst;
					char* src;
					int n;
					src = (char*) ((void*) ((D3_FLOOR_TL*) floor)->waterRegions);
					dst = (char*) ((void*) span_start_value_or_region_table);
					n = (int) (old_region_count_or_sample_index * 0x158);
#ifdef NOASM
					{
						char* copy_dst_ = (char*) dst;
						const char* copy_src_ = (const char*) src;
						int copy_len_ = (int) n;

						while (copy_len_-- > 0) {
							*copy_dst_++ = *copy_src_++;
						}
					}
#else
					/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
					 * destination boundary, then dwords, then the tail. Inputs: edi
					 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
					 * edi. Asm because the original likely used an inline asm copy macro, and
					 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, dst         ; edi = destination
						mov esi, src         ; esi = source
						mov ebx, n           ; ebx = byte count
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
				row_or_region_index = old_region_count_or_sample_index;
			}
			mask_or_region_value = (int) d3_FindTextureByName((const char*) str_EF_WASS_06A_2T_W_AN0);
			if (mask_or_region_value == 0) {
				mask_or_region_value = d3_LoadOrReuseTexture(str_EF_WASS_06A_2T_W_AN0, 0xac, 0, 0);
				if (mask_or_region_value != 0) {
					d3_LoadTextureSurfaceTl((void*) mask_or_region_value);
				}
			}
			for (; row_or_region_index < ((D3_FLOOR_TL*) floor)->waterRegionCount; row_or_region_index++) {
				grid_or_region_cursor = span_start_value_or_region_table + row_or_region_index * 0x158;
				*(int*) (grid_or_region_cursor + 0) = mask_or_region_value;
				*(int*) (grid_or_region_cursor + 4) = 0;
				*(int*) (grid_or_region_cursor + 8) = 0;
				if (!(mask_or_region_value == 0)) {
					*(int*) (grid_or_region_cursor + 0xc) = *(int*) (mask_or_region_value + 0x58);
					if (row_or_region_index < ((D3_FLOOR_TL*) floor)->waterRegionCount - 1) {
						d3_AddRefTexture((void*) mask_or_region_value, 1);
					}
				}
				else {
					*(int*) (grid_or_region_cursor + 0xc) = 0;
				}
				*(float*) (grid_or_region_cursor + 0x14) = 0.023000000044703484f;
				*(float*) (grid_or_region_cursor + 0x10) = 63.0f;
				*(float*) (grid_or_region_cursor + 0x18) = 0.019999999552965164f;
				*(float*) (grid_or_region_cursor + 0x1c) = 0.027000000700354576f;
				*(float*) (grid_or_region_cursor + 0x20) = 0.029999999329447746f;
				*(float*) (grid_or_region_cursor + 0x24) = 1.0f;
				*(float*) (grid_or_region_cursor + 0x28) = 1.0f;
				*(float*) (grid_or_region_cursor + 0x2c) = 1.0f;
				*(float*) (grid_or_region_cursor + 0x30) = 31.0f;
				*(int*) (grid_or_region_cursor + 0x130) = 0;
				*(int*) (grid_or_region_cursor + 0x134) = 0;
				*(int*) (grid_or_region_cursor + 0x138) = 0;
				*(int*) (grid_or_region_cursor + 0x13c) = 0;
				*(int*) (grid_or_region_cursor + 0x140) = 0;
				*(int*) (grid_or_region_cursor + 0x144) = 0;
				*(int*) (grid_or_region_cursor + 0x148) = gm_GameTicks;
			}
		}
		if (((D3_FLOOR_TL*) floor)->waterRegions != 0) {
			m_FreeTracked((void*) ((D3_FLOOR_TL*) floor)->waterRegions);
			((D3_FLOOR_TL*) floor)->waterRegions = 0;
		}
		((D3_FLOOR_TL*) floor)->waterRegions = span_start_value_or_region_table;
	}

	/* Region-table build: distinct region labels per tile. */
	outer_index = 0;
	do {
		column_index = 0;
		do {
			sample_or_cell_cursor = column_index + outer_index * 8;
			floor_cell_address = (int) (floor + 0xa0 + sample_or_cell_cursor * 0x1f4);
			if (*(unsigned char*) (floor_cell_address + 0x1bc) != 0) {
				scan_limit_or_buffer = (floor_cell_address + 0x1b8);
				if (*(int*) scan_limit_or_buffer == 0) {
					/* clang-format off */
					*(int*) scan_limit_or_buffer = (int)
						m_alloc(((D3_FLOOR_TL*) floor)->floorCellSpan * ((D3_FLOOR_TL*) floor)->floorCellSpan / 2 * 20, str_d3_fl_Water_strips);
					/* clang-format on */
				}
				neighbor_or_vertex_count = 0;
				column_or_index_count = 0;
				span_end_value_or_grid_size = ((D3_FLOOR_TL*) floor)->floorCellSpan;
				mask_or_region_value = (outer_index == 7) ? ((D3_FLOOR_TL*) floor)->heightGridSide - 4
														  : (outer_index + 1) * span_end_value_or_grid_size;
				row_or_region_index = span_end_value_or_grid_size * outer_index;
				datensatz = (char*) *(int*) scan_limit_or_buffer;
				if (row_or_region_index <= mask_or_region_value) {
					do {
						texture_slot_or_open_span = 0;
						grid_or_region_cursor = (column_index == 7) ? ((D3_FLOOR_TL*) floor)->heightGridSide - 4
																	: (column_index + 1) * span_end_value_or_grid_size;
						span_cursor_or_device = span_end_value_or_grid_size * column_index;
						sample_or_cell_cursor = span_cursor_or_device;
						if (span_cursor_or_device <= grid_or_region_cursor) {
							do {
								old_region_count_or_sample_index =
									((D3_FLOOR_TL*) floor)->heightGridSide *
										(row_or_region_index & ((D3_FLOOR_TL*) floor)->gridWrapMask) +
									(sample_or_cell_cursor & ((D3_FLOOR_TL*) floor)->gridWrapMask);
								mask_byte_or_vertex_index =
									*(unsigned char*) (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 +
													   old_region_count_or_sample_index);
								if (texture_slot_or_open_span) {
									if (mask_byte_or_vertex_index == 0) {
										texture_slot_or_open_span = 0;
										*(int*) (datensatz + 0xc) = sample_or_cell_cursor - 1;
										if (*(int*) (datensatz + 8) < sample_or_cell_cursor - 1) {
											neighbor_or_vertex_count +=
												sample_or_cell_cursor - 1 - *(int*) (datensatz + 8) + 1;
											datensatz += 20;
										}
									}
								}
								if (mask_byte_or_vertex_index != 0 && texture_slot_or_open_span == 0) {
									if ((row_or_region_index < (outer_index + 1) * span_end_value_or_grid_size &&
										 sample_or_cell_cursor < grid_or_region_cursor &&
										 (unsigned char) region_labels[old_region_count_or_sample_index] < 0xff) ||
										(row_or_region_index > outer_index * span_end_value_or_grid_size &&
										 (unsigned char) region_labels
												 [old_region_count_or_sample_index -
												  ((D3_FLOOR_TL*) floor)->heightGridSide] < 0xff) ||
										(sample_or_cell_cursor > column_index * span_end_value_or_grid_size &&
										 (unsigned char) region_labels[old_region_count_or_sample_index - 1] < 0xff)) {
										texture_slot_or_open_span = 1;
										*(int*) (datensatz + 0) = neighbor_or_vertex_count;
										*(int*) (datensatz + 4) = row_or_region_index;
										*(int*) (datensatz + 8) = sample_or_cell_cursor;
										*(int*) (datensatz + 0xc) = sample_or_cell_cursor;
										*(unsigned char*) (datensatz + 0x10) = 0xff;
									}
								}
								if (row_or_region_index < (outer_index + 1) * span_end_value_or_grid_size &&
									sample_or_cell_cursor < grid_or_region_cursor &&
									(unsigned char) region_labels[old_region_count_or_sample_index] < 0xff) {
									column_or_index_count += 2;
								}
								sample_or_cell_cursor++;
							} while (sample_or_cell_cursor <= grid_or_region_cursor);
						}
						if (texture_slot_or_open_span) {
							grid_or_region_cursor = (column_index + 1) * span_end_value_or_grid_size;
							*(int*) (datensatz + 0xc) = grid_or_region_cursor;
							if (*(int*) (datensatz + 8) < grid_or_region_cursor) {
								neighbor_or_vertex_count += grid_or_region_cursor - *(int*) (datensatz + 8) + 1;
								datensatz += 20;
							}
						}
						row_or_region_index++;
					} while (row_or_region_index <= mask_or_region_value);
				}
				*(int*) (datensatz + 4) = -1;
				scan_limit_or_buffer = *(int*) (floor_cell_address + 0x1a4);
				if (scan_limit_or_buffer != 0 && *(int*) (floor_cell_address + 0x1ac) != neighbor_or_vertex_count) {
					d3_LastReleaseRefCount =
						(*(int(__stdcall**)(int))(*(int*) scan_limit_or_buffer + 8))(scan_limit_or_buffer);
					*(int*) (floor_cell_address + 0x1a4) = 0;
				}
				*(int*) (floor_cell_address + 0x1ac) = neighbor_or_vertex_count;
				scan_limit_or_buffer = *(int*) (floor_cell_address + 0x1a0);
				if (scan_limit_or_buffer != 0 && column_or_index_count != *(int*) (floor_cell_address + 0x1b0)) {
					d3_LastReleaseRefCount =
						(*(int(__stdcall**)(int))(*(int*) scan_limit_or_buffer + 8))(scan_limit_or_buffer);
					*(int*) (floor_cell_address + 0x1a0) = 0;
				}
				*(int*) (floor_cell_address + 0x1b0) = column_or_index_count;
				if (*(int*) (floor_cell_address + 0x1a0) == 0) {
					span_cursor_or_device = d3_Direct3DDevice8;
					(*(void(__stdcall**)(int, int, int, int, int, int*))(*(int*) span_cursor_or_device + 0x60))(
						span_cursor_or_device,
						column_or_index_count * 6,
						8,
						0x65,
						1,
						(int*) (floor_cell_address + 0x1a0)
					);
				}
				{
					char* dst;
					int n;
					dst = (char*) used_region_labels;
					n = 0x100;
#ifdef NOASM
					{
						char* fill_dst_ = (char*) dst;
						int fill_len_ = (int) n;

						while (fill_len_-- > 0) {
							*fill_dst_++ = 0;
						}
					}
#else
					/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
					 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
					 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
					 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
					 * (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, dst         ; edi = destination
						mov ebx, n           ; ebx = byte count
						xor eax, eax         ; fill value 0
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
				}
				mask_or_region_value = 0;
				span_end_value_or_grid_size = ((D3_FLOOR_TL*) floor)->floorCellSpan;
				row_or_region_index = span_end_value_or_grid_size * outer_index;
				scan_limit_or_buffer = (outer_index + 1) * span_end_value_or_grid_size;
				while (row_or_region_index < scan_limit_or_buffer) {
					grid_or_region_cursor = span_end_value_or_grid_size * column_index;
					span_cursor_or_device = (column_index + 1) * span_end_value_or_grid_size;
					while (grid_or_region_cursor < span_cursor_or_device) {
						old_region_count_or_sample_index =
							((D3_FLOOR_TL*) floor)->heightGridSide *
								(row_or_region_index & ((D3_FLOOR_TL*) floor)->gridWrapMask) +
							(grid_or_region_cursor & ((D3_FLOOR_TL*) floor)->gridWrapMask);
						column_or_index_count = region_labels[old_region_count_or_sample_index] & 0xff;
						if (used_region_labels[column_or_index_count] == 0) {
							used_region_labels[column_or_index_count] = 1;
							if (column_or_index_count < 0xff) {
								mask_or_region_value++;
							}
						}
						grid_or_region_cursor++;
					}
					row_or_region_index++;
				}
				if (*(int*) (floor_cell_address + 0x1b4) != 0 &&
					*(int*) (floor_cell_address + 0x1a8) != mask_or_region_value) {
					m_FreeTracked((void*) *(int*) (floor_cell_address + 0x1b4));
					*(int*) (floor_cell_address + 0x1b4) = 0;
				}
				*(int*) (floor_cell_address + 0x1a8) = mask_or_region_value;
				if (*(int*) (floor_cell_address + 0x1b4) == 0) {
					*(int*) (floor_cell_address + 0x1b4) =
						(int) m_alloc(mask_or_region_value * 20, str_d3fl_TileRegions);
				}
				/* Per water label: two cell triangles, base and span
				 * of the corner region indices. */
				(*(void(__stdcall**)(int, int, int, void**, int))(*(int*) *(int*) (floor_cell_address + 0x1a0) + 0x2c))(
					*(int*) (floor_cell_address + 0x1a0),
					0,
					0,
					(void**) &index_write_cursor,
					0
				);
				written_index_count = 0;
				region_label = 0;
				draw_record_byte_offset = 0;
				region_record_byte_offset = 0;
				do {
					if (used_region_labels[region_label] != 0) {
						minimum_vertex_index = 0x40000000;
						maximum_vertex_index = 0;
						first_index = written_index_count;
						grid_y = ((D3_FLOOR_TL*) floor)->floorCellSpan * outer_index;
						if (grid_y < ((D3_FLOOR_TL*) floor)->floorCellSpan * (outer_index + 1)) {
							do {
								grid_x = ((D3_FLOOR_TL*) floor)->floorCellSpan * column_index;
								next_grid_x = grid_x + 1;
								if (grid_x < ((D3_FLOOR_TL*) floor)->floorCellSpan * (column_index + 1)) {
									do {
										old_region_count_or_sample_index =
											((D3_FLOOR_TL*) floor)->heightGridSide *
												(grid_y & ((D3_FLOOR_TL*) floor)->gridWrapMask) +
											(grid_x & ((D3_FLOOR_TL*) floor)->gridWrapMask);
										if (*(unsigned char*) (region_labels + old_region_count_or_sample_index) ==
											region_label) {
											first_vertex_index = d3_MapWaterRangeIndex(
												(char*) floor_cell_address,
												grid_x,
												grid_y,
												*(unsigned char*) (region_labels + old_region_count_or_sample_index)
											);
											second_vertex_index = d3_MapWaterRangeIndex(
												(char*) floor_cell_address,
												next_grid_x,
												grid_y + 1,
												*(unsigned char*) (region_labels + old_region_count_or_sample_index)
											);
											mask_byte_or_vertex_index = d3_MapWaterRangeIndex(
												(char*) floor_cell_address,
												grid_x,
												grid_y + 1,
												*(unsigned char*) (region_labels + old_region_count_or_sample_index)
											);
											minimum_vertex_index =
												MIN(first_vertex_index,
													MIN(second_vertex_index,
														MIN(mask_byte_or_vertex_index, minimum_vertex_index)));
											maximum_vertex_index =
												MAX(first_vertex_index,
													MAX(second_vertex_index,
														MAX(mask_byte_or_vertex_index, maximum_vertex_index)));
											((short*) (void*) index_write_cursor)[0] = first_vertex_index;
											((short*) (void*) index_write_cursor)[1] = second_vertex_index;
											((short*) (void*) index_write_cursor)[2] = mask_byte_or_vertex_index;
											first_vertex_index = d3_MapWaterRangeIndex(
												(char*) floor_cell_address,
												grid_x,
												grid_y,
												*(unsigned char*) (region_labels + old_region_count_or_sample_index)
											);
											second_vertex_index = d3_MapWaterRangeIndex(
												(char*) floor_cell_address,
												next_grid_x,
												grid_y,
												*(unsigned char*) (region_labels + old_region_count_or_sample_index)
											);
											mask_byte_or_vertex_index = d3_MapWaterRangeIndex(
												(char*) floor_cell_address,
												next_grid_x,
												grid_y + 1,
												*(unsigned char*) (region_labels + old_region_count_or_sample_index)
											);
											minimum_vertex_index =
												MIN(first_vertex_index,
													MIN(second_vertex_index,
														MIN(mask_byte_or_vertex_index, minimum_vertex_index)));
											maximum_vertex_index =
												MAX(first_vertex_index,
													MAX(second_vertex_index,
														MAX(mask_byte_or_vertex_index, maximum_vertex_index)));
											((short*) (void*) index_write_cursor)[3] = first_vertex_index;
											((short*) (void*) index_write_cursor)[4] = second_vertex_index;
											((short*) (void*) index_write_cursor)[5] = mask_byte_or_vertex_index;
											written_index_count += 6;
											index_write_cursor += 6;
										}
										grid_x++;
										next_grid_x++;
									} while (grid_x < ((D3_FLOOR_TL*) floor)->floorCellSpan * (column_index + 1));
								}
								grid_y++;
							} while (grid_y < ((D3_FLOOR_TL*) floor)->floorCellSpan * (outer_index + 1));
						}
						*(int*) (*(int*) (floor_cell_address + 0x1b4) + draw_record_byte_offset) = minimum_vertex_index;
						*(int*) (*(int*) (floor_cell_address + 0x1b4) + draw_record_byte_offset + 4) =
							maximum_vertex_index - minimum_vertex_index + 1;
						*(int*) (*(int*) (floor_cell_address + 0x1b4) + draw_record_byte_offset + 8) = first_index;
						*(int*) (*(int*) (floor_cell_address + 0x1b4) + draw_record_byte_offset + 0xc) =
							(written_index_count - first_index) / 3;
						*(int*) (*(int*) (floor_cell_address + 0x1b4) + draw_record_byte_offset + 0x10) =
							((D3_FLOOR_TL*) floor)->waterRegions + region_record_byte_offset;
						draw_record_byte_offset += 0x14;
					}
					region_label++;
					region_record_byte_offset += 0x158;
				} while (region_record_byte_offset < 0x156a8);
				scan_limit_or_buffer = *(int*) (floor_cell_address + 0x1a0);
				if (scan_limit_or_buffer != 0) {
					(*(void(__stdcall**)(int))(*(int*) scan_limit_or_buffer + 0x30))(scan_limit_or_buffer);
				}
				scan_limit_or_buffer = *(int*) (floor_cell_address + 0x1b8);
				if (scan_limit_or_buffer != 0) {
					span_cursor_or_device =
						((D3_FLOOR_TL*) floor)->floorCellSpan * ((D3_FLOOR_TL*) floor)->floorCellSpan / 2 * 20;
					next_strip_byte_offset = 20;
					datensatz = (char*) scan_limit_or_buffer;
					while (*(int*) (datensatz + 4) != -1) {
						if (*(unsigned char*) (datensatz + 0x10) == 0xff) {
							sprintf(
								diagnose_text,
								"PrepareFloorWater: removed region @ %i:[%i - %i] idx %i (hsize = %i)",
								*(int*) (datensatz + 4),
								*(int*) (datensatz + 8),
								*(int*) (datensatz + 0xc),
								((D3_FLOOR_TL*) floor)->heightGridSide,
								*(int*) datensatz
							);
							memmove(datensatz, datensatz + 20, span_cursor_or_device - next_strip_byte_offset);
							span_cursor_or_device -= 20;
						}
						else {
							datensatz += 20;
							next_strip_byte_offset += 20;
						}
					}
				}
			}
			column_index++;
		} while (column_index < 8);
		outer_index++;
	} while (outer_index < 8);

	m_FreeTracked(region_labels);

free_water_mask:
	m_FreeTracked(water_mask);

teardown:
	datensatz = floor + 0x258;
	outer_index = 8;
	do {
		column_index = 8;
		do {
			if (*(unsigned char*) (datensatz + 4) == 0) {
				if (*(int*) datensatz != 0) {
					m_FreeTracked((void*) *(int*) datensatz);
					*(int*) datensatz = 0;
				}
				if (*(int*) (datensatz - 4) != 0) {
					m_FreeTracked((void*) *(int*) (datensatz - 4));
					*(int*) (datensatz - 4) = 0;
				}
				if (*(int*) (datensatz - 0x18) != 0) {
					d3_LastReleaseRefCount =
						(*(int(__stdcall**)(int))(*(int*) *(int*) (datensatz - 0x18) + 8))(*(int*) (datensatz - 0x18));
					*(int*) (datensatz - 0x18) = 0;
				}
				if (*(int*) (datensatz - 0x14) != 0) {
					d3_LastReleaseRefCount =
						(*(int(__stdcall**)(int))(*(int*) *(int*) (datensatz - 0x14) + 8))(*(int*) (datensatz - 0x14));
					*(int*) (datensatz - 0x14) = 0;
				}
			}
			datensatz += 0x1f4;
			column_index--;
		} while (column_index != 0);
		outer_index--;
	} while (outer_index != 0);

tiles:
	if (((D3_FLOOR_TL*) floor)->waterTextureSlot == 0xff) {
		if (((D3_FLOOR_TL*) floor)->waterRegions != 0) {
			outer_index = 0;
			if (((D3_FLOOR_TL*) floor)->waterRegionCount > 0) {
				do {
					d3_ReleaseTexture(*(int*) (((D3_FLOOR_TL*) floor)->waterRegions + outer_index * 0x158));
					outer_index++;
				} while (outer_index < ((D3_FLOOR_TL*) floor)->waterRegionCount);
			}
			m_FreeTracked((void*) ((D3_FLOOR_TL*) floor)->waterRegions);
			((D3_FLOOR_TL*) floor)->waterRegions = 0;
		}
		((D3_FLOOR_TL*) floor)->waterRegionCount = 0;
		if (((D3_FLOOR_TL*) floor)->waterHeightMap.s32 != 0) {
			m_FreeTracked((void*) ((D3_FLOOR_TL*) floor)->waterHeightMap.s32);
			((D3_FLOOR_TL*) floor)->waterHeightMap.s32 = 0;
		}
	}
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
}
#else
#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/d3/d3_floor.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <stdio.h>
#include <string.h>

char* d3_FindTextureByName(const char* name);
void d3_AddRefTexture(void* texture, char all);

/* Attested name; Gold's tiles own raw geometry rather than TL's COM buffers. */
/* ADDRESS: GOLD 0x00440360 */
/* ADDRESS: GOLDDE 0x00440360 */
void PrepareFloorWater(char* floor)
{
	char* floor_local = floor;
	char texture_slot_or_open_span;
	int grid_or_region_cursor, mask_or_region_value, sample_or_cell_cursor, column_index, outer_index,
		span_end_value_or_grid_size, column_or_triangle_count, span_start_value_or_strip_bytes,
		row_region_or_vertex_index, neighbor_or_vertex_count, scan_limit_or_buffer, floor_cell_address,
		old_region_count_or_sample_index, water_mask_byte, span_or_strip_offset;
	unsigned char *region_labels, *water_mask;
	char textur_name[64], diagnose_text[256];
	char *datensatz, *water_region_table, *water_region_record, *water_vertex, *water_triangle;
	SCENE_RESOURCE* texture;
	old_region_count_or_sample_index = ((D3_FLOOR_GOLD*) floor_local)->waterRegionCount;
	((D3_FLOOR_GOLD*) floor_local)->waterRegionCount = 0;
	if (((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8 == 0xff) {
		for (column_index = 0; column_index < 8; column_index++) {
			strcpy(textur_name, ((D3_FLOOR_GOLD*) floor_local)->textureNames + column_index * 0x40);
			_strupr(textur_name);
			if (strstr(textur_name, str_WASSER) != 0) {
				((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8 = column_index;
				break;
			}
		}
	}
	for (outer_index = 0; outer_index < 8; outer_index++) {
		for (column_index = 0; column_index < 8; column_index++) {
			*(unsigned char*) (floor_local + 0x140 + (outer_index * 8 + column_index) * 0x64) = 0;
		}
	}
	if (((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8 >= 0xff) {
		goto teardown;
	}

	water_mask = m_alloc(
		((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32,
		str_d3_fl_Water_water_mask
	);
	row_region_or_vertex_index = 0;
	texture_slot_or_open_span = 0;
	if (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 4 > 0) {
		do {
			column_or_triangle_count = 0;
			if (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 4 > 0) {
				do {
					grid_or_region_cursor =
						((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * row_region_or_vertex_index +
						column_or_triangle_count;
					if (*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->textureMap + grid_or_region_cursor) ==
						((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8) {
						texture_slot_or_open_span = 1;
						sample_or_cell_cursor =
							row_region_or_vertex_index / ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32;
						sample_or_cell_cursor =
							(int) (floor_local +
								   ((column_or_triangle_count / ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32) +
									sample_or_cell_cursor * 8) *
									   0x64);
						*(unsigned char*) (sample_or_cell_cursor + 0x140) = 1;
						if (row_region_or_vertex_index % ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 == 0 &&
							row_region_or_vertex_index > 0) {
							*(unsigned char*) (sample_or_cell_cursor - 0x1e0) = 1;
						}
						if (column_or_triangle_count % ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 == 0 &&
							column_or_triangle_count > 0) {
							*(unsigned char*) (sample_or_cell_cursor + 0xdc) = 1;
						}
						if (column_or_triangle_count % ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 == 0 &&
							column_or_triangle_count > 0 &&
							row_region_or_vertex_index % ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 == 0 &&
							row_region_or_vertex_index > 0) {
							*(unsigned char*) (sample_or_cell_cursor - 0x244) = 1;
						}
						water_mask[grid_or_region_cursor] = 0xff;
						grid_or_region_cursor = column_or_triangle_count - 1;
						neighbor_or_vertex_count = column_or_triangle_count + 1;
						water_mask
							[((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * row_region_or_vertex_index +
							 (grid_or_region_cursor & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask)] = 0xff;
						water_mask
							[((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * row_region_or_vertex_index +
							 (neighbor_or_vertex_count & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask)] = 0xff;
						water_mask
							[((row_region_or_vertex_index - 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) *
								 ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
							 (grid_or_region_cursor & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask)] = 0xff;
						water_mask
							[((row_region_or_vertex_index - 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) *
								 ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
							 column_or_triangle_count] = 0xff;
						water_mask
							[((row_region_or_vertex_index - 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) *
								 ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
							 (neighbor_or_vertex_count & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask)] = 0xff;
						water_mask
							[((row_region_or_vertex_index + 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) *
								 ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
							 (grid_or_region_cursor & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask)] = 0xff;
						water_mask
							[((row_region_or_vertex_index + 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) *
								 ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
							 column_or_triangle_count] = 0xff;
						water_mask
							[((row_region_or_vertex_index + 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) *
								 ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
							 (neighbor_or_vertex_count & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask)] = 0xff;
					}
					column_or_triangle_count++;
				} while (column_or_triangle_count < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 4);
			}
			row_region_or_vertex_index++;
		} while (row_region_or_vertex_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 4);
	}

	if (!texture_slot_or_open_span) {
		((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8 = 0xff;
		goto free_water_mask;
	}
	if (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 != 0) {
		for (sample_or_cell_cursor = 0; sample_or_cell_cursor < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 *
																	((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32;
			 sample_or_cell_cursor++) {
			*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + sample_or_cell_cursor) &=
				water_mask[sample_or_cell_cursor];
			if (water_mask[sample_or_cell_cursor] == 0xff &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + sample_or_cell_cursor) == 0) {
				*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + sample_or_cell_cursor) = 0xff;
			}
		}
	}
	else {
		((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 = (int) m_alloc(
			((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32,
			str_d3_fl_Water_height
		);
		{
			int n;
			char* src;
			char* dst;
			n = (int) (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 *
					   ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32);
			src = (char*) water_mask;
			dst = (char*) ((void*) ((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32);
#ifdef NOASM
			{
				char* copy_dst_ = (char*) dst;
				const char* copy_src_ = (const char*) src;
				int copy_len_ = (int) n;

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
			 * destination boundary, then dwords, then the tail. Inputs: edi
			 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
			 * edi. Asm because the original likely used an inline asm copy macro, and
			 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, dst         ; edi = destination
				mov esi, src         ; esi = source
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
	}

	outer_index = 0;
	if (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 > 0) {
		do {
			texture_slot_or_open_span = 0;
			column_index = 0;
			if (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 > 0) {
				do {
					grid_or_region_cursor =
						((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * outer_index + column_index;
					mask_or_region_value =
						*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + grid_or_region_cursor);
					if (mask_or_region_value == 0xff && !texture_slot_or_open_span) {
						texture_slot_or_open_span = 1;
						sample_or_cell_cursor = column_index;
						if (column_index > 0 && *(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 +
																   grid_or_region_cursor - 1) > 0) {
							span_start_value_or_strip_bytes =
								MAX(1, *(unsigned char*) (*(int*) (floor_local + 0x18) + grid_or_region_cursor - 1));
						}
						else {
							span_start_value_or_strip_bytes =
								MAX(1, *(unsigned char*) (*(int*) (floor_local + 0x10) + grid_or_region_cursor) - 2);
						}
					}
					else if (mask_or_region_value == 0xff) {
					}
					else if (texture_slot_or_open_span) {
						texture_slot_or_open_span = 0;
						if (mask_or_region_value > 0) {
							span_end_value_or_grid_size = MAX(1, mask_or_region_value);
						}
						else {
							span_end_value_or_grid_size =
								MAX(1,
									*(unsigned char*) (*(int*) (floor_local + 0x10) + grid_or_region_cursor - 1) - 2);
						}
						d3_InterpolateByteSpan(
							((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.up +
								((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * outer_index,
							sample_or_cell_cursor,
							column_index - 1,
							span_start_value_or_strip_bytes,
							span_end_value_or_grid_size
						);
					}
					column_index++;
				} while (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 > column_index);
			}
			if (texture_slot_or_open_span) {
				span_end_value_or_grid_size =
					MAX(1,
						*(unsigned char*) (*(int*) (floor_local + 0x10) + (outer_index + 1) * *(int*) floor_local - 1) -
							2);
				d3_InterpolateByteSpan(
					((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.up +
						((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * outer_index,
					sample_or_cell_cursor,
					((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 1,
					span_start_value_or_strip_bytes,
					span_end_value_or_grid_size
				);
			}
			outer_index++;
		} while (outer_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32);
	}

	outer_index = 0;
	if (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 > 0) {
		do {
			column_index = 0;
			if (((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 > 0) {
				do {
					span_end_value_or_grid_size = (outer_index + 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask;
					scan_limit_or_buffer = ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * outer_index;
					neighbor_or_vertex_count = (column_index + 1) & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask;
					mask_or_region_value =
						(*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->textureMap + scan_limit_or_buffer +
											column_index) == ((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8);
					mask_or_region_value =
						(mask_or_region_value << 1) |
						(*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->textureMap +
											span_end_value_or_grid_size *
												((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
											column_index) == ((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8);
					mask_or_region_value = (mask_or_region_value << 1) |
										   (*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->textureMap +
															   scan_limit_or_buffer + neighbor_or_vertex_count) ==
											((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8);
					mask_or_region_value = (mask_or_region_value << 1) |
										   (((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8 ==
											*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->textureMap +
															   span_end_value_or_grid_size *
																   ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
															   neighbor_or_vertex_count));
					switch (mask_or_region_value) {
					case 1:
					case 7:
					case 8:
					case 9:
					case 14:
						*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->fullResolutionSubdivision.s32 +
										   scan_limit_or_buffer + column_index) |= 0x80;
						break;
					case 2:
					case 4:
					case 6:
					case 11:
					case 13:
						*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->fullResolutionSubdivision.s32 +
										   scan_limit_or_buffer + column_index) &= 0x7f;
						break;
					}
					column_index++;
				} while (column_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32);
			}
			outer_index++;
		} while (outer_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32);
	}

	region_labels = m_alloc(
		((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32,
		str_d3_fl_Water_CalcRegions
	);
	memset(
		region_labels,
		0xff,
		((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32
	);
	for (outer_index = 0; outer_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 1; outer_index++) {
		for (column_index = 0; column_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 1; column_index++) {
			grid_or_region_cursor = ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * outer_index + column_index;
			if (region_labels[grid_or_region_cursor] == 255 &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + grid_or_region_cursor) > 0 &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + grid_or_region_cursor +
								   ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32) > 0 &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + grid_or_region_cursor + 1) >
					0 &&
				*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 + grid_or_region_cursor +
								   ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 + 1) > 0) {
				region_labels[grid_or_region_cursor] = 254;
			}
		}
	}
	for (outer_index = 0; outer_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 1; outer_index++) {
		for (column_index = 0; column_index < ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 1; column_index++) {
			if (region_labels[((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 * outer_index + column_index] == 254) {
				d3_FillWaterRegion(
					region_labels,
					((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32,
					column_index,
					outer_index,
					254,
					(((D3_FLOOR_GOLD*) floor_local)->waterRegionCount)++
				);
			}
		}
	}

	if (((D3_FLOOR_GOLD*) floor_local)->waterRegionCount != old_region_count_or_sample_index) {
		water_region_table = m_alloc(((D3_FLOOR_GOLD*) floor_local)->waterRegionCount * 0x158, str_d3_fl_Water_Regions);
		if (old_region_count_or_sample_index > ((D3_FLOOR_GOLD*) floor_local)->waterRegionCount) {
			{
				int n;
				char* src;
				char* dst;
				n = (int) (((D3_FLOOR_GOLD*) floor_local)->waterRegionCount * 0x158);
				src = (char*) (((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp);
				dst = (char*) water_region_table;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n;

					while (copy_len_-- > 0) {
						*copy_dst_++ = *copy_src_++;
					}
				}
#else
				/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
				 * destination boundary, then dwords, then the tail. Inputs: edi
				 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
				 * edi. Asm because the original likely used an inline asm copy macro, and
				 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, dst         ; edi = destination
					mov esi, src         ; esi = source
					mov ebx, n           ; ebx = byte count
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
		else {
			if (old_region_count_or_sample_index > 0) {
				{
					int n;
					char* src;
					char* dst;
					n = (int) (old_region_count_or_sample_index * 0x158);
					src = (char*) (((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp);
					dst = (char*) water_region_table;
#ifdef NOASM
					{
						char* copy_dst_ = (char*) dst;
						const char* copy_src_ = (const char*) src;
						int copy_len_ = (int) n;

						while (copy_len_-- > 0) {
							*copy_dst_++ = *copy_src_++;
						}
					}
#else
					/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
					 * destination boundary, then dwords, then the tail. Inputs: edi
					 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
					 * edi. Asm because the original likely used an inline asm copy macro, and
					 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
					/* clang-format off */
					__asm {
						mov edi, dst         ; edi = destination
						mov esi, src         ; esi = source
						mov ebx, n           ; ebx = byte count
						lea ecx, [edi+edi*2] ; ecx = 3 * destination
						and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
						sub ebx, ecx         ; bytes left after the head
						jle short L3         ; too short for the aligned path: do it all bytewise
						rep movsb            ; copy one byte at a time
						mov ecx, ebx         ; ecx = bytes after the head
						and ebx, 3           ; ebx = tail bytes
						shr ecx, 2           ; ecx = whole dwords
						rep movsd            ; copy four bytes at a time
					L3:
						add ecx, ebx         ; ecx = remaining bytes
						rep movsb            ; copy one byte at a time
					}
					/* clang-format on */
#endif
				}
			}
			texture = (SCENE_RESOURCE*) d3_FindTextureByName(str_EF_WASS_06A_2T_W_AN0);
			if (texture == 0) {
				texture = (SCENE_RESOURCE*) d3_LoadOrReuseTexture(str_EF_WASS_06A_2T_W_AN0, 0xac, 0, 0);
				if (texture != 0) {
					d3_LoadTextureSurface(texture, 0);
				}
			}
			for (row_region_or_vertex_index = old_region_count_or_sample_index;
				 row_region_or_vertex_index < ((D3_FLOOR_GOLD*) floor_local)->waterRegionCount;
				 row_region_or_vertex_index++) {
				water_region_record = water_region_table + row_region_or_vertex_index * 0x158;
				*(SCENE_RESOURCE**) (water_region_record + 4) = texture;
				*(SCENE_RESOURCE**) water_region_record = texture;
				if (texture != 0) {
					*(int*) (water_region_record + 8) = *(int*) ((char*) texture + 0x6c);
					if (row_region_or_vertex_index < ((D3_FLOOR_GOLD*) floor_local)->waterRegionCount - 1) {
						d3_AddRefTexture(texture, 1);
					}
				}
				else {
					*(int*) (water_region_record + 8) = 0;
				}
				*(int*) (water_region_record + 0xc) = 0;
				*(int*) (water_region_record + 0x10) = 0;
				*(float*) (water_region_record + 0x14) = 63.0f;
				*(float*) (water_region_record + 0x18) = 0.023f;
				*(float*) (water_region_record + 0x1c) = 0.02f;
				*(float*) (water_region_record + 0x20) = 0.027f;
				*(float*) (water_region_record + 0x24) = 0.03f;
				*(float*) (water_region_record + 0x28) = 1.0f;
				*(float*) (water_region_record + 0x2c) = 1.0f;
				*(float*) (water_region_record + 0x30) = 1.0f;
				*(float*) (water_region_record + 0x34) = 31.0f;
				*(int*) (water_region_record + 0x138) = 0;
				*(int*) (water_region_record + 0x13c) = 0;
				*(int*) (water_region_record + 0x140) = 0;
				*(int*) (water_region_record + 0x144) = 0;
				*(int*) (water_region_record + 0x148) = 0;
				*(int*) (water_region_record + 0x14c) = 0;
				*(int*) (water_region_record + 0x150) = gm_GameTicks;
			}
		}
		if (((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp != 0) {
			m_FreeTracked(((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp);
			((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp = 0;
		}
		((D3_FLOOR_GOLD*) floor_local)->waterRegions.p = water_region_table;
	}
	outer_index = 0;
	do {
		column_index = 0;
		do {
			sample_or_cell_cursor = column_index + outer_index * 8;
			floor_cell_address = (int) (floor_local + 0xe0 + sample_or_cell_cursor * 0x64);
			if (*(unsigned char*) (floor_cell_address + 0x60) != 0) {
				scan_limit_or_buffer = (floor_cell_address + 0x34);
				if (*(int*) scan_limit_or_buffer == 0) {
					*(int*) scan_limit_or_buffer = (int) m_alloc(
						((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 *
							((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 / 2 * 20,
						str_d3_fl_Water_strips
					);
				}
				neighbor_or_vertex_count = 0;
				column_or_triangle_count = 0;
				span_end_value_or_grid_size = ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32;
				mask_or_region_value = (outer_index == 7) ? ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 4
														  : (outer_index + 1) * span_end_value_or_grid_size;
				datensatz = (char*) *(int*) scan_limit_or_buffer;
				row_region_or_vertex_index = span_end_value_or_grid_size * outer_index;
				if (row_region_or_vertex_index <= mask_or_region_value) {
					do {
						texture_slot_or_open_span = 0;
						grid_or_region_cursor = (column_index == 7)
													? ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 - 4
													: (column_index + 1) * span_end_value_or_grid_size;
						span_or_strip_offset = span_end_value_or_grid_size * column_index;
						sample_or_cell_cursor = span_or_strip_offset;
						if (span_or_strip_offset <= grid_or_region_cursor) {
							do {
								old_region_count_or_sample_index =
									((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 *
										(row_region_or_vertex_index & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) +
									(sample_or_cell_cursor & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask);
								water_mask_byte =
									*(unsigned char*) (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.s32 +
													   old_region_count_or_sample_index);
								if (texture_slot_or_open_span) {
									if (water_mask_byte == 0) {
										texture_slot_or_open_span = 0;
										*(int*) (datensatz + 0xc) = sample_or_cell_cursor - 1;
										if (sample_or_cell_cursor - 1 > *(int*) (datensatz + 8)) {
											neighbor_or_vertex_count +=
												sample_or_cell_cursor - 1 - *(int*) (datensatz + 8) + 1;
											datensatz += 20;
										}
									}
								}
								if (water_mask_byte != 0 && texture_slot_or_open_span == 0) {
									if ((row_region_or_vertex_index < (outer_index + 1) * span_end_value_or_grid_size &&
										 sample_or_cell_cursor < (column_index + 1) * span_end_value_or_grid_size &&
										 region_labels[old_region_count_or_sample_index] < 0xff) ||
										(row_region_or_vertex_index > outer_index * span_end_value_or_grid_size &&
										 region_labels
												 [old_region_count_or_sample_index -
												  ((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32] < 0xff) ||
										(sample_or_cell_cursor > column_index * span_end_value_or_grid_size &&
										 region_labels[old_region_count_or_sample_index - 1] < 0xff)) {
										texture_slot_or_open_span = 1;
										*(int*) (datensatz + 4) = row_region_or_vertex_index;
										*(int*) (datensatz + 8) = sample_or_cell_cursor;
										*(int*) (datensatz + 0) = neighbor_or_vertex_count;
										*(unsigned char*) (datensatz + 0x10) = 0xff;
									}
								}
								if (row_region_or_vertex_index < (outer_index + 1) * span_end_value_or_grid_size &&
									sample_or_cell_cursor < (column_index + 1) * span_end_value_or_grid_size &&
									region_labels[old_region_count_or_sample_index] < 0xff) {
									column_or_triangle_count += 2;
								}
								sample_or_cell_cursor++;
							} while (sample_or_cell_cursor <= grid_or_region_cursor);
						}
						if (texture_slot_or_open_span) {
							grid_or_region_cursor = (column_index + 1) * span_end_value_or_grid_size;
							*(int*) (datensatz + 0xc) = grid_or_region_cursor;
							if (*(int*) (datensatz + 8) < grid_or_region_cursor) {
								neighbor_or_vertex_count += grid_or_region_cursor - *(int*) (datensatz + 8) + 1;
								datensatz += 20;
							}
						}
						row_region_or_vertex_index++;
					} while (row_region_or_vertex_index <= mask_or_region_value);
				}
				*(int*) (datensatz + 4) = -1;

				if (*(void**) (floor_cell_address + 0x1c) != 0 &&
					*(int*) (floor_cell_address + 0x14) != neighbor_or_vertex_count) {
					m_FreeTracked(*(void**) (floor_cell_address + 0x1c));
					*(void**) (floor_cell_address + 0x1c) = 0;
				}
				*(int*) (floor_cell_address + 0x14) = neighbor_or_vertex_count;
				if (*(void**) (floor_cell_address + 0x1c) == 0) {
					*(void**) (floor_cell_address + 0x1c) =
						m_alloc(neighbor_or_vertex_count * 0x50, str_d3_fl_Water_points);
				}
				else {
					{
						int n;
						char* dst;
						n = (int) (neighbor_or_vertex_count * 0x50);
						dst = (char*) (*(void**) (floor_cell_address + 0x1c));
#ifdef NOASM
						{
							char* fill_dst_ = (char*) dst;
							int fill_len_ = (int) n;

							while (fill_len_-- > 0) {
								*fill_dst_++ = 0;
							}
						}
#else
						/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
						 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
						 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
						 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
						 * (docs/handwritten-asm.md). */
						/* clang-format off */
						__asm {
							mov edi, dst         ; edi = destination
							mov ebx, n           ; ebx = byte count
							xor eax, eax         ; fill value 0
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
					}
				}
				water_vertex = *(char**) (floor_cell_address + 0x1c);
				for (row_region_or_vertex_index = 0; row_region_or_vertex_index < *(int*) (floor_cell_address + 0x14);
					 row_region_or_vertex_index++, water_vertex += 0x50) {
					*(int*) (water_vertex + 0x48) = 0;
					water_vertex[0x4c] = 0;
					*(int*) (water_vertex + 0x44) = 0x7fffffff;
					*(int*) (water_vertex + 0x40) = 0x7fffffff;
				}
				if (*(void**) (floor_cell_address + 0x2c) != 0 &&
					*(int*) (floor_cell_address + 0x24) != column_or_triangle_count) {
					m_FreeTracked(*(void**) (floor_cell_address + 0x2c));
					*(void**) (floor_cell_address + 0x2c) = 0;
				}
				*(int*) (floor_cell_address + 0x24) = column_or_triangle_count;
				if (*(void**) (floor_cell_address + 0x2c) == 0) {
					*(void**) (floor_cell_address + 0x2c) =
						m_alloc(column_or_triangle_count * 0x28, str_d3_fl_Water_polys);
				}
				else {
					{
						int n;
						char* dst;
						n = (int) (column_or_triangle_count * 0x28);
						dst = (char*) (*(void**) (floor_cell_address + 0x2c));
#ifdef NOASM
						{
							char* fill_dst_ = (char*) dst;
							int fill_len_ = (int) n;

							while (fill_len_-- > 0) {
								*fill_dst_++ = 0;
							}
						}
#else
						/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
						 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
						 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
						 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
						 * (docs/handwritten-asm.md). */
						/* clang-format off */
						__asm {
							mov edi, dst         ; edi = destination
							mov ebx, n           ; ebx = byte count
							xor eax, eax         ; fill value 0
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
					}
				}
				water_triangle = *(char**) (floor_cell_address + 0x2c);
				for (row_region_or_vertex_index = outer_index * ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32;
					 row_region_or_vertex_index < (outer_index + 1) * ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32;
					 row_region_or_vertex_index++) {
					for (sample_or_cell_cursor = column_index * ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32;
						 sample_or_cell_cursor < (column_index + 1) * ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32;
						 sample_or_cell_cursor++) {
						old_region_count_or_sample_index =
							(row_region_or_vertex_index & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask) *
								((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32 +
							(sample_or_cell_cursor & ((D3_FLOOR_GOLD*) floor_local)->gridWrapMask);
						if (region_labels[old_region_count_or_sample_index] < 255) {
							*(int*) (water_triangle + 0x14) = 0;
							*(int*) (water_triangle + 0x20) = 0;
							*(int*) (water_triangle + 0x1c) = 0;
							water_triangle[0x24] = 0;
							water_triangle[0x25] = region_labels[old_region_count_or_sample_index];
							*(float*) (water_triangle + 0x18) = 16.0f;
							*(int*) water_triangle = d3_FindMappedVertex(
								(char*) floor_cell_address,
								sample_or_cell_cursor,
								row_region_or_vertex_index,
								water_triangle[0x25]
							);
							*(int*) (water_triangle + 4) = d3_FindMappedVertex(
								(char*) floor_cell_address,
								sample_or_cell_cursor + 1,
								row_region_or_vertex_index + 1,
								water_triangle[0x25]
							);
							*(int*) (water_triangle + 8) = d3_FindMappedVertex(
								(char*) floor_cell_address,
								sample_or_cell_cursor,
								row_region_or_vertex_index + 1,
								water_triangle[0x25]
							);
							*(void**) (water_triangle + 0x10) = (void*) 0xfbb8a0;
							water_triangle += 0x28;
							*(int*) (water_triangle + 0x14) = 0;
							*(int*) (water_triangle + 0x20) = 0;
							*(int*) (water_triangle + 0x1c) = 0;
							water_triangle[0x24] = 0;
							water_triangle[0x25] = region_labels[old_region_count_or_sample_index];
							*(float*) (water_triangle + 0x18) = 16.0f;
							*(int*) water_triangle = d3_FindMappedVertex(
								(char*) floor_cell_address,
								sample_or_cell_cursor,
								row_region_or_vertex_index,
								water_triangle[0x25]
							);
							*(int*) (water_triangle + 4) = d3_FindMappedVertex(
								(char*) floor_cell_address,
								sample_or_cell_cursor + 1,
								row_region_or_vertex_index,
								water_triangle[0x25]
							);
							*(int*) (water_triangle + 8) = d3_FindMappedVertex(
								(char*) floor_cell_address,
								sample_or_cell_cursor + 1,
								row_region_or_vertex_index + 1,
								water_triangle[0x25]
							);
							*(void**) (water_triangle + 0x10) = (void*) 0xfbb8c0;
							water_triangle += 0x28;
						}
					}
				}
				datensatz = *(char**) (floor_cell_address + 0x34);
				span_start_value_or_strip_bytes = ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 *
												  ((D3_FLOOR_GOLD*) floor_local)->floorCellSpan.s32 / 2 * 20;
				span_or_strip_offset = 20;
				while (*(int*) (datensatz + 4) != -1) {
					if (*(unsigned char*) (datensatz + 0x10) == 255) {
						sprintf(
							diagnose_text,
							str_PrepareFloorWater_removed_region,
							*(int*) (datensatz + 4),
							*(int*) (datensatz + 8),
							*(int*) (datensatz + 0xc),
							*(int*) datensatz,
							((D3_FLOOR_GOLD*) floor_local)->heightGridSide.s32
						);
						{
							int n;
							char* src;
							char* dst;
							n = (int) (span_start_value_or_strip_bytes - span_or_strip_offset);
							src = (char*) (datensatz + 20);
							dst = (char*) datensatz;
#ifdef NOASM
							{
								char* copy_dst_ = (char*) dst;
								const char* copy_src_ = (const char*) src;
								int copy_len_ = (int) n;

								while (copy_len_-- > 0) {
									*copy_dst_++ = *copy_src_++;
								}
							}
#else
							/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
							 * destination boundary, then dwords, then the tail. Inputs: edi
							 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
							 * edi. Asm because the original likely used an inline asm copy macro, and
							 * no MSVC 6 memcpy spelling emits this sequence (docs/handwritten-asm.md). */
							/* clang-format off */
							__asm {
								mov edi, dst         ; edi = destination
								mov esi, src         ; esi = source
								mov ebx, n           ; ebx = byte count
								lea ecx, [edi+edi*2] ; ecx = 3 * destination
								and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
								sub ebx, ecx         ; bytes left after the head
								jle short L6         ; too short for the aligned path: do it all bytewise
								rep movsb            ; copy one byte at a time
								mov ecx, ebx         ; ecx = bytes after the head
								and ebx, 3           ; ebx = tail bytes
								shr ecx, 2           ; ecx = whole dwords
								rep movsd            ; copy four bytes at a time
							L6:
								add ecx, ebx         ; ecx = remaining bytes
								rep movsb            ; copy one byte at a time
							}
							/* clang-format on */
#endif
						}
						span_start_value_or_strip_bytes -= 20;
					}
					else {
						datensatz += 20;
						span_or_strip_offset += 20;
					}
				}
			}
			column_index++;
		} while (column_index < 8);
		outer_index++;
	} while (outer_index < 8);
	m_FreeTracked(region_labels);
free_water_mask:
	m_FreeTracked(water_mask);
teardown:
	for (outer_index = 0; outer_index < 8; outer_index++) {
		for (column_index = 0; column_index < 8; column_index++) {
			datensatz = floor_local + 0x114 + (column_index + outer_index * 8) * 0x64;
			if (datensatz[0x2c] == 0) {
				if (*(void**) datensatz != 0) {
					m_FreeTracked(*(void**) datensatz);
					*(void**) datensatz = 0;
				}
				if (*(void**) (datensatz - 0x18) != 0) {
					m_FreeTracked(*(void**) (datensatz - 0x18));
					*(void**) (datensatz - 0x18) = 0;
				}
				if (*(void**) (datensatz - 8) != 0) {
					m_FreeTracked(*(void**) (datensatz - 8));
					*(void**) (datensatz - 8) = 0;
				}
			}
		}
	}
	if (((D3_FLOOR_GOLD*) floor_local)->waterTextureSlot.u8 == 255) {
		if (((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp != 0) {
			for (row_region_or_vertex_index = 0;
				 row_region_or_vertex_index < ((D3_FLOOR_GOLD*) floor_local)->waterRegionCount;
				 row_region_or_vertex_index++) {
				d3_ReleaseTexture(*(SCENE_RESOURCE**) (((D3_FLOOR_GOLD*) floor_local)->waterRegions.p +
													   row_region_or_vertex_index * 0x158));
			}
			m_FreeTracked(((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp);
			((D3_FLOOR_GOLD*) floor_local)->waterRegions.vp = 0;
		}
		((D3_FLOOR_GOLD*) floor_local)->waterRegionCount = 0;
		if (((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.vp != 0) {
			m_FreeTracked(((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.vp);
			((D3_FLOOR_GOLD*) floor_local)->waterHeightMap.vp = 0;
		}
	}
	((D3_FLOOR_GOLD*) floor_local)->renderFlags.u8 |= 1;
}
#undef MAX
#endif
