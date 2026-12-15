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
	__asm {
		mov edi, d3_TextureBank
		mov ebx, fill_size
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short Lfill
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	Lfill:
		add ecx, ebx
		rep stosb
	}
	d3_TextureCount = 0;
	d3_TextureScrollUOffsets[3] = 0;
	d3_TextureScrollUOffsets[2] = 0;
	d3_TextureScrollUOffsets[1] = 0;
	d3_TextureScrollUOffsets[0] = 0;
	d3_NextTextureId = 0;
	d3_TextureScrollLastTick = gm_GameTicks;
	d3_TextureReloadResetState = 0;
}
