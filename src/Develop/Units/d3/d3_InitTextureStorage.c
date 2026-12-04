#include <string.h>

extern void* d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern unsigned int d3_TextureCount;
extern int gm_GameTicks;
char* __cdecl m_alloc(int, const char*);
void __cdecl d3_InitSurfaceCache(int);

/* ADDRESS: GOLD 0x0045fa70 */
void __cdecl d3_InitTextureStorage(int textures, int hicol, int flags, int mode)
{
    d3_TextureBankCount = textures;
    *(int*) 0xfb91b8 = 0;
    *(int*) 0xfb9078 = hicol;
    *(int*) 0x5fd0b0 = flags;
    *(int*) 0xfb91b0 = 0;
    d3_TextureCount = 0;
    d3_TextureBank = m_alloc(textures * 0x80, "d3_ts:InitTextures(tex)");
    if (hicol > 0)
        *(char**) 0xfb91a4 = m_alloc(hicol * 0x308, "d3_ts:InitTextures(hicol)");
    else
        *(char**) 0xfb91a4 = 0;
    memset((void*) 0xfb90a0, 0, 0x80);
    *(int*) 0xfb91a0 = 0;
    memset((void*) 0xfb9120, 0, 0x80);
    *(int*) 0xfb91ac = gm_GameTicks;
    d3_InitSurfaceCache(mode);
}
