#ifndef D3_SHADOW_TEXTURES_H
#define D3_SHADOW_TEXTURES_H

typedef struct
{
	int f00;
	int f04;
	unsigned int stamp;
	unsigned int key;
	char b;
	char pad11[0x14 - 0x11];
} D3_SHADOW_TEX_CACHE_SLOT;

extern D3_SHADOW_TEX_CACHE_SLOT* d3s_ShadowCacheEntries;

#endif
