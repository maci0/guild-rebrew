#include <string.h>

void* d3_AllocTextureSlot(int c, int* out);
void* m_alloc(int, int);

extern void d3_AcquireCachedSurface();
extern int d3_AllocateTexturePalette();
extern int d3_TextureCount;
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
	unsigned char b;
	unsigned char c;
	unsigned char d;
	unsigned char f;
	int g;
	unsigned char e;
	int bpp;
	char buf[256];

	p = (int*) d3_AllocTextureSlot(colorKey, (int*) &outIdx);
	outIdx = (char*) p;
	if (p == 0) {
		return 0;
	}
	{
		{
			char* dst;
			dst = (char*) ((void*) outIdx);
#ifdef NOASM
			{
				char* fill_dst_ = (char*) dst;
				int fill_len_ = 4;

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
				mov edi, dst         ; edi = destination
				mov ebx, 4           ; ebx = byte count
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
		p[0x1e] = texSize;
		p[0x1d] = texSize;
		p[0x13] = (texSize * texSize - 1) | (texSize - 1);
		p[0x1b] = colorKey;
		d = ((unsigned char*) p)[0x6a];
		c = ((unsigned char*) p)[0x68] & 0xfc;
		p[0x11] = 0;
		d = (d ^ frameDelay) & 0x1f;
		p[0x18] = 0;
		d ^= ((unsigned char*) p)[0x6a];
		b = c ^ (flagBit0 & 1);
		p[0x19] = 0;
		p[0x17] = 0;
		p[0x16] = 0;
		p[0x15] = 0;
		((unsigned char*) p)[0x6a] = d;
		((unsigned char*) p)[0x68] = b;
		g = (mipFlag != 0 && *(int*) 0xfe79c4 == 0) ? 0 : 1;
		f = (unsigned char) ((g << 2) ^ c);
		f &= 4;
		f ^= c;
		e = (unsigned char) (((noMipmaps == 0) << 3) ^ f);
		e &= 8;
		e ^= f;
		((unsigned char*) p)[0x68] = e;
		bpp = (e & 4) ? *(int*) 0xfe79e8 : *(int*) 0xfe79c0;
		bpp &= 0xff;
		p[0x10] = 1;
		((char*) p)[0x7c] = (char) bpp;
		((char*) p)[0x7d] = (char) bpp;
		p[0x1c] = 0;
		p[0x14] = -1;
		b = *(unsigned char*) 0x633450;
		(d3_TextureCount)++;
		if (b != 0) {
			((void (*)(int*, unsigned int, unsigned int)) d3_AcquireCachedSurface)(p, fmtMode, palPtr);
			return (int) p;
		}
		p[0x12] = ((int (*)(unsigned int, unsigned int, char*)) d3_AllocateTexturePalette)(palPtr, fmtMode, buf);
		p[0x11] = (int) m_alloc(p[0x1d] * p[0x1d], 0x5fd168);
		return (int) p;
	}
	return 0;
}
