#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#pragma optimize("y", off)

#include <string.h>

void* d3_AllocTextureSlot(int c, int* out);
char* strncpy(char* d, const char* s, unsigned int n);

/* SIZE 0x70 */
typedef struct D3_TEXTURE_CREATE_RECORD {
	char name[0x40];                   /* 0x00 */
	int reference_count;               /* 0x40 */
	int coordinate_mask;               /* 0x44 */
	int animation_group_id;            /* 0x48 */
	int pad4c;                         /* 0x4c */
	int texture_handle;                /* 0x50 */
	unsigned char load_flag_bit_0 : 1; /* 0x54 */
	unsigned char is_alias : 1;
	unsigned char mip_enabled : 1;
	unsigned char b37 : 5;
	unsigned char high_control_bits;       /* 0x55 */
	unsigned char frame_delay_control : 5; /* 0x56 */
	unsigned char x56 : 3;
	char pad57;                          /* 0x57 */
	unsigned int style_key;              /* 0x58 */
	unsigned char animation_frame_count; /* 0x5c */
	unsigned char animation_frame_index; /* 0x5d */
	unsigned char animation_rate_flags;  /* 0x5e */
	char pad5f;                          /* 0x5f */
	int format;                          /* 0x60 */
	int width;                           /* 0x64 */
	int source_width;                    /* 0x68 */
	unsigned int repeated_color_byte;    /* 0x6c */
} D3_TEXTURE_CREATE_RECORD;

/* ADDRESS: GOLDTL 0x0045d0d0 */
/* ADDRESS: GOLDDETL 0x00452080 */
int* d3_CreateTexture(
	char* name,
	int texSize,
	int format,
	int mipFlag,
	int colorKey,
	unsigned char flagBit0,
	unsigned char frameDelay,
	char noMipmaps
)
{
#if defined(REBREW_GOLDDETL)
#define CREATE_TEXTURE_COUNT (d3_TextureCount)
#else
#define CREATE_TEXTURE_COUNT d3_TextureCount
#endif
	int* p;
	struct {
		char* dst;
		int count;
	} fill;
	D3_TEXTURE_CREATE_RECORD* t;
	int g;

	/* The unused out index goes to the fill operands, which are set below. */
	p = d3_AllocTextureSlot(colorKey, (int*) &fill);
	fill.dst = (char*) p;
	if (p == 0) {
		return 0;
	}
	fill.count = sizeof(p);
	/* Reviewed original operand-homed fill (inline fill/copy block). */
#ifdef NOASM
	{
		char* fill_dst_ = fill.dst;
		int fill_len_ = fill.count;

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, fill.dst    ; edi = destination
		mov ebx, fill.count  ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L1         ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L1:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	strncpy((char*) p, name, 0x3f);
	t = (D3_TEXTURE_CREATE_RECORD*) p;
	t->texture_handle = 0;
	t->width = texSize;
	t->source_width = texSize;
	t->coordinate_mask = (texSize * texSize - 1) | (texSize - 1);
	t->pad4c = 0;
	t->style_key = colorKey;
	g = ((unsigned char*) &colorKey)[1];
	t->repeated_color_byte = (g << 8 | g) << 8 | g;
	t->format = format;
	t->reference_count = 1;
	t->animation_group_id = -1;
	t->load_flag_bit_0 = flagBit0;
	t->frame_delay_control = frameDelay;
	t->is_alias = 0;
	t->mip_enabled = noMipmaps == 0;
	*(int*) &t->animation_frame_count = 0;
	CREATE_TEXTURE_COUNT++;
	d3_CreateTextureSurface((char*) p, format, mipFlag);
	return p;
#undef CREATE_TEXTURE_COUNT
}
