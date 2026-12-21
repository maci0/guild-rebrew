#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_GOLD)

#include "Develop/Units/d3/client_scene_resources.h"

extern void* d3_HiColorTextureBank;
extern int d3_HiColorTextureCount;
extern int d3_HiColorTextureCapacity;
extern unsigned int d3_TextureCount;
extern int d3_TextureRootDir;
extern int d3_DefaultMipLevels;

void d3_ShutdownSurfaceCache(void);

/* ADDRESS: GOLD 0x0045fcf0 */
/* ADDRESS: GOLDDE 0x0045fd00 */
void d3_ReleaseAllRenderTextures(void)
{
	unsigned int texture_index;
	SCENE_RESOURCE* texture;

	texture = d3_TextureBank;
	for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++, texture++) {
		while (texture->level > 0) {
			d3_ReleaseSceneResourceRef(texture);
		}
	}
	m_FreeTracked(d3_TextureBank);
	d3_TextureBank = 0;
	for (texture_index = 0; texture_index < (unsigned int) d3_HiColorTextureCount; texture_index++) {
		m_FreeTracked(*(void**) ((char*) d3_HiColorTextureBank + texture_index * 0x308));
		*(void**) ((char*) d3_HiColorTextureBank + texture_index * 0x308) = 0;
	}
	d3_TextureRootDir = 0;
	if ((unsigned int) d3_HiColorTextureCapacity > 0) {
		m_FreeTracked(d3_HiColorTextureBank);
		d3_HiColorTextureBank = 0;
	}
	d3_HiColorTextureCount = 0;
	d3_TextureCount = 0;
	d3_DefaultMipLevels = 0;
	d3_ShutdownSurfaceCache();
}

#else

#include "Develop/Units/d3/d3_texture_tl.h"
extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int d3_TextureRootDir;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_DefaultMipLevels;

void d3_ReleaseTexture(char* texture);

/* ADDRESS: GOLDTL 0x0045c1e0 */
/* ADDRESS: GOLDDETL 0x004511d0 */
void d3_ReleaseAllRenderTextures(void)
{
	unsigned int texture_index;
	D3_TEXTURE_TL* texture;

	texture = (D3_TEXTURE_TL*) d3_TextureBank;
	for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++, texture++) {
		while (texture->reference_count > 0) {
			d3_ReleaseTexture((char*) texture);
		}
	}
	m_FreeTracked(d3_TextureBank);
	d3_TextureBank = 0;
	d3_TextureRootDir = 0;
	d3_TextureCount = 0;
	d3_DefaultMipLevels = 0;
}

#endif
