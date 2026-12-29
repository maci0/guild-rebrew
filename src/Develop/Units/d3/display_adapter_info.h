#ifndef G_6B5DD0_H
#define G_6B5DD0_H

/* GOLDTL 0x6b5dd0 points to g_6b5de8 of these display adapter records. */
typedef struct {
	int width;
	int height;
	int depth_stencil_format; /* D3DFORMAT; reuses D3DDISPLAYMODE.RefreshRate slot */
	int format;               /* D3DFORMAT */
} DISPLAY_MODE_INFO;
/* SIZE 0x10 */

typedef struct {
	char pad0[0x418];
	unsigned long guid[4];
	char pad428[0x500 - 0x428];
	unsigned int mode_count;
	DISPLAY_MODE_INFO* modes;
} DISPLAY_ADAPTER_INFO;
/* SIZE 0x508 */

#endif
