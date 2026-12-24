/* clang-format off */
#include "Develop/Units/vfs/vfs.h"
#include <string.h>
#include <stdlib.h>
#include <windows.h>
/* clang-format on */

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

char* strrchr(const char*, int);
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);

char* vfs_fgets(char* buf, int size, void* f);
int vfs_ReadData(char* buf, int size, int count, char* stream);
unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);
void vfs_WriteInt32(int, int);
#ifdef REBREW_GOLD
void vfs_WriteInt(int, int);
#define stream_write vfs_WriteInt
#else
#define stream_write vfs_WriteInt32
#endif
void vfs_WriteByte(int, int);
void vfs_WriteInt(int, int);
void vfs_fseek(void* f, int off, int whence);
void* m_alloc(int size, const char* tag);
void m_FreeTracked(void* p);
int d3_QuantizeImageOctree(void* dst, void* src, int w, int h, int mode, int pitch, void* fmt);

/* Client twin of GOLD's vfs_CalcCrc32 (0x401000, 52 B): same crc32 over a */
/* 256-entry table, but the client's table sits at 0x6624a0 (GOLD's at */
/* 0x5eb380) and the loop shape that reproduces the client bytes is */
/* `while (n > 0)` with a walking pointer. */

/* ADDRESS: GOLD 0x00401000 */
/* ADDRESS: GOLDTL 0x00401000 */
/* ADDRESS: GOLDDETL 0x00401000 */
/* ADDRESS: GOLDDE 0x00401000 */
unsigned int vfs_CalcCrc32(unsigned char* buf, unsigned int n)
{
	unsigned int crc;

	crc = 0xffffffffu;
	while (n > 0) {
		crc = vfs_Crc32Table[(crc & 0xff) ^ *buf] ^ (crc >> 8);
		buf++;
		n--;
	}
	return ~crc;
}

/* ADDRESS: GOLDDETL 0x00401040 */
/* ADDRESS: GOLD 0x00401040 */
/* ADDRESS: GOLDTL 0x00401040 */
/* ADDRESS: GOLDDE 0x00401040 */
char* StripPathAndExt(char* path)
{
	char* p;
	char* q;

	q = strrchr(path, '\\');
	p = q + 1;
	if (q == 0) {
		p = path;
	}
	q = strrchr(p, '/');
	if (q != 0) {
		p = q + 1;
	}
	q = strrchr(path, '.');
	if (q != 0) {
		*q = 0;
	}
	return p;
}

/* ADDRESS: GOLDDETL 0x00401090 */
/* ADDRESS: GOLD 0x00401090 */
/* ADDRESS: GOLDTL 0x00401090 */
/* ADDRESS: GOLDDE 0x00401090 */
int vfs_FileExists(char* path)
{
	/* Native code reuses the argument slot for the resolved directory. */
	return vfs_LookupPath(path, vfs_RootDir, (VFS_DIR**) &path) != 0;
}

/* ADDRESS: GOLDDETL 0x004010b0 */
/* ADDRESS: GOLD 0x004010b0 */
/* ADDRESS: GOLDTL 0x004010b0 */
/* ADDRESS: GOLDDE 0x004010b0 */
char* vfs_ReadConfigLine(void* stream)
{
	int i;
	char* p;

	while (vfs_fgets(vfs_ConfigLineBuffer, 0x100, stream)) {
		i = strlen(vfs_ConfigLineBuffer) - 1;
		while (i > -1 && (vfs_ConfigLineBuffer[i] == '\n' || vfs_ConfigLineBuffer[i] == '\r' ||
						  vfs_ConfigLineBuffer[i] == '\t' || vfs_ConfigLineBuffer[i] == ' ')) {
			i--;
		}
		if (i < 0) {
			continue;
		}
		vfs_ConfigLineBuffer[i + 1] = 0;
		p = vfs_ConfigLineBuffer;
		while (*p != 0 && (*p == '\n' || *p == '\r' || *p == '\t' || *p == ' ')) {
			p++;
		}
		if (*p != 0 && *p != ';') {
			_strupr(p);
			return p;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00401180 */
/* ADDRESS: GOLDDETL 0x00401180 */
/* ADDRESS: GOLD 0x00401180 */
/* ADDRESS: GOLDDE 0x00401180 */
int vfs_ReadByte(void* a, void* b)
{
	return vfs_ReadData(b, 1, 1, a);
}

/* ADDRESS: GOLDTL 0x004011a0 */
/* ADDRESS: GOLDDETL 0x004011a0 */
/* ADDRESS: GOLD 0x004011a0 */
/* ADDRESS: GOLDDE 0x004011a0 */
void vfs_ReadCString(void* a0, char* text)
{
	char* cursor;

	cursor = text - 1;
	do {
		vfs_ReadByte(a0, cursor + 1);
		cursor = cursor + 1;
	} while (*cursor != 0);
}

/* ADDRESS: GOLD 0x004011d0 */
/* ADDRESS: GOLDTL 0x004011d0 */
/* ADDRESS: GOLDDETL 0x004011d0 */
/* ADDRESS: GOLDDE 0x004011d0 */
int vfs_ReadDword(void* a, void* b)
{
	return vfs_ReadData(b, 4, 1, a);
}

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x004011f0 */
int vfs_ReadDwordTL(void* a, void* x)
{
	return vfs_ReadData(x, 4, 1, a);
}
#endif

/* ADDRESS: GOLD 0x004011f0 */
/* ADDRESS: GOLDTL 0x00401210 */
/* ADDRESS: GOLDDETL 0x004011f0 */
/* ADDRESS: GOLDDE 0x004011f0 */
void vfs_WriteByte(int a, int b)
{
	vfs_fwrite(&b, 1, 1, (char*) a);
}

/* ADDRESS: GOLDDETL 0x00401210 */
/* ADDRESS: GOLD 0x00401210 */
/* ADDRESS: GOLDTL 0x00401230 */
/* ADDRESS: GOLDDE 0x00401210 */
void vfs_WriteCString(int stream, char* text)
{
	vfs_fwrite(text, strlen(text) + 1, 1, (char*) stream);
}

#if defined(REBREW_GOLDDE)
/* The German link places this writer before the vector readers. */
/* ADDRESS: GOLDDE 0x00401240 */
void vfs_WriteInt(int a, int b)
{
	vfs_fwrite(&b, 4, 1, (char*) a);
}
#endif

/* ADDRESS: GOLDTL 0x00401260 */
void vfs_WriteInt32(int a, int b)
{
	vfs_fwrite(&b, 4, 1, (char*) a);
}

/* ADDRESS: GOLDDETL 0x00401240 */
/* ADDRESS: GOLD 0x00401240 */
/* ADDRESS: GOLDTL 0x00401280 */
/* ADDRESS: GOLDDE 0x00401260 */
void vfs_ReadVec3(void* stream, void* dst)
{
	vfs_ReadDword(stream, dst);
	vfs_ReadDword(stream, (char*) dst + 4);
	vfs_ReadDword(stream, (char*) dst + 8);
}

/* ADDRESS: GOLDDETL 0x00401270 */
/* ADDRESS: GOLD 0x00401270 */
/* ADDRESS: GOLDTL 0x004012b0 */
/* ADDRESS: GOLDDE 0x00401290 */
void ReadVfsFourDwords(void* stream, void* dst)
{
	vfs_ReadDword(stream, dst);
	vfs_ReadDword(stream, (char*) dst + 4);
	vfs_ReadDword(stream, (char*) dst + 8);
	vfs_ReadDword(stream, (char*) dst + 0xc);
}

/* ADDRESS: GOLD 0x4012b0 */
/* ADDRESS: GOLDDETL 0x004012b0 */
/* ADDRESS: GOLDTL 0x004012f0 */
/* ADDRESS: GOLDDE 0x004012d0 */
void vfs_WriteVec3(int a1, int* values)
{
	vfs_WriteInt32(a1, values[0]);
	vfs_WriteInt32(a1, values[1]);
	vfs_WriteInt32(a1, values[2]);
}

/* ADDRESS: GOLDDETL 0x004012e0 */
/* ADDRESS: GOLD 0x004012e0 */
/* ADDRESS: GOLDTL 0x00401320 */
/* ADDRESS: GOLDDE 0x00401300 */
void vfs_WriteVec4(int stream, int* values)
{
	stream_write(stream, values[0]);
	stream_write(stream, values[1]);
	stream_write(stream, values[2]);
	stream_write(stream, values[3]);
}

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLD 0x00401320 */
/* ADDRESS: GOLDDETL 0x00401320 */
/* ADDRESS: GOLDTL 0x00401360 */
void vfs_WriteInt(int a, int b)
{
	vfs_fwrite(&b, 4, 1, (char*) a);
}
#endif

/* ADDRESS: GOLDDETL 0x00401340 */
/* ADDRESS: GOLD 0x00401340 */
/* ADDRESS: GOLDTL 0x00401430 */
/* ADDRESS: GOLDDE 0x00401340 */
int vfs_WriteArray(int stream, int size, int count, int buffer)
{
	vfs_WriteInt(stream, count);
	vfs_WriteInt(stream, size);
	return vfs_fwrite((void*) buffer, size, count, (char*) stream);
}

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
