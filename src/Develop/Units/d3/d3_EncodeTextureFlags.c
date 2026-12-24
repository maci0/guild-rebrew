#include "Develop/Units/d3/d3_object.h"
extern char* d3_TextureBank;
/* ADDRESS: GOLD 0x00460a90 */
/* ADDRESS: GOLDDE 0x00460aa0 */
void d3_EncodeTextureFlags(unsigned char* texture, unsigned char* encoded_flags, unsigned char* encoded_control)
{
	unsigned char texture_flags;
	unsigned char packed_flags;

	if (texture != 0 && encoded_flags != 0 && encoded_control != 0) {
		texture_flags = texture[0x68];
		packed_flags = (texture[0x72] & 0x0f);
		packed_flags = (packed_flags + packed_flags);
		packed_flags = (packed_flags | (texture_flags & 0x20));
		packed_flags = (packed_flags + packed_flags);
		packed_flags = (packed_flags | ((texture_flags >> 3) & 2));
		packed_flags = (packed_flags | (texture_flags & 1));
		*encoded_flags = packed_flags;
		*encoded_control = ((texture[0x6a] & 0x1f) | (unsigned char) (texture[0x69] << 4));
	}
}
