/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
#include <windows.h>

#include "Develop/Units/vfs/vfs.h"
/* clang-format on */

/* Inferred helper name; original operand-homed assembly is documented in
 * docs/msvc6-allocator.md and the target-scoped source evidence. */
__inline static void fill0(char* dst, int size)
{
	char* d;
	int n;

	n = size;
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
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, d           ; edi = destination
		mov ebx, n           ; ebx = byte count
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
}
/* ADDRESS: GOLD 0x00401b90 */
/* ADDRESS: GOLDTL 0x00401ed0 */
/* ADDRESS: GOLDDE 0x00401b90 */
char SaveBMP24(char* path, int width, int height, unsigned char* pixels)
{
	BITMAPFILEHEADER header;
	BITMAPINFO info;
	unsigned char* row;
	int y;
	int x;
	char* stream;

	fill0((char*) &info, sizeof(info));
	fill0((char*) &header, sizeof(header));
	info.bmiHeader.biPlanes = 1;
	info.bmiHeader.biYPelsPerMeter = 1;
	header.bfType = 0x4d42;
	header.bfSize = width * height * 3 + 0x3a;
	header.bfReserved2 = 0;
	header.bfReserved1 = 0;
	info.bmiColors[0].rgbRed = 0;
	info.bmiColors[0].rgbGreen = 0;
	info.bmiColors[0].rgbBlue = 0;
	info.bmiHeader.biCompression = 0;
	info.bmiHeader.biSizeImage = 0;
	info.bmiHeader.biClrUsed = 0;
	info.bmiHeader.biClrImportant = 0;
	info.bmiHeader.biXPelsPerMeter = 1;
	header.bfOffBits = 0x3a;
	info.bmiHeader.biSize = sizeof(info.bmiHeader);
	info.bmiHeader.biWidth = width;
	info.bmiHeader.biHeight = height;
	info.bmiHeader.biBitCount = 24;
	stream = vfs_Tfopen(path, "wbn", vfs_RootDir);
	if (stream != 0) {
		row = m_alloc(width * 3, "!bmp:SaveBMP24(temp_row)");
		vfs_fwrite(&header, sizeof(header), 1, stream);
		vfs_fwrite(&info, sizeof(info), 1, stream);
		for (y = height - 1; y >= 0; y--) {
			for (x = 0; x < width; x++) {
				row[x * 3] = pixels[(y * width + x) * 3 + 2];
				row[x * 3 + 1] = pixels[(y * width + x) * 3 + 1];
				row[x * 3 + 2] = pixels[(y * width + x) * 3];
			}
			vfs_fwrite(row, width * 3, 1, stream);
		}
		CloseVfsStream(stream);
		m_FreeTracked(row);
		return 1;
	}
	return 0;
}

void bmp_padding_after_save(void)
{
}
