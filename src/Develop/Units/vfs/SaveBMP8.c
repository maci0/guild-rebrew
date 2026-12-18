/* clang-format off */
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

/* ADDRESS: GOLDTL 0x00401d10 */
char SaveBMP8(char* path, int width, int height, unsigned char* pixels, unsigned char* palette)
{
	BITMAPFILEHEADER header;
	BITMAPINFOHEADER info;
	unsigned char colors[1024];
	char* stream;
	int i;

	fill0((char*) &info, sizeof(info));
	fill0((char*) &header, sizeof(header));
	header.bfType = 0x4d42;
	header.bfSize = height * width + 0x436;
	header.bfReserved2 = 0;
	header.bfReserved1 = 0;
	header.bfOffBits = 0x436;
	for (i = 0; i < 256; i++) {
		colors[i * 4] = palette != 0 ? palette[i * 3 + 2] : i;
		colors[i * 4 + 1] = palette != 0 ? palette[i * 3 + 1] : i;
		colors[i * 4 + 2] = palette != 0 ? palette[i * 3] : i;
		colors[i * 4 + 3] = 0;
	}
	info.biWidth = width;
	info.biSize = sizeof(info);
	info.biHeight = height;
	info.biPlanes = 1;
	info.biBitCount = 8;
	info.biCompression = 0;
	info.biSizeImage = 0;
	info.biYPelsPerMeter = 1;
	info.biXPelsPerMeter = 1;
	info.biClrUsed = 0;
	info.biClrImportant = 0;
	stream = vfs_Tfopen(path, "wbn", vfs_RootDir);
	if (stream != 0) {
		vfs_fwrite(&header, sizeof(header), 1, stream);
		vfs_fwrite(&info, sizeof(info), 1, stream);
		vfs_fwrite(colors, sizeof(colors), 1, stream);
		for (i = height - 1; i >= 0; i--) {
			vfs_fwrite(pixels + i * width, width, 1, stream);
		}
		CloseVfsStream(stream);
		return 1;
	}
	return 0;
}
