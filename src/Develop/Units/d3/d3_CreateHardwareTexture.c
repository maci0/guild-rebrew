#include "Develop/Units/d3/d3_texture_formats.h"

#include <string.h>
extern unsigned char g_633450;

void* d3_AllocTextureSlot(int c, int* out);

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

/* Operands of the block fill. Inferred: one object holds both, which places
 * them at [ebp-8] and [ebp-4]. */
/* SIZE 0x08 */
typedef struct {
	char* dst;
	int len;
} FILL_RANGE;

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
	int* p;
	FILL_RANGE fill;

	/* The slot index lands in fill.dst and is overwritten unread. */
	p = (int*) d3_AllocTextureSlot(colorKey, (int*) &fill.dst);
	fill.dst = (char*) p;
	if (p != 0 && g_633450 != 0) {
		fill.len = 4;
#ifdef NOASM
		{
			char* fill_dst_ = fill.dst;
			int fill_len_ = fill.len;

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
			mov edi, fill.dst    ; edi = destination
			mov ebx, fill.len    ; ebx = byte count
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
		strncpy((char*) p, name, 0x3f);
		p[0x1d] = texSize;
		p[0x1e] = texSize;
		p[0x11] = 0;
		p[0x13] = (texSize * texSize - 1) | (texSize - 1);
		p[0x1b] = colorKey;
		p[0x18] = 0;
		p[0x19] = 0;
		p[0x17] = 0;
		p[0x16] = 0;
		SLOT_FLAGS(p)->locked = flagBit0;
		p[0x15] = 0;
		SLOT_FLAGS(p)->pad01 = 0;
		SLOT_FLAGS(p)->frame_delay = frameDelay;
		SLOT_FLAGS(p)->alternate_format = 1;
		SLOT_FLAGS(p)->mipmapped = noMipmaps == 0;
		p[0x10] = 1;
		p[0x1c] = 0;
		p[0x14] = -1;
		((char*) p)[0x7c] = d3d_UsedTexFormat.alpha_bits;
		d3_TextureCount++;
		return p;
	}
	return 0;
}
