#ifdef REBREW_GOLD
#include "Develop/Units/d3/d3_texture_formats.h"

extern char d3_AnimListSentinel[];
extern char* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int d3_CurrentContextIndex;
extern int d3_CurrentFloor;
extern char* g_5f35ec;
extern unsigned char g_fd7c4c[];

extern void d3_ReleaseTexture(int ref);
extern void m_FreeTracked(void* p);
extern int strnicmp(void* a, void* b, int c);
extern char d3_SetTextureColorKey(void* p, int ckey);
extern unsigned char d3_ReloadTextureSurfaces(void* p);
extern void d3_ResetFloorTileCache(void);
extern void d3_ReloadFloorTextureMipmaps(void* floor);
/* ADDRESS: GOLD 0x00414b50 */
/* ADDRESS: GOLDDE 0x00414b50 */
void d3_DestroySnowEffect(int scene)
{
	unsigned char* p;
	unsigned char* fp;
	int i;
	int ck;

	i = 0;
	if (scene == 0) {
		return;
	}
	d3_ReleaseTexture(*(int*) (scene + 0x90));
	if (*(int*) (scene + 0x38) != 0) {
		m_FreeTracked((void*) *(int*) (scene + 0x38));
		*(int*) (scene + 0x38) = 0;
	}
	p = (unsigned char*) d3_TextureBank;
	for (; i < d3_TextureBankCount; i++) {
		if (*(int*) (p + 0x40) > 0) {
			if (strnicmp(&g_5f35ec, p, 3) == 0 && (p[0x68] & 2) == 0) {
				if (d3d_UsedTexFormat.fourcc == 0 && p[0x7d] > 8) {
					ck = 1;
				}
				else {
					ck = 0;
				}
				if (!d3_SetTextureColorKey(p, ck)) {
					d3_ReloadTextureSurfaces(p);
				}
				*(int*) (p + 0x58) = 0;
			}
		}
		p += 0x80;
	}
	d3_ResetFloorTileCache();
	i = 0;
	fp = g_fd7c4c;
	do {
		if (i != d3_CurrentContextIndex && *(int*) (fp - 0x2c) != 0 && *(void**) fp != 0) {
			d3_ReloadFloorTextureMipmaps(*(void**) fp);
		}
		fp += 0x3e0;
		i++;
	} while ((int) fp < ((int) d3_AnimListSentinel + 0xc));
	if (d3_CurrentFloor != 0) {
		d3_ReloadFloorTextureMipmaps((void*) d3_CurrentFloor);
	}
	m_FreeTracked((void*) scene);
}
#else
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDTL 0x004162c0 */
/* ADDRESS: GOLDDETL 0x004146c0 */
void d3_DestroySnowEffect(char* p)
{
	if (p == 0) {
		return;
	}
	d3_ReleaseTexture(*(int*) (p + 0x90));
	if (*(int*) (p + 0x38) != 0) {
		m_FreeTracked(*(void**) (p + 0x38));
		*(int*) (p + 0x38) = 0;
	}
	m_FreeTracked(p);
}
#endif
