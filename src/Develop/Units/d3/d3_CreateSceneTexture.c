#include <string.h>
extern int d3d_UsedTexFormat[20];
extern unsigned char g_633450;

void* d3_AllocTextureSlot(int c, int* out);
void* m_alloc(int, int);

extern void d3_AcquireCachedSurface();
extern int d3_AllocateTexturePalette();
extern int d3_TextureCount;
/* SIZE 0x04 */
typedef struct {
	unsigned char locked : 1;
	unsigned char pad01 : 1;
	unsigned char alternate_format : 1;
	unsigned char mipmapped : 1;
	unsigned char pad04 : 4;
	unsigned char pad10;
	unsigned char frame_delay : 5;
	unsigned char pad25 : 3;
	unsigned char pad30;
} TEXTURE_FLAGS;

/* Flag bits of a texture slot, at 0x68. */
#define SLOT_FLAGS(slot) ((TEXTURE_FLAGS*) &(slot)[0x1a])

/* ADDRESS: GOLDDE 0x00461230 */
int d3_CreateSceneTexture(
	char* name,
	int texSize,
	char mipFlag,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	unsigned int fmtMode,
	unsigned int palPtr,
	char noMipmaps
)
{
	int* p;
	volatile char* outIdx;
	int bpp;
	char buf[256];

	p = (int*) d3_AllocTextureSlot(colorKey, (int*) &outIdx);
	outIdx = (char*) p;
	if (p == 0) {
		return 0;
	}
	{
		{
			int len = 4;

#ifdef NOASM
			{
				char* fill_dst_ = outIdx;
				int fill_len_ = len;

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero ebx bytes at edi: bytewise up to a 4-byte boundary,
			 * then dwords, then the tail. Inputs: edi destination, ebx byte count.
			 * Clobbers eax, ebx, ecx and edi. Asm because the original likely used an
			 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, outIdx      ; edi = destination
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
		strncpy((char*) p, name, 0x3f);
		p[0x1d] = texSize;
		p[0x1e] = texSize;
		p[0x11] = 0;
		p[0x13] = (texSize * texSize - 1) | (texSize - 1);
		p[0x18] = 0;
		p[0x1b] = colorKey;
		p[0x19] = 0;
		p[0x17] = 0;
		p[0x16] = 0;
		p[0x15] = 0;
		SLOT_FLAGS(p)->locked = flagBit0;
		SLOT_FLAGS(p)->frame_delay = frameDelay;
		SLOT_FLAGS(p)->pad01 = 0;
		SLOT_FLAGS(p)->alternate_format = (mipFlag != 0 && *(int*) ((int) &d3d_UsedTexFormat + 0x4) == 0) ? 0 : 1;
		SLOT_FLAGS(p)->mipmapped = noMipmaps == 0;
		bpp = SLOT_FLAGS(p)->alternate_format ? *(int*) ((int) &d3d_UsedTexFormat + 0x28)
											  : *(int*) ((int) &d3d_UsedTexFormat);
		bpp &= 0xff;
		p[0x10] = 1;
		((char*) p)[0x7c] = (char) bpp;
		((char*) p)[0x7d] = (char) bpp;
		p[0x1c] = 0;
		p[0x14] = -1;
		(d3_TextureCount)++;
		if (g_633450 != 0) {
			((void (*)(int*, unsigned int, unsigned int)) d3_AcquireCachedSurface)(p, fmtMode, palPtr);
			return (int) p;
		}
		p[0x12] = ((int (*)(unsigned int, unsigned int, char*)) d3_AllocateTexturePalette)(palPtr, fmtMode, buf);
		p[0x11] = (int) m_alloc(p[0x1d] * p[0x1d], ((int) "d3_ts:LoadTextureSoft(data)"));
		return (int) p;
	}
	return 0;
}
