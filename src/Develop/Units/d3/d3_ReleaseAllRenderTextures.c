#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_GOLD)

#include "Develop/Units/d3/client_scene_resources.h"

extern void *d3_HiColorTextureBank;
extern int d3_HiColorTextureCount;
extern int d3_HiColorTextureCapacity;
extern int d3_TextureCount;
extern int d3_TextureRootDir;
extern int d3_DefaultMipLevels;

void d3_ShutdownSurfaceCache(void);

/* ADDRESS: GOLD 0x0045fcf0 */
void d3_ReleaseAllRenderTextures(void)
{
	unsigned int i;
	SCENE_RESOURCE* p;

	p = d3_TextureBank;
	for (i = 0; i < d3_TextureBankCount; i++, p++) {
		while (p->level > 0) {
			d3_ReleaseSceneResourceRef(p);
		}
	}
	m_FreeTracked(d3_TextureBank);
	d3_TextureBank = 0;
	for (i = 0; i < (unsigned int) d3_HiColorTextureCount; i++) {
		m_FreeTracked(*(void**) ((char*) d3_HiColorTextureBank + i * 0x308));
		*(void**) ((char*) d3_HiColorTextureBank + i * 0x308) = 0;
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

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int d3_TextureRootDir;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_DefaultMipLevels;

void d3_ReleaseTexture(char* p);

/* ADDRESS: GOLDTL 0x0045c1e0 */
/* ADDRESS: GOLDDE 0x004511d0 */
void d3_ReleaseAllRenderTextures(void)
{
	unsigned int i;
	char* p;

	p = d3_TextureBank;
	for (i = 0; i < d3_TextureBankCount; i++, p += 0x70) {
		while (*(int*) (p + 0x40) > 0) {
			d3_ReleaseTexture(p);
		}
	}
	m_FreeTracked(d3_TextureBank);
	d3_TextureBank = 0;
	d3_TextureRootDir = 0;
	d3_TextureCount = 0;
	d3_DefaultMipLevels = 0;
}

#endif
