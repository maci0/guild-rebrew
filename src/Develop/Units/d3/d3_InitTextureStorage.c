#include <string.h>

extern unsigned int d3_TextureBankCount;
extern int g_fb91b8;
extern int g_fb9078;
extern int g_5fd0b0;
extern int g_fb91b0;
extern int g_fb91a8;
extern char *d3_TextureBank;
extern void *g_fb91a4;
extern int g_fb91a0;
extern int g_fb90a0[32];
extern int g_fb9120[32];
extern int g_fb91ac;
extern int g_6333cc;

void * __cdecl m_alloc(int size, const char *msg);
void __cdecl d3_InitSurfaceCache(int mode);
/* ADDRESS: GOLD 0x0045fa70 */
void __cdecl d3_InitTextureStorage(int textures, int hicol, int flags, int mode)
{
    int zero;
    d3_TextureBankCount = textures;
    zero = 0;
    g_fb91b8 = zero;
    g_fb9078 = hicol;
    g_5fd0b0 = flags;
    g_fb91b0 = zero;
    g_fb91a8 = zero;
    d3_TextureBank = m_alloc(textures << 7, "d3_ts:InitTextures(tex)");
    if (hicol > zero)
        g_fb91a4 = m_alloc(hicol * 0x308, "d3_ts:InitTextures(hicol)");
    else
        g_fb91a4 = zero;
    memset(g_fb90a0, 0, 0x80);
    g_fb91a0 = zero;
    memset(g_fb9120, 0, 0x80);
    g_fb91ac = g_6333cc;
    d3_InitSurfaceCache(mode);
}
