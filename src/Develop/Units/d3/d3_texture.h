/* Reviewed record layout. The record tool reads these declarations as written. */
#ifndef D3_TEXTURE_TL_H
#define D3_TEXTURE_TL_H

#if !defined(REBREW_GOLD) && !defined(REBREW_SERVER)
#pragma pack(push, 1)
/* SIZE 0x70 */
typedef struct D3_TEXTURE_TL {
	char name_first_char;          /* +0x000 */
	unsigned char name_tail[0x3f]; /* +0x001 */
	int reference_count;           /* +0x040 */
	int alias_texture_index;       /* +0x044 */
	int animation_group_id;        /* +0x048 */
	unsigned char pad_4c[0x4];     /* +0x04c */
	union {                        /* +0x050 */
		int s32;
		void* vp;
		void** vpp;
	} texture_handle;
	char texture_flags;                  /* +0x054 */
	unsigned char high_control_bits;     /* +0x055 */
	unsigned char frame_delay_control;   /* +0x056 */
	unsigned char pad_57;                /* +0x057 */
	unsigned int style_key;              /* +0x058 */
	unsigned char animation_frame_count; /* +0x05c */
	unsigned char animation_frame_index; /* +0x05d */
	unsigned char animation_rate_flags;  /* +0x05e */
	unsigned char pad_5f;                /* +0x05f */
	int format;                          /* +0x060 */
	int width;                           /* +0x064 */
	int source_width;                    /* +0x068 */
	unsigned int repeated_color_byte;    /* +0x06c */
} D3_TEXTURE_TL;
#pragma pack(pop)

typedef char D3_TEXTURE_TL_size_check[(sizeof(D3_TEXTURE_TL) == 0x70) ? 1 : -1];
#endif

#endif /* D3_TEXTURE_TL_H */
