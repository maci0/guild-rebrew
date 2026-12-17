/* SIZE 0x4 */
#include "Develop/Units/d3/d3_object.h"
typedef struct D3_TL_FRAME_STYLE {
	unsigned char alpha;
	unsigned char color_byte;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_TL_FRAME_STYLE;

/* SIZE 0x70 */
typedef struct D3_TL_TEXTURE_FRAME {
	char name[0x40];
	int reference_count;
	int pad44;
	int animation_group_id;
	int pad4c[3];
	D3_TL_FRAME_STYLE style;
	char animation_frame_count;
	char animation_frame_index;
	char pad5e[0x12];
} D3_TL_TEXTURE_FRAME;

extern char* d3_TextureBank;

/* ADDRESS: GOLDDETL 0x00451ac0 */
D3_TL_TEXTURE_FRAME* d3_FindTextureVariant(int texture_index, char animation_frame_index)
{
	D3_TL_TEXTURE_FRAME* candidate;
	int animation_group_id;

	if (animation_frame_index == 0) {
		return &((D3_TL_TEXTURE_FRAME*) d3_TextureBank)[texture_index];
	}
	animation_group_id = ((D3_TL_TEXTURE_FRAME*) d3_TextureBank)[texture_index].animation_group_id;
	if (((D3_TL_TEXTURE_FRAME*) d3_TextureBank)[texture_index].style.alpha < 0xff ||
		((D3_TL_TEXTURE_FRAME*) d3_TextureBank)[texture_index].style.c0) {
		for (candidate = &((D3_TL_TEXTURE_FRAME*) d3_TextureBank)[d3_TextureBankCount - 1];
			 candidate >= ((D3_TL_TEXTURE_FRAME*) d3_TextureBank);
			 candidate--) {
			if (candidate->reference_count > 0 && candidate->animation_group_id == animation_group_id &&
				candidate->animation_frame_index == animation_frame_index) {
				return candidate;
			}
		}
		return 0;
	}
	for (candidate = ((D3_TL_TEXTURE_FRAME*) d3_TextureBank);
		 candidate <= &((D3_TL_TEXTURE_FRAME*) d3_TextureBank)[d3_TextureBankCount - 1];
		 candidate++) {
		if (candidate->reference_count > 0 && candidate->animation_group_id == animation_group_id &&
			candidate->animation_frame_index == animation_frame_index) {
			return candidate;
		}
	}
	return 0;
}
unsigned char _dpad_1038144[33624];
#if defined(REBREW_SERVER) || defined(REBREW_GOLD)
unsigned char _dpad_104049c[324];
#else
/* Reference gaps only; the emitted objects inside the span keep their own rows. */
unsigned char _dpad_10404a4[28];
unsigned char _dpad_10405d0[16];
#endif
