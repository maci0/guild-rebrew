#include "Develop/DieGildeAddOn/game/game_data.h"

#if defined(REBREW_GOLD)
/* SIZE 0x80 */
typedef struct {
	char pad0[0x40];
	int reference_count;
	char pad44[8];
	int alias_texture_index;
	int animation_group_id;
	char pad54[8];
	int source_texture_address;
	char pad60[8];
	unsigned char flags;
	char p69[3];
	int style_key;
	unsigned char animation_frame_count;
	char pad71[0xf];
} Tex;

#include "tex_slot.h"
extern TexSlot* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern unsigned int d3_TextureCount;
extern int d3_NextTextureId;
#else
/* SIZE 0x70 */
typedef struct {
	char name[0x40];
	int reference_count;
	int alias_texture_index;
	int animation_group_id;
	int source_texture_address;
	int texture_handle;
	unsigned char flags;
	char p55[3];
	int style_key;
	unsigned char animation_frame_count;
	char p5d[3];
	int format;
	int width;
	int source_width;
	int repeated_color_byte;
} Tex;

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int d3_NextTextureId;
#endif

Tex* d3_AllocTextureSlot(int, int);

/* ADDRESS: GOLDTL 0x0045d1e0 */
/* ADDRESS: GOLDDETL 0x00452190 */
/* ADDRESS: GOLDDE 0x004614f0 */
Tex* d3_CloneTexture(Tex* source, int style_key, char clone_animation_frames)
{
	Tex* clone;
	int record_bytes;
	unsigned int texture_index;
#if !defined(REBREW_GOLD)
	int color_byte;
#endif

	if (source == 0) {
		return 0;
	}
	clone = d3_AllocTextureSlot(style_key, 0);
	if (clone != 0) {
#if defined(REBREW_GOLD)
		record_bytes = 0x80;
#else
		record_bytes = 0x70;
#endif
		/*
		 * TODO: replace this inline-asm copy with proper C once a spelling is
		 * found; recorded C copy probes did not emit the prelude
		 * (archived docs/codegen-walls.md section 6b).
		 */
#ifdef NOASM
		{
			char* copy_dst_ = (char*) (clone);
			const char* copy_src_ = (const char*) (source);
			int copy_len_ = (int) (record_bytes);

			while (copy_len_-- > 0) {
				*copy_dst_++ = *copy_src_++;
			}
		}
#else
		/* Block copy: copy ebx bytes from esi to edi: bytewise up to a 4-byte
		 * destination boundary, then dwords, then the tail. Inputs: edi
		 * destination, esi source, ebx byte count. Clobbers ebx, ecx, esi and
		 * edi; the compiler saves the ebx, esi and edi it sees used. Asm
		 * because the original likely used an inline asm copy macro, and no
		 * MSVC 6 memcpy spelling emits this sequence (docs/handwritten-
		 * asm.md). */
		/* clang-format off */
		__asm {
			mov edi, clone        ; edi = destination
			mov esi, source       ; esi = source
			mov ebx, record_bytes ; ebx = byte count
			lea ecx, [edi+edi*2]  ; ecx = 3 * destination
			and ecx, 3            ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx          ; bytes left after the head
			jle short L1          ; too short for the aligned path: do it all bytewise
			rep movsb             ; copy one byte at a time
			mov ecx, ebx          ; ecx = bytes after the head
			and ebx, 3            ; ebx = tail bytes
			shr ecx, 2            ; ecx = whole dwords
			rep movsd             ; copy four bytes at a time
		L1:
			add ecx, ebx          ; ecx = remaining bytes
			rep movsb             ; copy one byte at a time
		}
		/* clang-format on */
#endif
#if defined(REBREW_GOLD)
		clone->style_key = style_key;
		clone->reference_count = 1;
		clone->source_texture_address = (int) source;
		clone->flags |= 2;
		if (source->flags & 2) {
			clone->alias_texture_index = source->alias_texture_index;
		}
		else {
			clone->alias_texture_index = source - ((Tex*) d3_TextureBank);
		}
		d3_TextureCount++;
		if (clone->animation_group_id != -1 && clone->animation_frame_count > 0 && clone_animation_frames) {
			clone->animation_group_id = d3_NextTextureId;
			for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++) {
				if (((Tex*) d3_TextureBank)[texture_index].reference_count > 0 &&
					((Tex*) d3_TextureBank)[texture_index].animation_group_id == source->animation_group_id) {
					d3_CloneTexture(&((Tex*) d3_TextureBank)[texture_index], style_key, 0);
				}
			}
			d3_NextTextureId++;
		}
#else
		clone->style_key = style_key;
		color_byte = ((unsigned char*) &style_key)[1];
		clone->reference_count = 1;
		clone->source_texture_address = (int) source;
		clone->repeated_color_byte = (((color_byte << 8) | color_byte) << 8) | color_byte;
		clone->flags |= 2;
		if (source->flags & 2) {
			clone->alias_texture_index = source->alias_texture_index;
		}
		else {
			clone->alias_texture_index = source - ((Tex*) d3_TextureBank);
		}
		d3_TextureCount++;
		if (clone->animation_group_id != -1 && clone->animation_frame_count > 0 && clone_animation_frames) {
			clone->animation_group_id = d3_NextTextureId;
			for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++) {
				if (((Tex*) d3_TextureBank)[texture_index].reference_count > 0 &&
					((Tex*) d3_TextureBank)[texture_index].animation_group_id == source->animation_group_id) {
					d3_CloneTexture(&((Tex*) d3_TextureBank)[texture_index], style_key, 0);
				}
			}
			d3_NextTextureId++;
		}
#endif
	}
	return clone;
}
