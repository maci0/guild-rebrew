#include "Develop/Units/d2.v1/client_dialog_helpers.h"
extern char str_gfx_bitmap[];

void* m_alloc(unsigned int, char*);
unsigned char d2_GetBMPData(void* bitmap_path, void* pixel_buffer, int flip_rows);

/* ADDRESS: GOLDTL 0x00475740 */
void* d2_LoadBitmap8(void* bitmap_path)
{
	unsigned int packed_dimensions;
	void* pixel_buffer;

	packed_dimensions = d2_ReadBmpDimensions(bitmap_path);
	if (packed_dimensions == 0) {
		return 0;
	}
	pixel_buffer = m_alloc((packed_dimensions >> 16) * (packed_dimensions & 0xffff), str_gfx_bitmap);
	d2_GetBMPData(bitmap_path, pixel_buffer, 1);
	return pixel_buffer;
}
