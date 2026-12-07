extern int g_6333fc;

char * __cdecl d3_AppendVfsAssetPath(char *path, char *ext);
void * __cdecl vfs_Tfopen(char *path, char *mode, int root);
int __cdecl vfs_ReadDword(void *fp, void *dest);
void __cdecl vfs_ReadCString(void *fp, char *dest);
void * __cdecl m_alloc(int size, char *tag);
void __cdecl m_FreeTracked(void *ptr);
void __cdecl CloseVfsStream(void *fp);
/* ADDRESS: GOLD 0x0044d1f0 */
void __cdecl d3_LoadTextureSetGold(int name, void **textures, int *outw, int *outh)
{
    void *fp;
    int h;

    if (name == 0) {
        return;
    }
    {
        char *path;

        path = d3_AppendVfsAssetPath((char *)name, ".TXS");
        if (path == 0) {
            return;
        }
        fp = vfs_Tfopen(path, "rb", g_6333fc);
    }
    if (fp == 0) {
        return;
    }
    vfs_ReadDword(fp, &name);
    if (name == 0x23f209ae) {
        vfs_ReadDword(fp, &name);
        vfs_ReadDword(fp, &h);
        if (name > 0 && h > 0) {
            if (*textures != 0) {
                m_FreeTracked(*textures);
                *textures = 0;
            }
            *textures = m_alloc(h * name * 64, "d3_io:LoadtextureSet");
            *outw = name;
            *outh = h;
            for (name = 0; name < *outw; name++) {
                for (h = 0; h < *outh; h++) {
                    vfs_ReadCString(fp, ((*outh * name + h) * 64) + (char *)*textures);
                }
            }
        }
    }
    CloseVfsStream(fp);
}
