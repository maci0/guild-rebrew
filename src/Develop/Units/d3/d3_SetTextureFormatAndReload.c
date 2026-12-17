#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_tl.h"
extern char* d3_TextureBank;

/* ADDRESS: GOLDTL 0x0045d090 */
/* ADDRESS: GOLDDETL 0x00452040 */
char d3_SetTextureFormatAndReload(char* a, int v)
{
	if (a != 0) {
		if ((((D3_TEXTURE_TL*) a)->texture_flags & 2) != 0) {
			a = d3_TextureBank + ((D3_TEXTURE_TL*) a)->alias_texture_index * 0x70;
		}
		if (((D3_TEXTURE_TL*) a)->format != v) {
			((D3_TEXTURE_TL*) a)->format = v;
			return d3_ReloadTexture(a);
		}
	}
	return 0;
}
