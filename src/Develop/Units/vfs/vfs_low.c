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

extern unsigned int vfs_Crc32Table[];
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

#if !defined(REBREW_GOLD)
#pragma optimize("y", off)
#endif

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
	char* rowA;
	char* rowB;
	int bpr;
	unsigned char bpp24;
	unsigned char noflip;
	unsigned char flip;
	unsigned char needpal;
	int f1;
	int i;
	int row;
	int col;
	int n;
	unsigned char c0;
	unsigned char c1;
	unsigned char c2;

	pal2 = 0;
	pixels = 0;
	f = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (f == 0) {
		goto bad_ret;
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
	bpp24 = 0;
	noflip = 0;
	flip = 0;
	needpal = 0;
	if (bih.biPlanes == 1) {
		if (bih.biBitCount == 0x18 && bih.biCompression == 0) {
			bpp24 = 1;
		}
		else {
			bpp24 = 0;
			if ((bih.biCompression != 1 && bih.biCompression != 0) || bih.biBitCount != 8) {
				CloseVfsStream(f);
			bad_ret:
				return 0;
			}
			if (bih.biClrUsed == 0) {
				bih.biClrUsed = 0x100;
			}
		}
		noflip = (flags & 8) == 8;
	}
	bpr = bih.biWidth;
	if (bpp24) {
		bpr *= 3;
	}
	f1 = flags & 1;
	if (f1 == 1) {
		flip = 1;
	}
	if ((flags & 2) == 2) {
		needpal = 1;
		if (bpp24) {
			if (!flip) {
				flip = 1;
			}
			goto alloc_pixels;
		}
	}
	if (!flip) {
		goto have_pixels;
	}
alloc_pixels:
	if (bpp24 == noflip && buf != 0) {
		pixels = buf;
		goto have_pixels;
	}
	pixels = m_alloc(abs(bih.biHeight) * bpr, "!bmp:LoadBMPBuffer");
	if (bpp24) {
		goto have_pixels;
	}
have_pixels:
	if (needpal == 0 || bpp24 != 0) {
		goto read_pixels;
	}
	pal2 = (noflip != 0 || palbuf == 0) ? (char*) m_alloc(0x300, "!bmp:tLoadBMPPal") : palbuf;
	tmp = m_alloc(0x400, "!bmp:tLoadBMP4bPal");
	vfs_fseek(f, 0x36, 0);
	vfs_ReadData(tmp, 4, bih.biClrUsed, f);
	for (i = 0; i < (int) bih.biClrUsed; i++) {
		pal2[i * 3 + 0] = tmp[i * 4 + 2];
		pal2[i * 3 + 1] = tmp[i * 4 + 1];
		pal2[i * 3 + 2] = tmp[i * 4 + 0];
	}
	m_FreeTracked(tmp);
read_pixels:
	if (!flip) {
		goto close_stream;
	}
	if (!bpp24) {
		vfs_fseek(f, bih.biClrUsed * 4 + 0x36, 0);
	}
	else {
		vfs_fseek(f, 0x36, 0);
	}
	if (bih.biCompression == 1) {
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
					row = abs(bih.biHeight);
					col = 0;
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
				char* fill_dst;
				int fill;
				int fill_len;

				fill = pair[1];
				fill_len = pair[0];
				fill_dst = pixels + row * bih.biWidth + col;
#ifdef NOASM
				{
					char* fill_dst_ = (char*) (fill_dst);
					int fill_len_ = (int) (fill_len);

					while (fill_len_-- > 0) {
						*fill_dst_++ = (char) (fill);
					}
				}
#else
				/* Block fill: zero (or, for the value variant, fill with the low byte
				 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
				 * dwords, then the tail. Inputs: edi destination, ebx byte count.
				 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
				 * it sees used. Asm because the original likely used an inline asm
				 * fill macro, and no MSVC 6 memset spelling emits this sequence
				 * (docs/handwritten-asm.md). */
				/* clang-format off */
				__asm {
					mov edi, fill_dst     ; edi = destination
					mov eax, fill         ; eax = fill value
					mov ebx, fill_len     ; ebx = byte count
					mov ah, al            ; replicate the fill byte into ah
					shl eax, 0x10         ; move the two fill bytes to the high word
					mov ecx, eax          ; copy them
					shr ecx, 0x10         ; back down to the low word
					add eax, ecx          ; eax = fill byte in all four bytes
					lea ecx, [edi+edi*2]  ; ecx = 3 * destination
					and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx          ; bytes left after the head
					jle short RleFillTail ; too short for the aligned path: do it all bytewise
					rep stosb             ; fill one byte at a time
					mov ecx, ebx          ; ecx = bytes after the head
					and ebx, 3            ; ebx = tail bytes
					shr ecx, 2            ; ecx = whole dwords
					rep stosd             ; fill four bytes at a time
				RleFillTail:
					add ecx, ebx          ; ecx = remaining bytes
					rep stosb             ; fill one byte at a time
				}
				/* clang-format on */
#endif
				col += pair[0];
			}
		}
	}
	else {
		vfs_ReadData(pixels, bpr, abs(bih.biHeight), f);
	}
	if (bpp24) {
		for (i = 0; i < abs(bih.biHeight) * bih.biWidth; i++) {
			c0 = pixels[i * 3];
			pixels[i * 3] = pixels[i * 3 + 2];
			pixels[i * 3 + 2] = c0;
		}
	}
	if (bih.biHeight > 0) {
		tmp = m_alloc(bpr, "!bmp:tGetBMPFlip");
		rowA = pixels;
		n = abs(bih.biHeight) / 2;
		rowB = pixels + (abs(bih.biHeight) - 1) * bpr;
		while (n > 0) {
#if defined(REBREW_GOLD)
			{
				int n2;
				char* src;
				char* dst;
				n2 = (int) bpr;
				src = (char*) rowA;
				dst = (char*) tmp;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n2;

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
					mov ebx, n2          ; ebx = byte count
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
			{
				int n2;
				char* src;
				char* dst;
				n2 = (int) bpr;
				src = (char*) rowB;
				dst = (char*) rowA;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n2;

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
					mov ebx, n2          ; ebx = byte count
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
			{
				int n2;
				char* src;
				char* dst;
				n2 = (int) bpr;
				src = (char*) tmp;
				dst = (char*) rowB;
#ifdef NOASM
				{
					char* copy_dst_ = (char*) dst;
					const char* copy_src_ = (const char*) src;
					int copy_len_ = (int) n2;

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
					mov ebx, n2          ; ebx = byte count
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
#else
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (tmp);
				const char* copy_src_ = (const char*) (rowA);
				int copy_len_ = (int) (bpr);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
             * 4-byte destination boundary, then dwords, then the tail. Inputs:
             * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
             * esi and edi; the compiler saves the ebx, esi and edi it sees
             * used. Asm because the original likely used an inline asm copy
             * macro, and no MSVC 6 memcpy spelling emits this sequence
             * (docs/handwritten-asm.md). */
			/* clang-format off */
            __asm {
                mov edi, tmp         ; edi = destination
                mov esi, rowA        ; esi = source
                mov ebx, bpr         ; ebx = byte count
                lea ecx, [edi+edi*2] ; ecx = 3 * destination
                and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx         ; bytes left after the head
                jle short CopyRow1   ; too short for the aligned path: do it all bytewise
                rep movsb            ; copy one byte at a time
                mov ecx, ebx         ; ecx = bytes after the head
                and ebx, 3           ; ebx = tail bytes
                shr ecx, 2           ; ecx = whole dwords
                rep movsd            ; copy four bytes at a time
            CopyRow1:
                add ecx, ebx         ; ecx = remaining bytes
                rep movsb            ; copy one byte at a time
            }
			/* clang-format on */
#endif
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (rowA);
				const char* copy_src_ = (const char*) (rowB);
				int copy_len_ = (int) (bpr);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
             * 4-byte destination boundary, then dwords, then the tail. Inputs:
             * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
             * esi and edi; the compiler saves the ebx, esi and edi it sees
             * used. Asm because the original likely used an inline asm copy
             * macro, and no MSVC 6 memcpy spelling emits this sequence
             * (docs/handwritten-asm.md). */
			/* clang-format off */
            __asm {
                mov edi, rowA        ; edi = destination
                mov esi, rowB        ; esi = source
                mov ebx, bpr         ; ebx = byte count
                lea ecx, [edi+edi*2] ; ecx = 3 * destination
                and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx         ; bytes left after the head
                jle short CopyRow2   ; too short for the aligned path: do it all bytewise
                rep movsb            ; copy one byte at a time
                mov ecx, ebx         ; ecx = bytes after the head
                and ebx, 3           ; ebx = tail bytes
                shr ecx, 2           ; ecx = whole dwords
                rep movsd            ; copy four bytes at a time
            CopyRow2:
                add ecx, ebx         ; ecx = remaining bytes
                rep movsb            ; copy one byte at a time
            }
			/* clang-format on */
#endif
#ifdef NOASM
			{
				char* copy_dst_ = (char*) (rowB);
				const char* copy_src_ = (const char*) (tmp);
				int copy_len_ = (int) (bpr);

				while (copy_len_-- > 0) {
					*copy_dst_++ = *copy_src_++;
				}
			}
#else
			/* Block copy: copy ebx bytes from esi to edi: bytewise up to a
             * 4-byte destination boundary, then dwords, then the tail. Inputs:
             * edi destination, esi source, ebx byte count. Clobbers ebx, ecx,
             * esi and edi; the compiler saves the ebx, esi and edi it sees
             * used. Asm because the original likely used an inline asm copy
             * macro, and no MSVC 6 memcpy spelling emits this sequence
             * (docs/handwritten-asm.md). */
			/* clang-format off */
            __asm {
                mov edi, rowB        ; edi = destination
                mov esi, tmp         ; esi = source
                mov ebx, bpr         ; ebx = byte count
                lea ecx, [edi+edi*2] ; ecx = 3 * destination
                and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
                sub ebx, ecx         ; bytes left after the head
                jle short CopyRow3   ; too short for the aligned path: do it all bytewise
                rep movsb            ; copy one byte at a time
                mov ecx, ebx         ; ecx = bytes after the head
                and ebx, 3           ; ebx = tail bytes
                shr ecx, 2           ; ecx = whole dwords
                rep movsd            ; copy four bytes at a time
            CopyRow3:
                add ecx, ebx         ; ecx = remaining bytes
                rep movsb            ; copy one byte at a time
            }
			/* clang-format on */
#endif
#endif
			rowA += bpr;
			rowB -= bpr;
			n--;
		}
		m_FreeTracked(tmp);
	}
close_stream:
	CloseVfsStream(f);
	if (bpp24 == noflip) {
		goto release;
	}
	if (f1 == 0) {
		goto release;
	}
	if (noflip) {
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
release:
	if (pixels != buf) {
		m_FreeTracked(pixels);
	}
	if (pal2 != 0 && (noflip != 0 || palbuf == 0)) {
		m_FreeTracked(pal2);
	}
	if ((flags & 0x10) == 0x10 && buf != 0) {
		n = abs(bih.biHeight) * bih.biWidth;
		rowB = buf + n * 3 - 3;
		rowA = buf + n * 4 - 4;
		if ((flags & 0x20) == 0x20) {
			while (n > 0) {
				c0 = rowB[0];
				c1 = rowB[1];
				c2 = rowB[2];
				rowA[0] = c2;
				rowA[1] = c1;
				rowA[2] = c0;
				rowA[3] = 0;
				rowB -= 3;
				rowA -= 4;
				n--;
			}
		}
		else {
			while (n > 0) {
				c0 = rowB[0];
				c1 = rowB[1];
				c2 = rowB[2];
				rowA[0] = c0;
				rowA[1] = c1;
				rowA[2] = c2;
				rowA[3] = 0;
				rowB -= 3;
				rowA -= 4;
				n--;
			}
		}
		goto fail_1;
	}
	goto fail_1;
fail_1:
	return 1;
}
