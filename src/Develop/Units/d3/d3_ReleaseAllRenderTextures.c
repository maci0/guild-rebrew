#include "Develop/Units/m_alloc/m_alloc.h"
#if defined(REBREW_GOLD)

#include "Develop/Units/d3/client_scene_resources.h"

void __cdecl d3_ShutdownSurfaceCache(void);

/* ADDRESS: GOLD 0x0045fcf0 */
void __cdecl d3_ReleaseAllRenderTextures(void)
{
	unsigned int i;
	SCENE_RESOURCE* p;
	char* palBase;

	p = d3_TextureBank;
	for (i = 0; i < d3_TextureBankCount; i++, p++) {
		while (p->level > 0) {
			d3_ReleaseSceneResourceRef(p);
		}
	}
	m_FreeTracked(d3_TextureBank);
	d3_TextureBank = 0;
	for (i = 0; i < *(unsigned int*) 0xfb91b0; i++) {
		palBase = *(char**) 0xfb91a4 + i * 0x308;
		m_FreeTracked(*(void**) palBase);
		*(void**) palBase = 0;
	}
	*(unsigned int*) 0xfb91b8 = 0;
	if (*(unsigned int*) 0xfb9078 != 0) {
		m_FreeTracked(*(void**) 0xfb91a4);
		*(void**) 0xfb91a4 = 0;
	}
	*(unsigned int*) 0xfb91b0 = 0;
	*(unsigned int*) 0xfb91a8 = 0;
	*(unsigned int*) 0x5fd0b0 = 0;
	d3_ShutdownSurfaceCache();
}

#else

extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int d3_TextureRootDir;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_DefaultMipLevels;

void __cdecl d3_ReleaseTexture(char* p);

/* ADDRESS: GOLDTL 0x0045c1e0 */
/* ADDRESS: GOLDDE 0x004511d0 */
void __cdecl d3_ReleaseAllRenderTextures(void)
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
