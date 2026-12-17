#include "Develop/Units/d3/d3_texture_tl.h"

/* ADDRESS: GOLDTL 0x0045cab0 */
/* ADDRESS: GOLDDETL 0x00451a60 */
void d3_PackTextureFlags(unsigned char* texture_bytes, unsigned char* packed_flags, unsigned char* packed_control)
{
	D3_TEXTURE_TL* texture = (D3_TEXTURE_TL*) texture_bytes;

	if (texture != 0 && packed_flags != 0 && packed_control != 0) {
		*packed_flags =
			(((texture->animation_rate_flags & 0xf) | ((unsigned char) texture->texture_flags & 0x10)) << 2) |
			(((unsigned char) texture->texture_flags >> 2) & 2) | ((unsigned char) texture->texture_flags & 1);
		*packed_control = (texture->frame_delay_control & 0x1f) | (texture->high_control_bits << 4);
	}
}
