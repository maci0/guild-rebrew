#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_texture_tl.h"
typedef struct Bits8 {
	unsigned char b0 : 1;
	unsigned char b1 : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char b6 : 1;
	unsigned char b7 : 1;
} Bits8;
/* SIZE 0x1 */

extern char* d3_TextureBank;

/* ADDRESS: GOLDTL 0x00459d00 */
int d3_GetTextureMemorySize(char* a, int unused)
{
	int r;

	r = 0;
	if (a != 0 && !((Bits8*) (&((D3_TEXTURE_TL*) a)->texture_flags))->b6) {
		r = 0x70;
		if (((Bits8*) (&((D3_TEXTURE_TL*) a)->texture_flags))->b1) {
			((Bits8*) (&((D3_TEXTURE_TL*) a)->texture_flags))->b6 = 1;
			a = d3_TextureBank + ((D3_TEXTURE_TL*) a)->alias_texture_index * 0x70;
		}
		if (!((Bits8*) (&((D3_TEXTURE_TL*) a)->texture_flags))->b6) {
			((Bits8*) (&((D3_TEXTURE_TL*) a)->texture_flags))->b6 = 1;
		}
	}
	return r;
}
