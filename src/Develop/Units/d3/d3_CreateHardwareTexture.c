#include "Develop/Units/d3/d3_texture_formats.h"

#include <string.h>
extern unsigned char g_633450;

void* d3_AllocTextureSlot(int c, int* out);

extern int d3_TextureCount;

/* ADDRESS: GOLDDE 0x004613b0 */
int* d3_CreateHardwareTexture(
	char* name,
	int texSize,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
)
{
	unsigned char bl;
	int outIdx;
	int* p;
	unsigned char dl;
	unsigned char al;

	p = d3_AllocTextureSlot(colorKey, &outIdx);
	outIdx = (int) p;
	if (p != 0 && g_633450 != 0) {
		{
			char* dst;
			dst = (char*) outIdx;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) dst;
				int fill_len_ = (int) 4;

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
		bl = ((unsigned char*) p)[0x6a];
		strncpy((char*) p, name, 0x3f);
		p[0x1d] = texSize;
		p[0x1b] = colorKey;
		p[0x13] = texSize * texSize - 1 | (texSize - 1);
		p[0x1e] = texSize;
		dl = bl;
		bl = bl ^ frameDelay;
		al = ((unsigned char*) p)[0x68];
		al = al & 0xfc;
		p[0x11] = 0;
		bl = bl & 0x1f;
		p[0x18] = 0;
		bl = bl ^ dl;
		dl = flagBit0;
		dl = dl & 1;
		p[0x19] = 0;
		al = al ^ dl;
		dl = noMipmaps;
		al = al | 4;
		dl = (dl == 0);
		dl = dl << 3;
		dl = dl ^ al;
		p[0x17] = 0;
		dl = dl & 8;
		dl = dl ^ al;
		p[0x15] = 0;
		((unsigned char*) p)[0x6a] = bl;
		((unsigned char*) p)[0x68] = dl;
		p[0x10] = 1;
		p[0x1c] = 0;
		p[0x14] = -1;
		p[0x16] = 0;
		((char*) p)[0x7c] = *(unsigned char*) &d3d_UsedTexFormat.alpha_bits;
		d3_TextureCount = d3_TextureCount + 1;
		return p;
	}
	return 0;
}
