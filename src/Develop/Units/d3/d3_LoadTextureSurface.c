#include "Develop/Units/d3/client_scene_resources.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* Pixel formats of opaque textures and of textures with alpha. */
typedef struct D3D_TEX_FORMATS {
	unsigned int bits;
	unsigned int fourcc;
	unsigned int pixel_format[8];
	unsigned int alpha_bits;
	unsigned int alpha_pixel_format[8];
	char pad4c[4];
} D3D_TEX_FORMATS;

extern D3D_TEX_FORMATS d3d_UsedTexFormat;
extern void* dd_ComResult;
extern int d3_DefaultMipLevels;
extern unsigned char g_63342c;
extern unsigned char g_633450;

char* d3_ResolveTexturePath(char* name);
void d3_PropagateTextureAliasState(SCENE_RESOURCE* resource);
void d3d_LoadTextureResources(
	char* path,
	unsigned int* format,
	void** surface,
	void** texture,
	unsigned int mip_levels,
	unsigned int width,
	unsigned int height,
	unsigned int source_bits
);

#define RELEASE_INTERFACE(object) dd_ComResult = (*(void*(__stdcall***) (void*) )(object))[2](object)

/* ADDRESS: GOLD 0x00460e40 */
/* ADDRESS: GOLDDE 0x00460e50 */
void d3_LoadTextureSurface(SCENE_RESOURCE* resource, int selector)
{
	SCENE_RESOURCE* candidate;
	char* path;
	unsigned int i;
	unsigned char saved_mip_skip;

	if (resource != 0 && resource->level > 0) {
		if (resource->flags & 2) {
			resource = d3_TextureBank + resource->alias;
		}
		saved_mip_skip = g_63342c;
		if (g_633450) {
			if (resource->com60 == 0 || (unsigned char) selector) {
				if (resource->com60 != 0) {
					RELEASE_INTERFACE(resource->com60);
					resource->com60 = 0;
				}
				if (resource->com64 != 0) {
					RELEASE_INTERFACE(resource->com64);
					resource->com64 = 0;
				}
				if ((unsigned char) selector && resource->tracked != 0) {
					m_FreeTracked(resource->tracked);
					resource->tracked = 0;
				}
				if (resource->alias != 0 && resource->name[0] != '*') {
					path = d3_ResolveTexturePath(resource->name);
					if (path != 0) {
						int mip_levels = (resource->flags & 8) ? 0 : d3_DefaultMipLevels;
						g_63342c = (resource->flags & 0x40) ? 0 : saved_mip_skip;
						if (resource->flags & 4) {
							d3d_LoadTextureResources(
								path,
								d3d_UsedTexFormat.alpha_pixel_format,
								&resource->com60,
								&resource->com64,
								mip_levels,
								resource->value,
								resource->value,
								resource->extra
							);
							resource->result = d3d_UsedTexFormat.alpha_bits;
						}
						else {
							d3d_LoadTextureResources(
								path,
								d3d_UsedTexFormat.pixel_format,
								&resource->com60,
								&resource->com64,
								mip_levels,
								resource->value,
								resource->value,
								resource->extra
							);
							resource->result = d3d_UsedTexFormat.bits;
						}
						resource->shifted = resource->value >> g_63342c;
					}
				}
			}
		}
		else if (resource->com60 != 0 || resource->com64 != 0 || resource->tracked == 0 || (unsigned char) selector) {
			if (resource->com60 != 0) {
				RELEASE_INTERFACE(resource->com60);
				resource->com60 = 0;
			}
			if (resource->com64 != 0) {
				RELEASE_INTERFACE(resource->com64);
				resource->com64 = 0;
			}
			if (!(unsigned char) selector && resource->tracked != 0) {
				m_FreeTracked(resource->tracked);
			}
			resource->tracked = 0;
			if (resource->name[0] == '*') {
				d3_ReleaseTexture(resource);
			}
			else if (resource->alias != 0) {
				d3_LoadTexturePaletteBmp(d3_ResolveTexturePath(resource->name), resource);
				resource->result = 8;
			}
		}
		d3_PropagateTextureAliasState(resource);
		g_63342c = saved_mip_skip;
		if (resource->animation_frame_count > 1 && resource->animation_frame_index == 0) {
			candidate = d3_TextureBank;
			for (i = 0; i < d3_TextureBankCount; i++, candidate++) {
				if (candidate->level > 0 && candidate->id == resource->id && candidate->animation_frame_index > 0) {
					d3_LoadTextureSurface(candidate, selector);
				}
			}
		}
	}
}
