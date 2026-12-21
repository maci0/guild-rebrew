#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/rgb.h"
#include "Develop/Units/d2.v1/shp_shape_header.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <string.h>
#pragma intrinsic(memcpy)
/* No canonical header declares these yet; keep exact local externs. */
extern RGB_COLOR shp_KeyColor;
#define SHP_KEY_RGB shp_KeyColor
extern char shp_ActivePalette[];
extern char str_d2_shp_GrabBit8_ShapeHeader[29];
extern char str_shp_t_ShapeHeader[18];
#define SHP_PALETTE shp_ActivePalette
#define SHP_MARKER_A_ADDR ((int) &shp_KeyColorRedMask)
#define SHP_MARKER_B_ADDR ((int) shp_KeyColorBlue)
#define SHP_TAG_TMP_ADDR ((int) str_d2_shp_GrabBit8_ShapeHeader)
#define SHP_TAG_OUT_ADDR ((int) str_shp_t_ShapeHeader)
#if defined(REBREW_GOLD)
#define SHP_PITCH(p) ((unsigned short) (p))
#else
#define SHP_PITCH(p) (p)
#endif

/* Lay out one text block: scan the 8-bit glyph rows for the used bounds,
   replace the two row markers with blanks, pack the glyph runs into the
   block and return a right-sized copy. */
/* ADDRESS: GOLD 0x0047ad30 */
/* ADDRESS: GOLDTL 0x00478400 */
/* ADDRESS: GOLDDE 0x0047ad40 */
unsigned int* d2_GrabBit8(
	int xOffset,
	int yOffset,
	unsigned int width,
	unsigned int height,
	int pixelData,
	char mode,
	int stride
)
{
	int stride_local = stride;
	unsigned int scan_count_or_encoded_bytes;
	unsigned int left_edge_or_row_run_count;
	unsigned int scan_coordinate;
	unsigned int right_edge;
	unsigned int bottom_edge;
	unsigned int top_edge_or_encoded_row_index;
	int total_run_count;
	unsigned int* temporary_shape;
	int row_address;
	int source_row_offset;
	unsigned int column_or_palette_offset;
	char palette_index;

	char* source_row;
	int* row_run_count_slot;
	int bottom_exclusive_or_source_offset;
	int* run_write_cursor;
	unsigned short marker_green_blue;
	unsigned int* packed_shape;
	int encoded_row_offsets[864];

	column_or_palette_offset = 0;
	right_edge = 0;
	left_edge_or_row_run_count = width;
	bottom_edge = 0;
	top_edge_or_encoded_row_index = height;
	total_run_count = 0;
	scan_coordinate = 0;
	scan_count_or_encoded_bytes = height;
	temporary_shape = m_alloc((width * 8 + 4) * height + 0x32, (char*) SHP_TAG_TMP_ADDR);
	if ((int) scan_count_or_encoded_bytes > 0) {
		row_address = yOffset * SHP_PITCH(stride_local) + xOffset + pixelData;
		do {
			column_or_palette_offset = 0;
			if ((int) width > 0) {
				do {
					palette_index = *(char*) (row_address + column_or_palette_offset);
					if (palette_index && (int) column_or_palette_offset > (int) (right_edge & 0xffff)) {
						right_edge = column_or_palette_offset;
					}
					palette_index = *(char*) (row_address + column_or_palette_offset);
					if (palette_index && (int) column_or_palette_offset < (int) (left_edge_or_row_run_count & 0xffff)) {
						left_edge_or_row_run_count = column_or_palette_offset;
					}
					palette_index = *(char*) (row_address + column_or_palette_offset);
					if (palette_index && (int) scan_coordinate > (int) (bottom_edge & 0xffff)) {
						bottom_edge = scan_coordinate;
					}
					palette_index = *(char*) (row_address + column_or_palette_offset);
					if (palette_index && (int) scan_coordinate < (int) (top_edge_or_encoded_row_index & 0xffff)) {
						top_edge_or_encoded_row_index = scan_coordinate;
					}
					column_or_palette_offset += 1;
				} while ((int) column_or_palette_offset < (int) width);
			}
			scan_coordinate += 1;
			row_address += SHP_PITCH(stride_local);
		} while ((int) scan_coordinate < (int) scan_count_or_encoded_bytes);
	}
	if ((unsigned short) right_edge < (unsigned short) left_edge_or_row_run_count ||
		(unsigned short) bottom_edge < (unsigned short) top_edge_or_encoded_row_index) {
		right_edge = 0;
		left_edge_or_row_run_count = 0;
		bottom_edge = 0;
		top_edge_or_encoded_row_index = 0;
	}
	column_or_palette_offset = right_edge + 1;
	bottom_exclusive_or_source_offset = bottom_edge + 1;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_4.s16 = left_edge_or_row_run_count;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_a.s16 = (short) bottom_exclusive_or_source_offset;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_14.s16 = (short) bottom_exclusive_or_source_offset;
	source_row_offset = 0;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_6.s16 = (short) column_or_palette_offset;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_8.s16 = (unsigned short) top_edge_or_encoded_row_index;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_e.s16 = left_edge_or_row_run_count;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_10.s16 = (unsigned short) top_edge_or_encoded_row_index;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_12.s16 = (short) column_or_palette_offset;
	if ((int) scan_count_or_encoded_bytes > 0) {
		do {
			scan_count_or_encoded_bytes = width;
			if ((int) width > 0) {
				do {
					column_or_palette_offset = (unsigned int) *(unsigned char*) (source_row_offset + pixelData) * 4;
					if ((unsigned char) SHP_PALETTE[column_or_palette_offset + 0] == SHP_KEY_RGB.r &&
						(unsigned char) SHP_PALETTE[column_or_palette_offset + 1] ==
							(unsigned char) *(unsigned short*) ((char*) &SHP_KEY_RGB + 1) &&
						(unsigned char) SHP_PALETTE[column_or_palette_offset + 2] ==
							(unsigned char) (*(unsigned short*) ((char*) &SHP_KEY_RGB + 1) >> 8)) {
						*(char*) (source_row_offset + pixelData) = 0;
					}
					scan_count_or_encoded_bytes -= 1;
				} while (scan_count_or_encoded_bytes);
			}
			source_row_offset += 1;
		} while (source_row_offset < (int) height);
	}
	scan_count_or_encoded_bytes = 0;
	if ((int) height > 0) {
		source_row_offset = yOffset * SHP_PITCH(stride_local) + xOffset;
		source_row_offset += pixelData;
		do {
			scan_coordinate = 0;
			if ((int) width > 0) {
				do {
					palette_index = *(char*) (source_row_offset + scan_coordinate);
					if ((unsigned char) SHP_PALETTE[(unsigned char) palette_index * 4 + 0] ==
						*(unsigned char*) SHP_MARKER_B_ADDR) {
						marker_green_blue = *(unsigned short*) (SHP_MARKER_B_ADDR + 1);
						if ((unsigned char) SHP_PALETTE[(unsigned char) palette_index * 4 + 1] ==
								(unsigned char) marker_green_blue &&
							(unsigned char) SHP_PALETTE[(unsigned char) palette_index * 4 + 2] ==
								(unsigned char) *(unsigned char*) ((char*) &marker_green_blue + 1)) {
							left_edge_or_row_run_count = scan_coordinate;
							top_edge_or_encoded_row_index = scan_count_or_encoded_bytes;
							*(char*) (source_row_offset + scan_coordinate) = 0;
						}
					}
					if ((unsigned char) SHP_PALETTE[(unsigned char) palette_index * 4 + 0] ==
						*(unsigned char*) SHP_MARKER_A_ADDR) {
						marker_green_blue = *(unsigned short*) (SHP_MARKER_A_ADDR + 1);
						if ((unsigned char) SHP_PALETTE[(unsigned char) palette_index * 4 + 1] ==
								(unsigned char) marker_green_blue &&
							(unsigned char) SHP_PALETTE[(unsigned char) palette_index * 4 + 2] ==
								(unsigned char) *(unsigned char*) ((char*) &marker_green_blue + 1)) {
							right_edge = scan_coordinate;
							bottom_edge = scan_count_or_encoded_bytes;
							*(char*) (source_row_offset + scan_coordinate) = 0;
						}
					}
					scan_coordinate += 1;
				} while ((int) scan_coordinate < (int) width);
			}
			scan_count_or_encoded_bytes += 1;
			source_row_offset += SHP_PITCH(stride_local);
		} while ((int) scan_count_or_encoded_bytes < (int) height);
	}
	((SHP_SHAPE_HEADER*) temporary_shape)->f_16.s16 = left_edge_or_row_run_count;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_18.s16 = top_edge_or_encoded_row_index;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_1a.s16 = right_edge;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_1c.s16 = bottom_edge;
	*temporary_shape = 0x32;
	top_edge_or_encoded_row_index = 0;
	if (((SHP_SHAPE_HEADER*) temporary_shape)->f_a.u16 > 0) {
		bottom_exclusive_or_source_offset = yOffset * SHP_PITCH(stride_local);
		source_row = (char*) (bottom_exclusive_or_source_offset + xOffset + pixelData);
		source_row_offset = bottom_exclusive_or_source_offset;
		do {
			left_edge_or_row_run_count = 0;
			row_run_count_slot = (int*) (*temporary_shape + (int) temporary_shape);
			*temporary_shape = *temporary_shape + 4;
			run_write_cursor = (int*) (*temporary_shape + (int) temporary_shape);
			encoded_row_offsets[top_edge_or_encoded_row_index] = (int) row_run_count_slot - (int) temporary_shape;
			bottom_exclusive_or_source_offset = 0;
			if (((SHP_SHAPE_HEADER*) temporary_shape)->f_6.u16 > 0) {
				do {
					*run_write_cursor = 0;
					run_write_cursor[1] = 0;
					palette_index = *(char*) (source_row + bottom_exclusive_or_source_offset);
					while (!palette_index &&
						   bottom_exclusive_or_source_offset < (int) (((SHP_SHAPE_HEADER*) temporary_shape)->f_6.u16)) {
						bottom_exclusive_or_source_offset += 1;
						*run_write_cursor = *run_write_cursor + 1;
						palette_index = *(char*) (source_row + bottom_exclusive_or_source_offset);
					}
					while ((palette_index = *(char*) (run_write_cursor[1] + source_row_offset +
													  bottom_exclusive_or_source_offset + xOffset + pixelData)) &&
						   (unsigned int) (run_write_cursor[1] + bottom_exclusive_or_source_offset) <
							   (unsigned int) ((SHP_SHAPE_HEADER*) temporary_shape)->f_6.u16) {
						run_write_cursor[1] += 1;
						palette_index = *(char*) (run_write_cursor[1] + source_row_offset +
												  bottom_exclusive_or_source_offset + xOffset + pixelData);
					}
					memcpy(
						&run_write_cursor[2],
						(char*) (source_row + bottom_exclusive_or_source_offset),
						run_write_cursor[1]
					);
					if ((unsigned int) run_write_cursor[1] > 0) {
						bottom_exclusive_or_source_offset += run_write_cursor[1] - 1;
					}
					else {
						bottom_exclusive_or_source_offset += run_write_cursor[1];
					}
					((SHP_SHAPE_HEADER*) temporary_shape)->f_2e.s32 =
						((SHP_SHAPE_HEADER*) temporary_shape)->f_2e.s32 + run_write_cursor[1];
					scan_count_or_encoded_bytes = run_write_cursor[1] + 8;
					*temporary_shape = *temporary_shape + scan_count_or_encoded_bytes;
					run_write_cursor = (int*) (*temporary_shape + (int) temporary_shape);
					total_run_count += 1;
					left_edge_or_row_run_count += 1;
					bottom_exclusive_or_source_offset += 1;
				} while (bottom_exclusive_or_source_offset < (int) (((SHP_SHAPE_HEADER*) temporary_shape)->f_6.u16));
			}
			top_edge_or_encoded_row_index += 1;
			source_row_offset += SHP_PITCH(stride_local);
			source_row += SHP_PITCH(stride_local);
			*row_run_count_slot = left_edge_or_row_run_count;
		} while ((int) top_edge_or_encoded_row_index < (int) (((SHP_SHAPE_HEADER*) temporary_shape)->f_a.u16));
	}
	((SHP_SHAPE_HEADER*) temporary_shape)->f_2a.u32 = *temporary_shape;
	scan_count_or_encoded_bytes = (unsigned int) ((SHP_SHAPE_HEADER*) temporary_shape)->f_a.u16 << 2;
	*temporary_shape = *temporary_shape + scan_count_or_encoded_bytes;
	shp_WriteFrameOffsets(encoded_row_offsets, (char*) temporary_shape);
	*((char*) temporary_shape + 0xd) = mode;
	((SHP_SHAPE_HEADER*) temporary_shape)->f_26.s32 = total_run_count;
	packed_shape = m_alloc(*temporary_shape, (char*) SHP_TAG_OUT_ADDR);
	memcpy(packed_shape, temporary_shape, *temporary_shape);
	m_FreeTracked(temporary_shape);
	return packed_shape;
}
