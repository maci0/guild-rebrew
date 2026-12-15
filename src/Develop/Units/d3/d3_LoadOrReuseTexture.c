#include "Develop/Units/d3/d3_object.h"

#include <string.h>

#pragma optimize("y", off)

extern char* d3_TextureBank;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0x70 */
typedef struct D3_TEXTURE_REUSE_RECORD {
	char name[0x40];                    /* 0x00 */
	int reference_count;                /* 0x40 */
	int alias_index_or_coordinate_mask; /* 0x44 */
	int animation_group_id;             /* 0x48 */
	int pad4c;                          /* 0x4c */
	int texture_handle;                 /* 0x50 */
	unsigned char b0 : 1;               /* 0x54 */
	unsigned char is_alias : 1;
	unsigned char dxt : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char disable_mip_skip : 1;
	unsigned char b67 : 2;
	unsigned char high_control_bits : 5; /* 0x55 */
	unsigned char x55 : 3;
	unsigned char frame_delay_control : 5; /* 0x56 */
	unsigned char x56 : 3;
	char pad57;                          /* 0x57 */
	unsigned int style_key;              /* 0x58 */
	unsigned char animation_frame_count; /* 0x5c */
	unsigned char animation_frame_index; /* 0x5d */
	unsigned char field5e : 4;           /* 0x5e */
	unsigned char x5e : 4;
	char pad5f;                       /* 0x5f */
	unsigned int format;              /* 0x60 */
	int width;                        /* 0x64 */
	int source_width;                 /* 0x68 */
	unsigned int repeated_color_byte; /* 0x6c */
} D3_TEXTURE_REUSE_RECORD;

typedef struct D3_TEXTURE_STYLE {
	unsigned char alpha;
	unsigned char color_byte;
	unsigned char c0 : 1;
	unsigned char force_full_resolution : 1;
	unsigned char c2 : 6;
	unsigned char d;
} D3_TEXTURE_STYLE;

char* d3_FindTextureByName(const char*);
int d3_ResolveTexturePath(char*);
int d3_AllocTextureSlot(unsigned int, int*);
void d3_AddRefTexture(D3_TEXTURE_REUSE_RECORD*, char);
void d3_LoadAnimatedTextureFrames(D3_TEXTURE_REUSE_RECORD*, unsigned int, unsigned int, unsigned int);
unsigned char vfs_ReadBmpInfo(int, unsigned int*, int*, unsigned int*);

/* ADDRESS: GOLDTL 0x0045c5b0 */
/* ADDRESS: GOLDDE 0x00451560 */
D3_TEXTURE_REUSE_RECORD* d3_LoadOrReuseTexture(
	char* name,
	D3_TEXTURE_STYLE style,
	unsigned int flags,
	unsigned int control
)
{
	unsigned char c26;
	unsigned char control_high_nibble;
	unsigned char control_low_nibble;
	unsigned char flag_bit_1;
	unsigned char flag_bit_0;
	unsigned char flag_bits_2_to_5;
	unsigned int width;
	int height;
	D3_TEXTURE_REUSE_RECORD* existing_texture;
	int bitmap_format;
	unsigned int texture_index;
	int avail;
	int fn;
	D3_TEXTURE_REUSE_RECORD* t;
	D3_TEXTURE_REUSE_RECORD* candidate;
	char upper_name[0x40];
	char original_name[0x40];

	control_high_nibble = (unsigned char) control >> 4;
	control_low_nibble = (unsigned char) control & 0xf;
	if (((unsigned char) flags & 0x40) != 0 && (style.alpha < 0xff || style.c0)) {
		c26 = 1;
	}
	else {
		c26 = 0;
	}
	flag_bits_2_to_5 = ((unsigned char) flags >> 2) & 0xf;
	flag_bit_1 = ((unsigned char) flags >> 1) & 1;
	flag_bit_0 = (unsigned char) flags & 1;
	existing_texture = (D3_TEXTURE_REUSE_RECORD*) d3_FindTextureByName(name);
	if (existing_texture != 0) {
		texture_index = existing_texture - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank;
		candidate = existing_texture;
		while (texture_index < d3_TextureBankCount) {
			if (candidate->reference_count > 0) {
				if (strcmp(name, candidate->name) == 0 && *&candidate->style_key == *(unsigned int*) &style &&
					candidate->b0 == flag_bit_0 && candidate->b4 == c26 &&
					candidate->frame_delay_control == control_low_nibble &&
					candidate->high_control_bits == control_high_nibble && candidate->b3 == flag_bit_1 &&
					candidate->field5e == flag_bits_2_to_5) {
					existing_texture = candidate;
					break;
				}
			}
			texture_index++;
			candidate++;
		}
		if (existing_texture == candidate) {
			d3_AddRefTexture(existing_texture, 1);
			return existing_texture;
		}
		t = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &style, 0);
		fn = 0x70;
		__asm {
					mov edi, t
					mov ebx, fn
					xor eax, eax
					lea ecx, [edi+edi*2]
					and ecx, 3
					sub ebx, ecx
					jle short L113
					rep stosb
					mov ecx, ebx
					and ebx, 3
					shr ecx, 2
					rep stosd
				L113:
					add ecx, ebx
					rep stosb
		}
		strncpy(t->name, name, 0x3f);
		t->width = existing_texture->width;
		t->source_width = existing_texture->source_width;
		t->texture_handle = existing_texture->texture_handle;
		if (existing_texture->is_alias) {
			t->alias_index_or_coordinate_mask = existing_texture->alias_index_or_coordinate_mask;
		}
		else {
			t->alias_index_or_coordinate_mask = (existing_texture - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank);
		}
		*&t->style_key = *(unsigned int*) &style;
		t->repeated_color_byte = ((unsigned int) (style.color_byte) << 8 | style.color_byte) << 8 | style.color_byte;
		t->b0 = flag_bit_0;
		t->b4 = c26;
		t->frame_delay_control = control_low_nibble;
		t->high_control_bits = control_high_nibble;
		t->b3 = flag_bit_1;
		t->is_alias = 1;
		t->dxt = existing_texture->dxt;
		t->disable_mip_skip = existing_texture->disable_mip_skip;
		t->format = existing_texture->format;
		*(unsigned int*) &t->animation_frame_count = 0;
		t->field5e = flag_bits_2_to_5;
		t->reference_count = 1;
		t->animation_group_id = -1;
		d3_TextureCount++;
		d3_LoadAnimatedTextureFrames(t, *(unsigned int*) &style, flags, control);
		return t;
	}
	avail = d3_ResolveTexturePath(name);
	if (avail != 0) {
		avail = vfs_ReadBmpInfo(avail, &width, &height, (unsigned int*) &bitmap_format);
	}
	else {
		avail = 1;
		bitmap_format = 0;
		height = 0;
		width = 0;
	}
	t = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &style, 0);
	strcpy(upper_name, name);
	strcpy(original_name, name);
	strupr(upper_name);
	if (avail != 0 && t != 0 && width == (unsigned int) height) {
		fn = 0x70;
		__asm {
			mov edi, t
			mov ebx, fn
			xor eax, eax
			lea ecx, [edi+edi*2]
			and ecx, 3
			sub ebx, ecx
			jle short L163
			rep stosb
			mov ecx, ebx
			and ebx, 3
			shr ecx, 2
			rep stosd
		L163:
			add ecx, ebx
			rep stosb
		}
		strncpy(t->name, name, 0x3f);
		t->width = width;
		t->source_width = width;
		t->alias_index_or_coordinate_mask = (t->width * t->width - 1) | (t->width - 1);
		*&t->style_key = *(unsigned int*) &style;
		t->repeated_color_byte = ((unsigned int) (style.color_byte) << 8 | style.color_byte) << 8 | style.color_byte;
		t->b4 = c26;
		t->b0 = flag_bit_0;
		t->high_control_bits = control_high_nibble;
		t->frame_delay_control = control_low_nibble;
		t->b3 = flag_bit_1;
		t->is_alias = 0;
		t->dxt = (strstr(upper_name, "_NM") != 0);
		t->format = (t->dxt * 0x02000000) | 0x31545844;
		if (((D3_TEXTURE_STYLE*) &t->style_key)->force_full_resolution) {
			t->disable_mip_skip = 1;
		}
		else {
			t->disable_mip_skip = (strstr(upper_name, "_NS") != 0);
		}
		*(unsigned int*) &t->animation_frame_count = 0;
		t->field5e = flag_bits_2_to_5;
		t->reference_count = 1;
		t->animation_group_id = -1;
		d3_TextureCount++;
		d3_LoadAnimatedTextureFrames(t, *(unsigned int*) &style, flags, control);
		return t;
	}
	return 0;
}
