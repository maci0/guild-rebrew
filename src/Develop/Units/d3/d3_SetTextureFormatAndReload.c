#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_tl.h"
extern char* d3_TextureBank;


/* ADDRESS: GOLDTL 0x0045d090 */
/* ADDRESS: GOLDDE 0x00452040 */
char __cdecl d3_SetTextureFormatAndReload(char* a, int v)
{
	if (a != 0) {
		if ((a[0x54] & 2) != 0) {
			a = d3_TextureBank + ((D3_TEXTURE_TL*) a)->f_44 * 0x70;
		}
		if (((D3_TEXTURE_TL*) a)->f_60 != v) {
			((D3_TEXTURE_TL*) a)->f_60 = v;
			return d3_ReloadTexture(a);
		}
	}
	return 0;
}
