/* clang-format off */
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/m_alloc/m_alloc.h"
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

#if !defined(REBREW_GOLDDETL)
void vfs_WriteInt(int, int);
#endif
void vfs_WriteByte(int, int);
void vfs_fseek(void* f, int off, int whence);
int d3_QuantizeImageOctree(void* dst, void* src, int w, int h, int mode, int pitch, void* fmt);

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
extern int vfs_ReadDwordTL(void* stream, void* dst);
#endif

#if !defined(REBREW_GOLDDE)
void vfs_WriteInt(int a, int b);
#endif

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

#if defined(REBREW_GOLDDE)
/* The German link places this writer before the vector readers. */
/* ADDRESS: GOLDDE 0x00401240 */
void vfs_WriteInt(int a, int b)
{
	vfs_fwrite(&b, 4, 1, (char*) a);
}

#endif

#if !defined(REBREW_GOLDDE)
/* ADDRESS: GOLD 0x00401320 */
/* ADDRESS: GOLDDETL 0x00401320 */
/* ADDRESS: GOLDTL 0x00401360 */
void vfs_WriteInt(int a, int b)
{
	vfs_fwrite(&b, 4, 1, (char*) a);
}

#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void bio_wr_buffer(int stream, int size, int buf)
{
	vfs_WriteInt(stream, size);
	vfs_fwrite(buf, size, 1, stream);
}

/* ADDRESS: GOLDTL 0x004013b0 */
int bio_rd_buffer(void* inputStream, int* outBuffer, void* allocationTag)
{
	void* p;
	void* stream;
	int size;

	stream = inputStream;
	vfs_ReadDwordTL(stream, &size);
	p = m_alloc(size, allocationTag);
	*outBuffer = (int) p;
	vfs_ReadData(p, size, 1, stream);
	return size;
}

/* ADDRESS: GOLDTL 0x004013f0 */
int bio_rd_block_quick(void* inputStream, int* outBuffer)
{
	void* buf;
	void* stream;
	int size;

	stream = inputStream;
	vfs_ReadDwordTL(stream, &size);
	buf = m_alloc(size, "bio:bio_rd_block_quick");
	*outBuffer = (int) buf;
	vfs_ReadData(buf, size, 1, stream);
	return size;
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

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDTL 0x00401470 */
int bio_rd_array_debug(void* stream, int expected_count, void** array_out, const char* tag)
{
	int element_size;
	int stored_count;

	vfs_ReadDwordTL(stream, &element_size);
	vfs_ReadDwordTL(stream, &stored_count);
	if (stored_count != expected_count) {
		vfs_fseek(stream, stored_count * element_size, 1);
		*array_out = 0;
		ReportMessage("bio_rd_array_debug: Tried to load invalid array-sizes...");
		return 0;
	}
	*array_out = m_alloc(element_size * expected_count, tag);
	vfs_ReadData(*array_out, expected_count, element_size, stream);
	return element_size;
}

#endif

#if defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define vfs_fseek ((int (*)(char*, int, int)) vfs_fseek)
#endif
#if defined(REBREW_GOLD)
#define vfs_ReadData ((int (*)(void*, int, int, void*)) vfs_ReadData)
#endif
#if !defined(REBREW_GOLD)
#define vfs_fseek ((int (*)(char*, int, int)) vfs_fseek)
#endif
/* ADDRESS: GOLD 0x00401380 */
/* ADDRESS: GOLDDE 0x00401380 */
int bio_rd_array_quick(void* f, int count, void** out)
{
	void* stream;
	int n;

	stream = f;
	vfs_ReadDword(stream, &f);
	vfs_ReadDword(stream, &n);
	if (n != count) {
		vfs_fseek(stream, n * *(int*) &f, 1);
		*out = 0;
		ReportMessage("bio_rd_array_quick: Tried to load invalid array-sizes...");
		return 0;
	}
	*out = m_alloc(*(int*) &f * count, "bio:bio_rd_array_quick");
	vfs_ReadData(*out, count, *(int*) &f, stream);
	return *(int*) &f;
}
#if !defined(REBREW_GOLD)
#undef vfs_fseek
#endif
#if defined(REBREW_GOLD)
#undef vfs_ReadData
#endif
#if defined(REBREW_GOLD)
#undef vfs_fseek
#endif

#endif

#if !defined(REBREW_GOLD)
#if defined(REBREW_GOLD)
#define vfs_fseek ((int (*)(char*, int, int)) vfs_fseek)
#endif
#if defined(REBREW_GOLD)
#define vfs_ReadData ((int (*)(void*, int, int, void*)) vfs_ReadData)
#endif
#if !defined(REBREW_GOLD)
#define vfs_fseek ((int (*)(char*, int, int)) vfs_fseek)
#endif
/* ADDRESS: GOLDTL 0x00401500 */
/* ADDRESS: GOLDDETL 0x00401380 */
int bio_rd_array_quick(void* f, int count, void** out)
{
	int size;
	int n;

	vfs_ReadDwordTL(f, &size);
	vfs_ReadDwordTL(f, &n);
	if (n != count) {
		vfs_fseek(f, n * size, 1);
		*out = 0;
		ReportMessage("bio_rd_array_quick: Tried to load invalid array-sizes...");
		return 0;
	}
	*out = m_alloc(size * count, "bio:bio_rd_array_quick");
	vfs_ReadData(*out, count, size, f);
	return size;
}
#if !defined(REBREW_GOLD)
#undef vfs_fseek
#endif
#if defined(REBREW_GOLD)
#undef vfs_ReadData
#endif
#if defined(REBREW_GOLD)
#undef vfs_fseek
#endif

#endif
