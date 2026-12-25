/* clang-format off */

#if !defined(REBREW_GOLDDETL)
#include "Develop/Units/m_alloc/m_alloc.h"
#endif
#include "Develop/Units/vfs/vfs.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
/* clang-format on */

#if defined(REBREW_GOLD)
#define stream_write vfs_WriteInt
#endif

#if !defined(REBREW_GOLD)
#define stream_write vfs_WriteInt32
#endif

typedef struct VFS_FILE VFS_FILE;

typedef struct VFS_DIR VFS_DIR;

typedef struct {
	unsigned int biSize;
	int biWidth;
	int biHeight;
	unsigned short biPlanes;
	unsigned short biBitCount;
	unsigned int biCompression;
	unsigned int biSizeImage;
	int biXPelsPerMeter;
	int biYPelsPerMeter;
	unsigned int biClrUsed;
	unsigned int biClrImportant;
} BmpInfoHeader;

extern const unsigned int vfs_Crc32Table[];
extern char vfs_ConfigLineBuffer[];
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
char* vfs_fgets(char* buf, int size, void* f);
int vfs_ReadData(char* buf, int size, int count, char* stream);
void vfs_WriteInt32(int, int);
void vfs_WriteInt(int, int);
void vfs_WriteByte(int, int);
void vfs_fseek(void* f, int off, int whence);

#if defined(REBREW_GOLDDETL)
void* m_alloc(int size, const char* tag);
#endif
void m_FreeTracked(void* p);
int d3_QuantizeImageOctree(void* dst, void* src, int w, int h, int mode, int pitch, void* fmt);

/* ADDRESS: GOLDDETL 0x00401410 */
/* ADDRESS: GOLD 0x00401410 */
/* ADDRESS: GOLDTL 0x00401590 */
/* ADDRESS: GOLDDE 0x00401410 */
char vfs_ReadBmpInfo(const char* name, int* width, int* height, int* bpp)
{
	BITMAPINFOHEADER bih;
	char result;
	void* f;

	result = 0;
	f = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (f != 0) {
		vfs_fseek(f, 0xe, 0);
		vfs_ReadData((char*) &bih, 1, 0x28, f);
		CloseVfsStream(f);
		if (bih.biPlanes == 1 && (bih.biBitCount == 8 || bih.biBitCount == 0x18) &&
			(bih.biCompression == 1 || bih.biCompression == 0)) {
			if (width != 0) {
				*width = bih.biWidth;
			}
			if (height != 0) {
				*height = abs(bih.biHeight);
			}
			if (bpp != 0) {
				*bpp = bih.biBitCount;
			}
			result = 1;
		}
	}
	return result;
}

/* Block copy: copy n bytes from src to dst: bytewise up to a 4-byte destination
 * boundary, then dwords, then the tail. Asm because the original likely used an
 * inline asm copy, and no MSVC 6 memcpy spelling emits this sequence
 * (docs/handwritten-asm.md). */
__inline static void vfs_CopyBytes(char* dst, char* src, int n)
{
#ifdef NOASM
	while (n-- > 0) {
		*dst++ = *src++;
	}
#else
	/* clang-format off */
	__asm {
		mov edi, dst         ; edi = destination
		mov esi, src         ; esi = source
		mov ebx, n           ; ebx = byte count
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short CopyTail   ; too short for the aligned path: do it all bytewise
		rep movsb            ; copy one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep movsd            ; copy four bytes at a time
	CopyTail:
		add ecx, ebx         ; ecx = remaining bytes
		rep movsb            ; copy one byte at a time
	}
	/* clang-format on */
#endif
}

/* Block fill: store the low byte of value n times at dst, in the same three
 * steps. Asm for the same reason; no MSVC 6 memset spelling emits it. */
__inline static void vfs_FillBytes(char* dst, int value, int n)
{
#ifdef NOASM
	while (n-- > 0) {
		*dst++ = (char) value;
	}
#else
	/* clang-format off */
	__asm {
		mov edi, dst         ; edi = destination
		mov eax, value       ; eax = fill value
		mov ebx, n           ; ebx = byte count
		mov ah, al           ; replicate the fill byte into ah
		shl eax, 0x10        ; move the two fill bytes to the high word
		mov ecx, eax         ; copy them
		shr ecx, 0x10        ; back down to the low word
		add eax, ecx         ; eax = fill byte in all four bytes
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short FillTail   ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	FillTail:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
}

#if !defined(REBREW_GOLDDETL)
#define m_alloc ((void* (*)(int, char*) ) m_alloc)
#endif
/* flags: 1 load the pixels, 2 load the palette, 8 expand to 24 bit,
 * 0x10 expand to 32 bit, 0x20 swap red and blue in the 32 bit output. */
/* ADDRESS: GOLD 0x004014d0 */
/* ADDRESS: GOLDTL 0x00401650 */
/* ADDRESS: GOLDDETL 0x004014d0 */
/* ADDRESS: GOLDDE 0x004014d0 */
char vfs_LoadBmpBuffer(const char* name, char* buf, char* palbuf, int flags)
{
	BmpInfoHeader bih;
	char pal[0x300];
	unsigned char pair[2];
	void* f;
	char* pixels;
	char* pal2;
	char* tmp;
	int bpr;
	unsigned char is24;
	unsigned char to24;
	unsigned char want_pixels;
	unsigned char want_palette;
	int i;
	int n;

	pixels = 0;
	pal2 = 0;
	f = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (f == 0) {
		goto fail;
	}
	vfs_fseek(f, 0xe, 0);
	vfs_ReadData((char*) &bih, 1, 0x28, f);
	if (buf == 0) {
		flags &= ~1;
	}
	if ((flags & 0x10) == 0x10) {
		flags |= 8;
	}
	if (palbuf == 0 || ((flags & 8) == 8 && (flags & 2) == 2)) {
		flags &= ~2;
	}
	is24 = 0;
	to24 = 0;
	want_pixels = 0;
	want_palette = 0;
	if (bih.biPlanes == 1) {
		if (bih.biBitCount == 0x18 && bih.biCompression == 0) {
			is24 = 1;
		}
		else {
			is24 = 0;
			if (bih.biBitCount != 8) {
				goto bad_format;
			}
			if (bih.biCompression != 1 && bih.biCompression != 0) {
			bad_format:
				CloseVfsStream(f);
			fail:
				return 0;
			}
			if (bih.biClrUsed == 0) {
				bih.biClrUsed = 0x100;
			}
		}
		to24 = (flags & 8) == 8;
	}
	bpr = bih.biWidth;
	if (is24) {
		bpr *= 3;
	}
	if ((flags & 1) == 1) {
		want_pixels = 1;
	}
	if ((flags & 2) == 2) {
		want_palette = 1;
		if (is24 && !want_pixels) {
			want_pixels = 1;
		}
	}
	if (want_pixels) {
		if (is24 == to24 && buf != 0) {
			pixels = buf;
		}
		else {
			pixels = m_alloc(abs(bih.biHeight) * bpr, "!bmp:LoadBMPBuffer");
			if (!is24) {
				want_palette = 1;
			}
		}
	}
	if (want_palette && !is24) {
		pal2 = (to24 || palbuf == 0) ? (char*) m_alloc(0x300, "!bmp:tLoadBMPPal") : palbuf;
		tmp = m_alloc(0x400, "!bmp:tLoadBMP4bPal");
		vfs_fseek(f, 0x36, 0);
		vfs_ReadData(tmp, 4, bih.biClrUsed, f);
		for (i = 0; i < (int) bih.biClrUsed; i++) {
			pal2[i * 3 + 0] = tmp[i * 4 + 2];
			pal2[i * 3 + 1] = tmp[i * 4 + 1];
			pal2[i * 3 + 2] = tmp[i * 4 + 0];
		}
		m_FreeTracked(tmp);
	}
	if (want_pixels) {
		if (!is24) {
			vfs_fseek(f, bih.biClrUsed * 4 + 0x36, 0);
			if (bih.biCompression == 1) {
				int row;
				int col;

				row = 0;
				col = 0;
				while (row < abs(bih.biHeight)) {
					vfs_ReadData((char*) pair, 1, 2, f);
					if (pair[0] == 0) {
						switch (pair[1]) {
						case 0:
							col = 0;
							row++;
							break;
						case 1:
							col = 0;
							row = abs(bih.biHeight);
							break;
						case 2:
							vfs_ReadData((char*) pair, 1, 2, f);
							col += pair[0];
							row += pair[1];
							break;
						default:
							vfs_ReadData(pixels + row * bih.biWidth + col, pair[1] + (pair[1] & 1), 1, f);
							col += pair[1];
							break;
						}
					}
					else {
						vfs_FillBytes(pixels + row * bih.biWidth + col, pair[1], pair[0]);
						col += pair[0];
					}
				}
			}
			else {
				vfs_ReadData(pixels, bpr, abs(bih.biHeight), f);
			}
		}
		else {
			vfs_fseek(f, 0x36, 0);
			vfs_ReadData(pixels, bpr, abs(bih.biHeight), f);
			for (i = 0; i < abs(bih.biHeight) * bih.biWidth; i++) {
				pair[0] = pixels[i * 3];
				pixels[i * 3] = pixels[i * 3 + 2];
				pixels[i * 3 + 2] = pair[0];
			}
		}
		if (bih.biHeight > 0) {
			tmp = m_alloc(bpr, "!bmp:tGetBMPFlip");
			n = abs(bih.biHeight);
			for (i = 0; i < n / 2; i++) {
				vfs_CopyBytes(tmp, pixels + i * bpr, bpr);
				vfs_CopyBytes(pixels + i * bpr, pixels + (n - 1 - i) * bpr, bpr);
				vfs_CopyBytes(pixels + (n - 1 - i) * bpr, tmp, bpr);
			}
			m_FreeTracked(tmp);
		}
	}
	CloseVfsStream(f);
	if (is24 != to24 && (flags & 1)) {
		if (to24) {
			n = abs(bih.biHeight) * bpr;
			for (i = 0; i < n; i++) {
				buf[i * 3 + 0] = pal2[(unsigned char) pixels[i] * 3 + 0];
				buf[i * 3 + 1] = pal2[(unsigned char) pixels[i] * 3 + 1];
				buf[i * 3 + 2] = pal2[(unsigned char) pixels[i] * 3 + 2];
			}
		}
		else {
			if (pal2 == 0) {
				pal2 = palbuf;
			}
			d3_QuantizeImageOctree(pixels, buf, bih.biWidth, abs(bih.biHeight), 0x100, 1, pal);
			if (pal2 != 0) {
				for (i = 0; i < 0x100; i++) {
					pal2[i * 3 + 0] = pal[i];
					pal2[i * 3 + 1] = pal[0x100 + i];
					pal2[i * 3 + 2] = pal[0x200 + i];
				}
			}
		}
	}
	if (pixels != buf) {
		m_FreeTracked(pixels);
	}
	if (pal2 != 0 && (to24 || palbuf == 0)) {
		m_FreeTracked(pal2);
	}
	if ((flags & 0x10) == 0x10 && buf != 0) {
		unsigned int count;
		char* src;
		char* dst;
		char c0;
		char c1;
		char c2;

		count = abs(bih.biHeight) * bih.biWidth;
		src = buf + count * 3 - 3;
		dst = buf + count * 4 - 4;
		if ((flags & 0x20) == 0x20) {
			while (count > 0) {
				c0 = src[0];
				c1 = src[1];
				c2 = src[2];
				dst[0] = c2;
				dst[1] = c1;
				dst[2] = c0;
				dst[3] = 0;
				src -= 3;
				dst -= 4;
				count--;
			}
		}
		else {
			while (count > 0) {
				c0 = src[0];
				c1 = src[1];
				c2 = src[2];
				dst[0] = c0;
				dst[1] = c1;
				dst[2] = c2;
				dst[3] = 0;
				src -= 3;
				dst -= 4;
				count--;
			}
		}
	}
	return 1;
}
#if !defined(REBREW_GOLDDETL)
#undef m_alloc
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

#endif

#if defined(REBREW_GOLD)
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
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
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

#endif

#if !defined(REBREW_GOLDDETL)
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

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* Averages the palette colour of an 8-bit image, weighted by pixel count. */
/* ADDRESS: GOLDTL 0x00402090 */
char vfs_CalcBmpAverageColor(const char* name, unsigned char* out)
{
	char r;
	int n;
	unsigned char* pix;
	unsigned int hist[0x100];
	unsigned char pal[0x300];
	float sum[3];
	float inv;
	int i;
	int k;

	/* w/h and len/d are block-scoped so their frame slots are reused by pix
	 * and the conversion temporaries, as in the reference frame. */
	r = 0;
	if (out != 0 && name != 0) {
		int w;
		int h;

		if (!vfs_ReadBmpInfo(name, &w, &h, 0)) {
			return 0;
		}
		n = w * h;
	}
	else {
		return 0;
	}
	pix = m_alloc(n, "!bmp:GetColor(data)");
	if (vfs_LoadBmpBuffer(name, pix, pal, 7)) {
		{
			int len;
			unsigned int* d;

			len = 0x400;
			d = hist;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (d);
				int fill_len_ = (int) (len);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of
			 * eax), bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax,
			 * ebx, ecx and edi; the compiler saves the ebx and edi it sees used. Asm because the
			 * original likely used an inline asm fill macro, and no MSVC 6 memset spelling emits
			 * this sequence (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, d           ; edi = destination
				mov ebx, len         ; ebx = byte count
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
		for (i = 0; i < n; i++) {
			hist[pix[i]]++;
		}
		inv = 1.0f / (float) n;
		sum[2] = 0;
		sum[1] = 0;
		sum[0] = 0;
		for (i = 0; i < 0x100; i++) {
			for (k = 0; k < 3; k++) {
				sum[k] += (float) pal[i * 3 + k] * (float) hist[i] * inv;
			}
		}
		out[2] = sum[0];
		out[1] = sum[1];
		out[0] = sum[2];
		r = 1;
	}
	m_FreeTracked(pix);
	return r;
}

#endif
