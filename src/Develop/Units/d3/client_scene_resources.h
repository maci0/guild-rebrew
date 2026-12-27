#ifndef CLIENT_SCENE_RESOURCES_H
#define CLIENT_SCENE_RESOURCES_H

#if defined(REBREW_GOLDDETL)
#include "Units/d3/d3_storage.h"
#endif

/* Inferred Gold record and field names; native array stride is 0x80. */
typedef struct SCENE_RESOURCE {
	char name[0x40];
	int level;
	void* tracked;
	char pad48[4];
	int alias;
	int id;
	char pad54[0x0c];
	void* com60;
	void* com64;
	unsigned char flags;
	char pad69[3];
	unsigned char alpha;
	char pad6d;
	unsigned char color_flags;
	char pad6f;
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	char pad72[2];
	unsigned int shifted;
	unsigned int value;
	unsigned char result;
	unsigned char extra;
	char pad7e[2];
} SCENE_RESOURCE;

/* Declaration views; allocation and storage owners are unknown. */
#if defined(REBREW_GOLDDETL)
#define d3_TextureBank (*(SCENE_RESOURCE**) &d3_TextureBankState.bank)
#else
/* ADDRESS: GOLD 0x00fb9074 */
extern SCENE_RESOURCE* d3_TextureBank;
#endif
/* ADDRESS: GOLD 0x00633f00 */
extern int d3_TextureReloadResetState;

#if defined(REBREW_GOLD)
void d3_ReleaseTexture(SCENE_RESOURCE* resource);
SCENE_RESOURCE* d3_LoadOrReuseTexture(const char* name, unsigned int style, unsigned char flags, unsigned char control);
#endif
void d3_ReleaseSceneResource(SCENE_RESOURCE* resource);
#if defined(REBREW_GOLD)
void d3_SetSkyLayerTexture(void* owner, const char* name);
#endif
void d3_LoadTexturePaletteBmp(const char* name, void* tex);
#if defined(REBREW_GOLD)
void d3_LoadTextureSurface(SCENE_RESOURCE* resource, int selector);
#endif

#endif
