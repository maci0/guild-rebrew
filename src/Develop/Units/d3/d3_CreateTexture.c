#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_tl.h"
#pragma optimize("y", off)

#include <string.h>

void* d3_AllocTextureSlot(int c, int* out);
char* strncpy(char* d, const char* s, unsigned int n);

/* ADDRESS: GOLDTL 0x0045d0d0 */
/* ADDRESS: GOLDDETL 0x00452080 */
int* d3_CreateTexture(
	char* name,
	int texSize,
	int format,
	int mipFlag,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
)
{
#if defined(REBREW_GOLDDETL)
#define CREATE_TEXTURE_COUNT (*(int*) 0xfe5a04)
#else
#define CREATE_TEXTURE_COUNT d3_TextureCount
#endif
	int* p;
	int n;
	unsigned char b;
	int g;

	p = d3_AllocTextureSlot(colorKey, &n);
	if (p == 0) {
		return 0;
	}
	n = 4;
	/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (p);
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
		mov edi, p           ; edi = destination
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
	strncpy((char*) p, name, 0x3f);
	((D3_TEXTURE_TL*) p)->width = texSize;
	((D3_TEXTURE_TL*) p)->source_width = texSize;
	p[0x11] = (texSize * texSize - 1) | (texSize - 1);
	p[0x13] = 0;
	((D3_TEXTURE_TL*) p)->style_key = colorKey;
	((D3_TEXTURE_TL*) p)->texture_handle.s32 = 0;
	g = ((unsigned char*) &colorKey)[1];
	((D3_TEXTURE_TL*) p)->repeated_color_byte = (g << 8 | g) << 8 | g;
	p[0x17] = 0;
	((D3_TEXTURE_TL*) p)->format = format;
	((D3_TEXTURE_TL*) p)->animation_group_id = -1;
	((D3_TEXTURE_TL*) p)->reference_count = 1;
	b = ((((unsigned char*) p)[0x54] & 0xfc) ^ (flagBit0 & 1));
	((D3_TEXTURE_TL*) p)->frame_delay_control =
		(((((D3_TEXTURE_TL*) p)->frame_delay_control ^ frameDelay) & 0x1f) ^ ((D3_TEXTURE_TL*) p)->frame_delay_control);
	((unsigned char*) p)[0x54] = (((((noMipmaps == 0) * 4) ^ b) & 4) ^ b);
	CREATE_TEXTURE_COUNT++;
	d3_CreateTextureSurface((char*) p, format, mipFlag);
	return p;
#undef CREATE_TEXTURE_COUNT
}
