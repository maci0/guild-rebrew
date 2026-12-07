extern char *d3_TextureBank;
extern unsigned int d3_TextureBankCount;
extern int g_fe79c4;
extern int g_633444;
extern int d3_CurrentFloor;
extern char *g_5f35ec;
extern unsigned char g_fd7c4c[];

extern void __cdecl d3_ReleaseSceneResourceRef(int ref);
extern void __cdecl m_FreeTracked(void *p);
extern int __cdecl fcn_005eac10(void *a, void *b, int c);
extern char __cdecl d3_SetTextureColorKey(void *p, int ckey);
extern unsigned char __cdecl d3_ReloadTextureSurfaces(void *p);
extern void __cdecl d3_ResetFloorTileCache(void);
extern void __cdecl d3_ReloadFloorTextureMipmaps(void *floor);
/* ADDRESS: GOLD 0x00414b50 */
void __cdecl d3_ReleaseSceneTexturesAndFree(int param_1)
{
    unsigned char *p;
    unsigned char *fp;
    int i = 0;
    int ck;

    if (param_1 == 0)
        return;
    d3_ReleaseSceneResourceRef(*(int *)(param_1 + 0x90));
    if (*(int *)(param_1 + 0x38) != 0) {
        m_FreeTracked((void *)*(int *)(param_1 + 0x38));
        *(int *)(param_1 + 0x38) = 0;
    }
    p = (unsigned char*) d3_TextureBank;
    for (; i < d3_TextureBankCount; i++) {
        if (*(int *)(p + 0x40) > 0) {
            if (fcn_005eac10(&g_5f35ec, p, 3) == 0 && (p[0x68] & 2) == 0) {
                if (g_fe79c4 == 0 && p[0x7d] > 8)
                    ck = 1;
                else
                    ck = 0;
                if (!d3_SetTextureColorKey(p, ck))
                    d3_ReloadTextureSurfaces(p);
                *(int *)(p + 0x58) = 0;
            }
        }
        p += 0x80;
    }
    d3_ResetFloorTileCache();
    i = 0;
    fp = g_fd7c4c;
    do {
        if (i != g_633444 && *(int *)(fp - 0x2c) != 0 && *(void **)fp != 0)
            d3_ReloadFloorTextureMipmaps(*(void **)fp);
        fp += 0x3e0;
        i++;
    } while ((int)fp < 0xfe744c);
    if (d3_CurrentFloor != 0)
        d3_ReloadFloorTextureMipmaps((void*) d3_CurrentFloor);
    m_FreeTracked((void *)param_1);
}
