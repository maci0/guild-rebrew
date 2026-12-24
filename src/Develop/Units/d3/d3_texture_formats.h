#ifndef D3_TEXTURE_FORMATS_H
#define D3_TEXTURE_FORMATS_H

/* DDPIXELFORMAT (DirectX 6), SIZE 0x20. */
typedef struct D3D_PIXEL_FORMAT {
	unsigned int size;
	unsigned int flags;
	unsigned int fourcc;
	unsigned int bits;
	unsigned int red_mask;
	unsigned int green_mask;
	unsigned int blue_mask;
	unsigned int alpha_mask;
} D3D_PIXEL_FORMAT;

/* Pixel formats of opaque textures and of textures with alpha. SIZE 0x50 */
typedef struct D3D_TEX_FORMATS {
	unsigned int bits;
	unsigned int fourcc;
	D3D_PIXEL_FORMAT format;
	unsigned int alpha_bits;
	D3D_PIXEL_FORMAT alpha_format;
	unsigned char alpha_matches_screen; /* same channel widths as the screen */
	unsigned char same_format;          /* both formats are equal */
	unsigned char fourcc_found;
	unsigned char pad4f;
} D3D_TEX_FORMATS;

#ifdef REBREW_GOLD
/* Attested name. */
extern D3D_TEX_FORMATS d3d_UsedTexFormat;
#endif

#endif /* D3_TEXTURE_FORMATS_H */
