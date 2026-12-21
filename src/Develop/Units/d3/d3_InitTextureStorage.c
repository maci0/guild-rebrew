/* clang-format off */
#include <string.h>
/* clang-format on */

extern unsigned int d3_TextureBankCount;
extern int g_fb91b8;
extern int d3_HiColorTextureCapacity;
extern int g_5fd0b0;
extern int d3_HiColorTextureCount;
extern int g_fb91a8;
extern char* d3_TextureBank;
extern void* d3_HiColorTextureBank;
extern int g_fb91a0;
extern int g_fb90a0[32];
extern int g_fb9120[32];
extern int g_fb91ac;
extern int g_6333cc;

void* m_alloc(int size, const char* msg);
void d3_InitSurfaceCache(int mode);
/* ADDRESS: GOLD 0x0045fa70 */
/* ADDRESS: GOLDDE 0x0045fa80 */
void d3_InitTextureStorage(int textures, int hicol, int flags, int mode)
{
	int zero;
	d3_TextureBankCount = textures;
	zero = 0;
	g_fb91b8 = zero;
	d3_HiColorTextureCapacity = hicol;
	g_5fd0b0 = flags;
	d3_HiColorTextureCount = zero;
	g_fb91a8 = zero;
	d3_TextureBank = m_alloc(textures << 7, "d3_ts:InitTextures(tex)");
	if (hicol > zero) {
		d3_HiColorTextureBank = m_alloc(hicol * 0x308, "d3_ts:InitTextures(hicol)");
	}
	else {
		d3_HiColorTextureBank = (void*) zero;
	}
	memset(g_fb90a0, 0, 0x80);
	g_fb91a0 = zero;
	memset(g_fb9120, 0, 0x80);
	g_fb91ac = g_6333cc;
	d3_InitSurfaceCache(mode);
}
