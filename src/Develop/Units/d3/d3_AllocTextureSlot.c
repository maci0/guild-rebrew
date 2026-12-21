/* GOLD twin of GOLDTL d3_AllocTextureSlot: the texture slot is 0x80 bytes here,
 * 0x70 in GOLDTL. */

/* SIZE 0x4 */
typedef struct D3_TEXTURE_SLOT_STYLE {
	unsigned char alpha;
	unsigned char color_byte;
	unsigned char c0 : 1;
	unsigned char c1 : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_TEXTURE_SLOT_STYLE;

#if defined(REBREW_GOLD)
#include "tex_slot.h"

extern TexSlot* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern unsigned int d3_TextureCount;

/* ADDRESS: GOLD 0x00460120 */
/* ADDRESS: GOLDDE 0x00460130 */
TexSlot* d3_AllocTextureSlot(D3_TEXTURE_SLOT_STYLE style, int* out_slot_index)
{
	TexSlot* slot;
	int slot_index;

	if (d3_TextureCount == d3_TextureBankCount) {
		if (out_slot_index != 0) {
			*out_slot_index = -1;
		}
		return 0;
	}
	if (style.alpha >= 0xff && !style.c0) {
		for (slot_index = 0, slot = d3_TextureBank; slot->reference_count > 0; slot_index++, slot++) {
		}
	}
	else {
		for (slot_index = d3_TextureBankCount - 1, slot = &d3_TextureBank[slot_index]; slot->reference_count > 0;
			 slot_index--, slot--) {
		}
	}
	if (out_slot_index != 0) {
		*out_slot_index = slot_index;
	}
	return slot;
}
#else
#include "Develop/Units/d3/d3_texture_tl.h"

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x0045c290 */
/* ADDRESS: GOLDDETL 0x00451240 */
D3_TEXTURE_TL* d3_AllocTextureSlot(D3_TEXTURE_SLOT_STYLE style, int* out_slot_index)
{
	D3_TEXTURE_TL* slot;
	int slot_index;

	if ((*(unsigned int*) &d3_TextureCount) == d3_TextureBankCount) {
		if (out_slot_index != 0) {
			*out_slot_index = -1;
		}
		return 0;
	}
	if (style.alpha >= 0xff && !style.c0) {
		for (slot_index = 0, slot = ((D3_TEXTURE_TL*) d3_TextureBank); slot->reference_count > 0;
			 slot_index++, slot++) {
		}
	}
	else {
		for (slot_index = d3_TextureBankCount - 1, slot = &((D3_TEXTURE_TL*) d3_TextureBank)[slot_index];
			 slot->reference_count > 0;
			 slot_index--, slot--) {
		}
	}
	if (out_slot_index != 0) {
		*out_slot_index = slot_index;
	}
	return slot;
}
#endif
