#include "Develop/Units/d3/d3_texture_tl.h"

#include <string.h>

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_TextureScrollUOffsets[32];
extern int d3_NextTextureId;
extern int d3_TextureScrollLastTick;
extern int d3_TextureReloadResetState;

void d3_ReleaseTexture(char* p);

/* ADDRESS: GOLDTL 0x0045c110 */
void d3_ShutdownTextures(void)
{
	unsigned int texture_index;
	unsigned int fill_size;
	D3_TEXTURE_TL* slot;

	slot = (D3_TEXTURE_TL*) d3_TextureBank;
	for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++, slot++) {
		while (slot->reference_count > 0) {
			d3_ReleaseTexture((char*) slot);
		}
	}
	fill_size = d3_TextureBankCount * sizeof(*slot);
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (d3_TextureBank);
		int fill_len_ = (int) (fill_size);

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
		mov edi, d3_TextureBank ; edi = destination
		mov ebx, fill_size      ; ebx = byte count
		xor eax, eax            ; fill value 0
		lea ecx, [edi+edi*2]    ; ecx = 3 * destination
		and ecx, 3              ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx            ; bytes left after the head
		jle short Lfill         ; too short for the aligned path: do it all bytewise
		rep stosb               ; fill one byte at a time
		mov ecx, ebx            ; ecx = bytes after the head
		and ebx, 3              ; ebx = tail bytes
		shr ecx, 2              ; ecx = whole dwords
		rep stosd               ; fill four bytes at a time
	Lfill:
		add ecx, ebx            ; ecx = remaining bytes
		rep stosb               ; fill one byte at a time
	}
	/* clang-format on */
#endif
	d3_TextureCount = 0;
	/* The scroll offsets hold floats (d3_UpdateTextureScrollOffsets);
	 * d3_object.h still types them int. */
	((float*) d3_TextureScrollUOffsets)[3] = 0.0f;
	((float*) d3_TextureScrollUOffsets)[2] = 0.0f;
	((float*) d3_TextureScrollUOffsets)[1] = 0.0f;
	((float*) d3_TextureScrollUOffsets)[0] = 0.0f;
	d3_NextTextureId = 0;
	d3_TextureScrollLastTick = gm_GameTicks;
	d3_TextureReloadResetState = 0;
}
