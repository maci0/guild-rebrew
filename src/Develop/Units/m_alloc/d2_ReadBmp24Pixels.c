#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/m_alloc/d2_bmp_info_header.h"

#include <stdio.h>
#include <stdlib.h>

#if defined(REBREW_GOLD)
#define BMP_OPEN(path, mode) fopen(path, mode)
#else
#define BMP_OPEN(path, mode) _wfopen((const wchar_t*) (path), (const wchar_t*) (mode))
#endif
#define BMP_SEEK fseek
#define BMP_READ fread
#define BMP_CLOSE fclose
#define BMP_READ_MODE str_rb

/* ADDRESS: GOLD 0x004789f0 */
/* ADDRESS: GOLDTL 0x004758b0 */
int d2_ReadBmp24Pixels(char* name, unsigned char* rgb_pixels)
{
	D2_BMP_INFO_HEADER bitmap_info;
	unsigned char* third_channel_cursor;
	unsigned char saved_blue_channel;
	void* bitmap_stream;
	int row_or_remaining_pixels;
	int signed_height_or_pixel_count;
	int row_bytes;
	int bottom_up;

	bitmap_stream = BMP_OPEN(name, BMP_READ_MODE);
	if (bitmap_stream != 0) {
		BMP_SEEK(bitmap_stream, 0xe, 0);
		BMP_READ(((unsigned char*) &bitmap_info), 1, 0x28, bitmap_stream);
		BMP_SEEK(bitmap_stream, bitmap_info.colors_used * 4 + 0x36, 0);
		if (bitmap_info.compression != 0 || bitmap_info.planes != 1 || bitmap_info.bits_per_pixel != 0x18) {
			BMP_CLOSE(bitmap_stream);
			goto fail_1;
		}
		signed_height_or_pixel_count = bitmap_info.height;
		bottom_up = signed_height_or_pixel_count >= 0;
		bitmap_info.height = abs(signed_height_or_pixel_count);
		row_bytes = bitmap_info.width * 3;
		for (row_or_remaining_pixels = 0; row_or_remaining_pixels < bitmap_info.height; row_or_remaining_pixels++) {
			if (!bottom_up) {
				BMP_READ(
					rgb_pixels + row_or_remaining_pixels * bitmap_info.width * 3,
					1,
					bitmap_info.width * 3,
					bitmap_stream
				);
			}
			else {
				BMP_READ(
					rgb_pixels + (bitmap_info.height - row_or_remaining_pixels - 1) * bitmap_info.width * 3,
					1,
					bitmap_info.width * 3,
					bitmap_stream
				);
			}
			if (row_bytes & 3) {
				BMP_SEEK(bitmap_stream, 4 - (row_bytes & 3), 1);
			}
		}
		BMP_CLOSE(bitmap_stream);
		signed_height_or_pixel_count = bitmap_info.width * bitmap_info.height;
		if (signed_height_or_pixel_count > 0) {
			third_channel_cursor = rgb_pixels + 2;
			row_or_remaining_pixels = signed_height_or_pixel_count;
			do {
				saved_blue_channel = third_channel_cursor[-2];
				third_channel_cursor[-2] = third_channel_cursor[0];
				third_channel_cursor[0] = saved_blue_channel;
				third_channel_cursor += 3;
			} while (--row_or_remaining_pixels);
		}
		goto fail_1;
	}
	return 0;
fail_1:
	return 1;
}
