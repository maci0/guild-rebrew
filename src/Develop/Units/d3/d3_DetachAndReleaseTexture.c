#if defined(REBREW_GOLD)
/* SIZE 0x80 */
typedef struct D3_TEXTURE_DETACH_RECORD {
	char name[0x40];
	int reference_count;
	int parent;
	char pad48[8];
	int animation_group_id;
	char pad54[8];
	void* source_texture;
	char pad60[0x10];
	unsigned char animation_frame_count;
	char pad71[0xf];
} D3_TEXTURE_DETACH_RECORD;
#else
/* SIZE 0x70 */
typedef struct D3_TEXTURE_DETACH_RECORD {
	char name[0x40];
	int reference_count;
	int alias_texture_index;
	int animation_group_id;
	void* source_texture;
	int texture_handle;
	unsigned char flags;
	char pad55[7];
	unsigned char animation_frame_count;
	char pad5d[0x13];
} D3_TEXTURE_DETACH_RECORD;
#endif

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;

void d3_ReleaseTexture(D3_TEXTURE_DETACH_RECORD*);

/* ADDRESS: GOLDDETL 0x004522d0 */
/* ADDRESS: GOLDDE 0x00461610 */
void* d3_DetachAndReleaseTexture(D3_TEXTURE_DETACH_RECORD* texture, char include_animation_frames)
{
	void* detached_texture;
	unsigned int texture_index;

	if (texture == 0) {
		return 0;
	}
	if (texture->source_texture == 0) {
		detached_texture = texture;
	}
	else {
		detached_texture = texture->source_texture;
		texture->source_texture = 0;
		if (texture->animation_group_id != -1 && texture->animation_frame_count > 0 && include_animation_frames != 0) {
			for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++) {
				if (((D3_TEXTURE_DETACH_RECORD*) d3_TextureBank)[texture_index].reference_count > 0 &&
					((D3_TEXTURE_DETACH_RECORD*) d3_TextureBank)[texture_index].animation_group_id ==
						texture->animation_group_id) {
					d3_DetachAndReleaseTexture(&((D3_TEXTURE_DETACH_RECORD*) d3_TextureBank)[texture_index], 0);
				}
			}
		}
		d3_ReleaseTexture(texture);
	}
	return detached_texture;
}
