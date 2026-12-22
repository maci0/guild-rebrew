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

typedef struct D3_GOLD_FRAME_STYLE {
	unsigned char alpha;
	unsigned char color_byte;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_GOLD_FRAME_STYLE;

typedef struct D3_GOLD_TEXTURE_FRAME {
	char name[0x40];
	int reference_count;
	int pad44[3];
	int animation_group_id;
	char pad54[0x18];
	D3_GOLD_FRAME_STYLE style;
	char pad70;
	char animation_frame_index;
	char pad72[0xe];
} D3_GOLD_TEXTURE_FRAME;

/* ADDRESS: GOLDDE 0x00460b00 */
char* d3_FindTextureVariant(int texture_index, char frame_index)
{
	D3_GOLD_TEXTURE_FRAME* candidate;
	int animation_group_id;

	if (frame_index == 0) {
		return (char*) &((D3_GOLD_TEXTURE_FRAME*) d3_TextureBank)[texture_index];
	}
	animation_group_id = ((D3_GOLD_TEXTURE_FRAME*) d3_TextureBank)[texture_index].animation_group_id;
	if (((D3_GOLD_TEXTURE_FRAME*) d3_TextureBank)[texture_index].style.alpha >= 0xff &&
		!((D3_GOLD_TEXTURE_FRAME*) d3_TextureBank)[texture_index].style.c0) {
		for (candidate = (D3_GOLD_TEXTURE_FRAME*) d3_TextureBank;
			 candidate <= &((D3_GOLD_TEXTURE_FRAME*) d3_TextureBank)[d3_TextureBankCount - 1];
			 candidate++) {
			if (candidate->reference_count > 0 && candidate->animation_group_id == animation_group_id &&
				candidate->animation_frame_index == frame_index) {
				return (char*) candidate;
			}
		}
		return 0;
	}
	for (candidate = &((D3_GOLD_TEXTURE_FRAME*) d3_TextureBank)[d3_TextureBankCount - 1];
		 candidate >= (D3_GOLD_TEXTURE_FRAME*) d3_TextureBank;
		 candidate--) {
		if (candidate->reference_count > 0 && candidate->animation_group_id == animation_group_id &&
			candidate->animation_frame_index == frame_index) {
			return (char*) candidate;
		}
	}
	return 0;
}
