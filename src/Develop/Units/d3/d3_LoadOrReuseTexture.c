#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_formats.h"

#include <string.h>

#pragma optimize("y", off)

#include "Develop/DieGildeAddOn/game/game_data.h"

extern char* d3_TextureBank;

/* SIZE 0x80 */
typedef struct D3_TEXTURE_REUSE_RECORD {
	char name[0x40];                    /* 0x00 */
	int reference_count;                /* 0x40 */
	int tracked;                        /* 0x44 */
	int pad48;                          /* 0x48 */
	int alias_index_or_coordinate_mask; /* 0x4c */
	int animation_group_id;             /* 0x50 */
	int x54;                            /* 0x54 */
	int x58;                            /* 0x58 */
	int pad5c;                          /* 0x5c */
	int surface;                        /* 0x60 */
	int interface_64;                   /* 0x64 */
	unsigned char load_flag_bit_0 : 1;  /* 0x68 */
	unsigned char is_alias : 1;
	unsigned char alpha_format : 1;
	unsigned char no_mip_levels : 1;
	unsigned char load_flag_bit_1 : 1;
	unsigned char style_condition_bit : 1;
	unsigned char disable_mip_skip : 1;
	unsigned char b7 : 1;
	unsigned char high_control_bits : 5; /* 0x69 */
	unsigned char x69 : 3;
	unsigned char frame_delay_control : 5; /* 0x6a */
	unsigned char x6a : 3;
	char pad6b;                              /* 0x6b */
	unsigned int style_key;                  /* 0x6c */
	unsigned char animation_frame_count;     /* 0x70 */
	unsigned char animation_frame_index;     /* 0x71 */
	unsigned char load_flag_bits_2_to_5 : 4; /* 0x72 */
	unsigned char x72 : 4;
	char pad73;                /* 0x73 */
	int width;                 /* 0x74 */
	int source_width;          /* 0x78 */
	unsigned char result;      /* 0x7c */
	unsigned char source_bits; /* 0x7d */
	char pad7e[2];             /* 0x7e */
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

/* ADDRESS: GOLD 0x004605b0 */
/* ADDRESS: GOLDDE 0x004605c0 */
D3_TEXTURE_REUSE_RECORD* d3_LoadOrReuseTexture(
	char* name,
	D3_TEXTURE_STYLE style,
	unsigned int flags,
	unsigned int control
)
{
	unsigned int texture_index = 0;
	unsigned char style_condition_met;
	unsigned char control_high_nibble;
	unsigned char control_low_nibble;
	unsigned char flag_bit_1;
	unsigned char flag_bit_0;
	unsigned char flag_bits_2_to_5;
	unsigned int width;
	int height;
	D3_TEXTURE_REUSE_RECORD* new_texture;
	int source_bits;
	int avail;
	char* src;
	D3_TEXTURE_REUSE_RECORD* candidate;
	char upper_name[0x40];
	char original_name[0x40];

	control_high_nibble = (unsigned char) control >> 4;
	control_low_nibble = (unsigned char) control & 0xf;
	if (((unsigned char) flags & 0x40) != 0 && (style.alpha < 0xff || style.c0)) {
		style_condition_met = 1;
	}
	else {
		style_condition_met = 0;
	}
	flag_bits_2_to_5 = ((unsigned char) flags >> 2) & 0xf;
	flag_bit_1 = ((unsigned char) flags >> 1) & 1;
	flag_bit_0 = (unsigned char) flags & 1;
	new_texture = (D3_TEXTURE_REUSE_RECORD*) d3_FindTextureByName(name);
	if (new_texture != 0) {
		texture_index = new_texture - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank;
		candidate = new_texture;
		for (; texture_index < d3_TextureBankCount; texture_index++, candidate++) {
			if (candidate->reference_count > 0) {
				if (strcmp(name, candidate->name) == 0 && *&candidate->style_key == *(unsigned int*) &style &&
					candidate->load_flag_bit_0 == flag_bit_0 && candidate->style_condition_bit == style_condition_met &&
					candidate->frame_delay_control == control_low_nibble &&
					candidate->high_control_bits == control_high_nibble && candidate->load_flag_bit_1 == flag_bit_1 &&
					candidate->load_flag_bits_2_to_5 == flag_bits_2_to_5) {
					new_texture = candidate;
					break;
				}
			}
		}
		if (new_texture == candidate) {
			d3_AddRefTexture(new_texture, 1);
			return new_texture;
		}
		{
			D3_TEXTURE_REUSE_RECORD* existing_texture = new_texture;
			int clear_size;
			D3_TEXTURE_REUSE_RECORD* new_texture;
			new_texture = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &style, 0);
			clear_size = 0x80;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (new_texture);
				int fill_len_ = (int) (clear_size);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low byte
			 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
			 * dwords, then the tail. Inputs: edi destination, ebx byte count.
			 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
			 * it sees used. Asm because the original likely used an inline asm
			 * fill macro, and no MSVC 6 memset spelling emits this sequence
			 * (docs/handwritten-asm.md). */
			/* clang-format off */
			__asm {
				mov edi, new_texture ; edi = destination
				mov ebx, clear_size  ; ebx = byte count
				xor eax, eax         ; fill value 0
				lea ecx, [edi+edi*2] ; ecx = 3 * destination
				and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
				sub ebx, ecx         ; bytes left after the head
				jle short FillTail1  ; too short for the aligned path: do it all bytewise
				rep stosb            ; fill one byte at a time
				mov ecx, ebx         ; ecx = bytes after the head
				and ebx, 3           ; ebx = tail bytes
				shr ecx, 2           ; ecx = whole dwords
				rep stosd            ; fill four bytes at a time
			FillTail1:
				add ecx, ebx         ; ecx = remaining bytes
				rep stosb            ; fill one byte at a time
			}
			/* clang-format on */
#endif
			strncpy(new_texture->name, name, 0x3f);
			new_texture->width = existing_texture->width;
			new_texture->source_width = existing_texture->source_width;
			new_texture->source_bits = existing_texture->source_bits;
			new_texture->tracked = existing_texture->tracked;
			new_texture->surface = existing_texture->surface;
			new_texture->interface_64 = existing_texture->interface_64;
			if (existing_texture->is_alias) {
				new_texture->alias_index_or_coordinate_mask = existing_texture->alias_index_or_coordinate_mask;
			}
			else {
				new_texture->alias_index_or_coordinate_mask =
					(existing_texture - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank);
			}
			new_texture->x58 = 0;
			new_texture->x54 = 0;
			*&new_texture->style_key = *(unsigned int*) &style;
			new_texture->load_flag_bit_0 = flag_bit_0;
			new_texture->style_condition_bit = style_condition_met;
			new_texture->frame_delay_control = control_low_nibble;
			new_texture->high_control_bits = control_high_nibble;
			new_texture->load_flag_bit_1 = flag_bit_1;
			new_texture->is_alias = 1;
			new_texture->alpha_format = existing_texture->alpha_format;
			new_texture->no_mip_levels = existing_texture->no_mip_levels;
			new_texture->disable_mip_skip = existing_texture->disable_mip_skip;
			new_texture->result = existing_texture->result;
			*(unsigned int*) &new_texture->animation_frame_count = 0;
			new_texture->load_flag_bits_2_to_5 = flag_bits_2_to_5;
			new_texture->reference_count = 1;
			new_texture->animation_group_id = -1;
			d3_TextureCount++;
			d3_LoadAnimatedTextureFrames(new_texture, *(unsigned int*) &style, flags, control);
			return new_texture;
		}
	}
	src = (char*) d3_ResolveTexturePath(name);
	if (src != 0) {
		avail = vfs_ReadBmpInfo((int) src, &width, &height, (unsigned int*) &source_bits);
	}
	else {
		avail = 1;
		source_bits = 0;
		height = 0;
		width = 0;
	}
	new_texture = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &style, 0);
	strcpy(upper_name, name);
	strcpy(original_name, name);

	strupr(upper_name);
	if (avail != 0 && new_texture != 0 && width == (unsigned int) height) {
		int clear_size;
		clear_size = 0x80;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (new_texture);
			int fill_len_ = (int) (clear_size);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, new_texture ; edi = destination
			mov ebx, clear_size  ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short FillTail2  ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		FillTail2:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		strncpy(new_texture->name, name, 0x3f);
		new_texture->tracked = 0;
		new_texture->width = width;
		new_texture->source_width = width;
		new_texture->alias_index_or_coordinate_mask =
			(new_texture->width * new_texture->width - 1) | (new_texture->width - 1);
		new_texture->source_bits = source_bits;
		new_texture->x58 = 0;
		new_texture->x54 = 0;
		*&new_texture->style_key = *(unsigned int*) &style;
		new_texture->style_condition_bit = style_condition_met;
		new_texture->load_flag_bit_0 = flag_bit_0;
		new_texture->high_control_bits = control_high_nibble;
		new_texture->frame_delay_control = control_low_nibble;
		new_texture->load_flag_bit_1 = flag_bit_1;
		new_texture->is_alias = 0;
		new_texture->alpha_format = d3d_UsedTexFormat.fourcc == 0 && source_bits > 8;
		new_texture->no_mip_levels = (strstr(upper_name, "_NM") != 0);
		if (((D3_TEXTURE_STYLE*) &new_texture->style_key)->force_full_resolution) {
			new_texture->disable_mip_skip = 1;
		}
		else {
			new_texture->disable_mip_skip = (strstr(upper_name, "_NS") != 0);
		}
		*(unsigned int*) &new_texture->animation_frame_count = 0;
		new_texture->load_flag_bits_2_to_5 = flag_bits_2_to_5;
		new_texture->reference_count = 1;
		new_texture->animation_group_id = -1;
		d3_TextureCount++;
		d3_LoadAnimatedTextureFrames(new_texture, *(unsigned int*) &style, flags, control);
		return new_texture;
	}
	return 0;
}
#else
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
	unsigned char load_flag_bit_0 : 1;  /* 0x54 */
	unsigned char is_alias : 1;
	unsigned char dxt : 1;
	unsigned char load_flag_bit_1 : 1;
	unsigned char style_condition_bit : 1;
	unsigned char disable_mip_skip : 1;
	unsigned char b67 : 2;
	unsigned char high_control_bits : 5; /* 0x55 */
	unsigned char x55 : 3;
	unsigned char frame_delay_control : 5; /* 0x56 */
	unsigned char x56 : 3;
	char pad57;                              /* 0x57 */
	unsigned int style_key;                  /* 0x58 */
	unsigned char animation_frame_count;     /* 0x5c */
	unsigned char animation_frame_index;     /* 0x5d */
	unsigned char load_flag_bits_2_to_5 : 4; /* 0x5e */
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
/* ADDRESS: GOLDDETL 0x00451560 */
D3_TEXTURE_REUSE_RECORD* d3_LoadOrReuseTexture(
	char* name,
	D3_TEXTURE_STYLE style,
	unsigned int flags,
	unsigned int control
)
{
	unsigned int texture_index = 0;
	unsigned char style_condition_met;
	unsigned char control_high_nibble;
	unsigned char control_low_nibble;
	unsigned char flag_bit_1;
	unsigned char flag_bit_0;
	unsigned char flag_bits_2_to_5;
	unsigned int width;
	int height;
	D3_TEXTURE_REUSE_RECORD* new_texture;
	int bitmap_format;
	int avail;
	char* src;
	D3_TEXTURE_REUSE_RECORD* candidate;
	char upper_name[0x40];
	char original_name[0x40];

	control_high_nibble = (unsigned char) control >> 4;
	control_low_nibble = (unsigned char) control & 0xf;
	if (((unsigned char) flags & 0x40) != 0 && (style.alpha < 0xff || style.c0)) {
		style_condition_met = 1;
	}
	else {
		style_condition_met = 0;
	}
	flag_bits_2_to_5 = ((unsigned char) flags >> 2) & 0xf;
	flag_bit_1 = ((unsigned char) flags >> 1) & 1;
	flag_bit_0 = (unsigned char) flags & 1;
	new_texture = (D3_TEXTURE_REUSE_RECORD*) d3_FindTextureByName(name);
	if (new_texture != 0) {
		{
			texture_index = new_texture - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank;
			candidate = new_texture;
			for (; texture_index < d3_TextureBankCount; texture_index++, candidate++) {
				if (candidate->reference_count > 0) {
					if (strcmp(name, candidate->name) == 0 && *&candidate->style_key == *(unsigned int*) &style &&
						candidate->load_flag_bit_0 == flag_bit_0 &&
						candidate->style_condition_bit == style_condition_met &&
						candidate->frame_delay_control == control_low_nibble &&
						candidate->high_control_bits == control_high_nibble &&
						candidate->load_flag_bit_1 == flag_bit_1 &&
						candidate->load_flag_bits_2_to_5 == flag_bits_2_to_5) {
						new_texture = candidate;
						break;
					}
				}
			}
		}
		if (new_texture == candidate) {
			d3_AddRefTexture(new_texture, 1);
			return new_texture;
		}
		{
			D3_TEXTURE_REUSE_RECORD* existing_texture = new_texture;
			int clear_size;
			D3_TEXTURE_REUSE_RECORD* new_texture;
			new_texture = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &style, 0);
			clear_size = 0x70;
#ifdef NOASM
			{
				char* fill_dst_ = (char*) (new_texture);
				int fill_len_ = (int) (clear_size);

				while (fill_len_-- > 0) {
					*fill_dst_++ = 0;
				}
			}
#else
			/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
			/* clang-format off */
		__asm {
					mov edi, new_texture ; edi = destination
					mov ebx, clear_size  ; ebx = byte count
					xor eax, eax         ; fill value 0
					lea ecx, [edi+edi*2] ; ecx = 3 * destination
					and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
					sub ebx, ecx         ; bytes left after the head
					jle short L113       ; too short for the aligned path: do it all bytewise
					rep stosb            ; fill one byte at a time
					mov ecx, ebx         ; ecx = bytes after the head
					and ebx, 3           ; ebx = tail bytes
					shr ecx, 2           ; ecx = whole dwords
					rep stosd            ; fill four bytes at a time
				L113:
					add ecx, ebx         ; ecx = remaining bytes
					rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
			strncpy(new_texture->name, name, 0x3f);
			new_texture->width = existing_texture->width;
			new_texture->source_width = existing_texture->source_width;
			new_texture->texture_handle = existing_texture->texture_handle;
			if (existing_texture->is_alias) {
				new_texture->alias_index_or_coordinate_mask = existing_texture->alias_index_or_coordinate_mask;
			}
			else {
				new_texture->alias_index_or_coordinate_mask =
					(existing_texture - (D3_TEXTURE_REUSE_RECORD*) d3_TextureBank);
			}
			*&new_texture->style_key = *(unsigned int*) &style;
			new_texture->repeated_color_byte =
				((unsigned int) (style.color_byte) << 8 | style.color_byte) << 8 | style.color_byte;
			new_texture->load_flag_bit_0 = flag_bit_0;
			new_texture->style_condition_bit = style_condition_met;
			new_texture->frame_delay_control = control_low_nibble;
			new_texture->high_control_bits = control_high_nibble;
			new_texture->load_flag_bit_1 = flag_bit_1;
			new_texture->is_alias = 1;
			new_texture->dxt = existing_texture->dxt;
			new_texture->disable_mip_skip = existing_texture->disable_mip_skip;
			new_texture->format = existing_texture->format;
			*(unsigned int*) &new_texture->animation_frame_count = 0;
			new_texture->load_flag_bits_2_to_5 = flag_bits_2_to_5;
			new_texture->reference_count = 1;
			new_texture->animation_group_id = -1;
			d3_TextureCount++;
			d3_LoadAnimatedTextureFrames(new_texture, *(unsigned int*) &style, flags, control);
			return new_texture;
		}
	}
	src = (char*) d3_ResolveTexturePath(name);
	if (src != 0) {
		avail = vfs_ReadBmpInfo((int) src, &width, &height, (unsigned int*) &bitmap_format);
	}
	else {
		avail = 1;
		bitmap_format = 0;
		height = 0;
		width = 0;
	}
	new_texture = (D3_TEXTURE_REUSE_RECORD*) d3_AllocTextureSlot(*(unsigned int*) &style, 0);
	{
		char* dst;
		src = name;
		dst = upper_name;
		while ((*dst++ = *src++) != 0) {
		}
		src = name;
		dst = original_name;
		while ((*dst++ = *src++) != 0) {
		}
	}

	strupr(upper_name);
	if (avail != 0 && new_texture != 0 && width == (unsigned int) height) {
		int clear_size;
		clear_size = 0x70;
#ifdef NOASM
		{
			char* fill_dst_ = (char*) (new_texture);
			int fill_len_ = (int) (clear_size);

			while (fill_len_-- > 0) {
				*fill_dst_++ = 0;
			}
		}
#else
		/* Block fill: zero (or, for the value variant, fill with the low byte
		 * of eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
		 * dwords, then the tail. Inputs: edi destination, ebx byte count.
		 * Clobbers eax, ebx, ecx and edi; the compiler saves the ebx and edi
		 * it sees used. Asm because the original likely used an inline asm
		 * fill macro, and no MSVC 6 memset spelling emits this sequence
		 * (docs/handwritten-asm.md). */
		/* clang-format off */
		__asm {
			mov edi, new_texture ; edi = destination
			mov ebx, clear_size  ; ebx = byte count
			xor eax, eax         ; fill value 0
			lea ecx, [edi+edi*2] ; ecx = 3 * destination
			and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
			sub ebx, ecx         ; bytes left after the head
			jle short L163       ; too short for the aligned path: do it all bytewise
			rep stosb            ; fill one byte at a time
			mov ecx, ebx         ; ecx = bytes after the head
			and ebx, 3           ; ebx = tail bytes
			shr ecx, 2           ; ecx = whole dwords
			rep stosd            ; fill four bytes at a time
		L163:
			add ecx, ebx         ; ecx = remaining bytes
			rep stosb            ; fill one byte at a time
		}
		/* clang-format on */
#endif
		strncpy(new_texture->name, name, 0x3f);
		new_texture->width = width;
		new_texture->source_width = width;
		new_texture->alias_index_or_coordinate_mask =
			(new_texture->width * new_texture->width - 1) | (new_texture->width - 1);
		*&new_texture->style_key = *(unsigned int*) &style;
		new_texture->repeated_color_byte =
			((unsigned int) (style.color_byte) << 8 | style.color_byte) << 8 | style.color_byte;
		new_texture->style_condition_bit = style_condition_met;
		new_texture->load_flag_bit_0 = flag_bit_0;
		new_texture->high_control_bits = control_high_nibble;
		new_texture->frame_delay_control = control_low_nibble;
		new_texture->load_flag_bit_1 = flag_bit_1;
		new_texture->is_alias = 0;
		new_texture->dxt = (strstr(upper_name, "_NM") != 0);
		new_texture->format = (new_texture->dxt * 0x02000000) | 0x31545844;
		if (((D3_TEXTURE_STYLE*) &new_texture->style_key)->force_full_resolution) {
			new_texture->disable_mip_skip = 1;
		}
		else {
			new_texture->disable_mip_skip = (strstr(upper_name, "_NS") != 0);
		}
		*(unsigned int*) &new_texture->animation_frame_count = 0;
		new_texture->load_flag_bits_2_to_5 = flag_bits_2_to_5;
		new_texture->reference_count = 1;
		new_texture->animation_group_id = -1;
		d3_TextureCount++;
		d3_LoadAnimatedTextureFrames(new_texture, *(unsigned int*) &style, flags, control);
		return new_texture;
	}
	return 0;
}
#endif
