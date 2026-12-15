#include "Develop/Units/d3/d3_object.h"

#if defined(REBREW_GOLD)
typedef struct {
	char pad00[0x40];
	int reference_count;
	char pad44[0x50 - 0x44];
	int animation_group_id;
	char pad54[0x70 - 0x54];
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	unsigned char animation_rate_flags;
	char pad73[0x80 - 0x73];
} D3_TEX_ANIM_SLOT;
/* SIZE 0x80 */
#else
typedef struct {
	char pad00[0x40];
	int reference_count;
	char pad44[0x5c - 0x44];
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	unsigned char animation_rate_flags;
	char pad5f[0x70 - 0x5f];
} D3_TEX_ANIM_SLOT;
/* SIZE 0x70 */
#endif

extern char* d3_TextureBank;
#if defined(REBREW_GOLD)
#define d3_TextureFramePeriodByRate ((unsigned int*) 0x5ebc60)
#define TEXTURE_OWNER_OFFSET 0x10
#define TEXTURE_TABLE_OFFSET 0x14
#define OWNER_TEXTURE_COUNT_OFFSET 0x1e0
#else
extern int d3_TextureFramePeriodByRate[];
#define TEXTURE_OWNER_OFFSET 0x318
#define TEXTURE_TABLE_OFFSET 0x31c
#define OWNER_TEXTURE_COUNT_OFFSET 0x1e4
#endif

#define TEXTURE_ANIMATION_RATE_MASK 0xf

unsigned int vfs_CalcCrc32(void* buf, unsigned int n);

/* ADDRESS: GOLDTL 0x0045cbe0 */
/* ADDRESS: GOLDDE 0x00451b90 */
char d3_UpdateAnimatedTextures(char* object, unsigned int animation_time)
{
#if defined(REBREW_GOLD)
	char* texture_context;
	D3_TEX_ANIM_SLOT** texture_slots;
	D3_TEX_ANIM_SLOT* base_frame;
	D3_TEX_ANIM_SLOT* active_frame;
	D3_TEX_ANIM_SLOT** material_texture_slot;
	unsigned int object_phase;
	int texture_index;
	int material_index;
	int texture_count;
	int material_count;
	char* materials;
	int animation_group_id;

	texture_context = (char*) ((D3_OBJECT*) object)->kontext;
	if (texture_context != 0 && *(int*) (texture_context + TEXTURE_OWNER_OFFSET) != 0 &&
		*(int*) (texture_context + 8) > 0) {
		texture_slots = *(D3_TEX_ANIM_SLOT***) (texture_context + TEXTURE_TABLE_OFFSET);
		object_phase = vfs_CalcCrc32(&object, 4);
		texture_context = (char*) ((D3_OBJECT*) object)->kontext;
		material_count = *(int*) (texture_context + 0xc);
		texture_count = *(int*) (*(char**) (texture_context + TEXTURE_OWNER_OFFSET) + OWNER_TEXTURE_COUNT_OFFSET);
		for (texture_index = 0; texture_index < texture_count; texture_index++) {
			base_frame = texture_slots[texture_index];
			if (base_frame != 0 && base_frame->animation_frame_count > 0 && base_frame->animation_frame_index == 0 &&
				(base_frame->animation_rate_flags & TEXTURE_ANIMATION_RATE_MASK) > 0 &&
				base_frame->reference_count > 0) {
				animation_group_id = base_frame->animation_group_id;
				active_frame = (D3_TEX_ANIM_SLOT*) d3_FindTextureVariant(
					base_frame - ((D3_TEX_ANIM_SLOT*) d3_TextureBank),
					(animation_time /
						 d3_TextureFramePeriodByRate[base_frame->animation_rate_flags & TEXTURE_ANIMATION_RATE_MASK] +
					 object_phase) %
						base_frame->animation_frame_count
				);
				materials = *(char**) ((char*) ((D3_OBJECT*) object)->kontext + 4);
				for (material_index = 0; material_index < material_count; material_index++) {
					material_texture_slot = (D3_TEX_ANIM_SLOT**) (materials + material_index * 0x28 + 0x14);
					if (*material_texture_slot != 0 &&
						(*material_texture_slot)->animation_group_id == animation_group_id) {
						*material_texture_slot = active_frame;
					}
				}
			}
		}
	}
	return 1;
#else
	char* texture_context;
	D3_TEX_ANIM_SLOT** texture_slots;
	D3_TEX_ANIM_SLOT* base_frame;
	unsigned int object_phase;
	int texture_index;
	int texture_count;

	texture_context = (char*) ((D3_OBJECT*) object)->kontext;
	if (texture_context != 0 && *(int*) (texture_context + TEXTURE_OWNER_OFFSET) != 0 &&
		*(int*) (texture_context + 0x310) > 0) {
		texture_slots = *(D3_TEX_ANIM_SLOT***) (texture_context + TEXTURE_TABLE_OFFSET);
		object_phase = vfs_CalcCrc32(&object, 4);
		texture_count =
			*(int*) (*(char**) ((char*) ((D3_OBJECT*) object)->kontext + 0x318) + OWNER_TEXTURE_COUNT_OFFSET);
		for (texture_index = 0; texture_index < texture_count; texture_index++) {
			base_frame = texture_slots[texture_index];
			if (base_frame != 0 && base_frame->animation_frame_count > 0 && base_frame->animation_frame_index == 0 &&
				(base_frame->animation_rate_flags & TEXTURE_ANIMATION_RATE_MASK) > 0 &&
				base_frame->reference_count > 0) {
				texture_slots[texture_count + texture_index] = (D3_TEX_ANIM_SLOT*) d3_FindTextureVariant(
					base_frame - ((D3_TEX_ANIM_SLOT*) d3_TextureBank),
					(animation_time / (unsigned int) d3_TextureFramePeriodByRate
										  [base_frame->animation_rate_flags & TEXTURE_ANIMATION_RATE_MASK] +
					 object_phase) %
						base_frame->animation_frame_count
				);
			}
		}
	}
	return 1;
#endif
}
