/* clang-format off */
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

extern char vfs_ConfigLineBuffer[];
VFS_FILE* vfs_LookupPath(char*, VFS_DIR*, VFS_DIR**);
char* vfs_fgets(char* buf, int size, void* f);
int vfs_ReadData(char* buf, int size, int count, char* stream);
void vfs_WriteInt32(int, int);
void vfs_WriteInt(int, int);
void vfs_WriteByte(int, int);
void vfs_fseek(void* f, int off, int whence);
void* m_alloc(int size, const char* tag);
void m_FreeTracked(void* p);
int d3_QuantizeImageOctree(void* dst, void* src, int w, int h, int mode, int pitch, void* fmt);

const unsigned int vfs_Crc32Table[256] = {
	0,          0x77073096, 0xee0e612c, 0x990951ba, 0x76dc419,  0x706af48f, 0xe963a535, 0x9e6495a3, 0xedb8832,
	0x79dcb8a4, 0xe0d5e91e, 0x97d2d988, 0x9b64c2b,  0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
	0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7, 0x136c9856, 0x646ba8c0, 0xfd62f97a,
	0x8a65c9ec, 0x14015c4f, 0x63066cd9, 0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
	0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c, 0xdbbbc9d6, 0xacbcf940, 0x32d86ce3,
	0x45df5c75, 0xdcd60dcf, 0xabd13d59, 0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
	0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924, 0x2f6f7c87, 0x58684c11, 0xc1611dab,
	0xb6662d3d, 0x76dc4190, 0x1db7106,  0x98d220bc, 0xefd5102a, 0x71b18589, 0x6b6b51f,  0x9fbfe4a5, 0xe8b8d433,
	0x7807c9a2, 0xf00f934,  0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x86d3d2d,  0x91646c97, 0xe6635c01, 0x6b6b51f4,
	0x1c6c6162, 0x856530d8, 0xf262004e, 0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
	0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65, 0x4db26158, 0x3ab551ce, 0xa3bc0074,
	0xd4bb30e2, 0x4adfa541, 0x3dd895d7, 0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
	0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa, 0xbe0b1010, 0xc90c2086, 0x5768b525,
	0x206f85b3, 0xb966d409, 0xce61e49f, 0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
	0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x3b6e20c,  0x74b1d29a, 0xead54739, 0x9dd277af, 0x4db2615,
	0x73dc1683, 0xe3630b12, 0x94643b84, 0xd6d6a3e,  0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0xa00ae27,  0x7d079eb1,
	0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb, 0x196c3671, 0x6e6b06e7, 0xfed41b76,
	0x89d32be0, 0x10da7a5a, 0x67dd4acc, 0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
	0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b, 0xd80d2bda, 0xaf0a1b4c, 0x36034af6,
	0x41047a60, 0xdf60efc3, 0xa867df55, 0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
	0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28, 0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7,
	0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d, 0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x26d930a,  0x9c0906a9, 0xeb0e363f,
	0x72076785, 0x5005713,  0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0xcb61b38,  0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7,
	0xbdbdf21,  0x86d3d2d4, 0xf1d4e242, 0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
	0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69, 0x616bffd3, 0x166ccf45, 0xa00ae278,
	0xd70dd2ee, 0x4e048354, 0x3903b3c2, 0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
	0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9, 0xbdbdf21c, 0xcabac28a, 0x53b39330,
	0x24b4a3a6, 0xbad03605, 0xcdd70693, 0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
	0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d
};
char vfs_ConfigLineBuffer[256] = {0};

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
			strupr(p);
			return p;
		}
	}
	return 0;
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
