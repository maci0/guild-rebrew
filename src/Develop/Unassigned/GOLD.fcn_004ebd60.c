extern int g_6333fc;
extern int g_6f0e28;
extern char *g_6f0e2c;
extern int g_6f0e30;
extern char *g_6f0e34;

void * __cdecl vfs_Tfopen(const char *name, int mode, int arg);
unsigned int __cdecl vfs_fwrite(void *ptr, unsigned int size, unsigned int count, void *stream);
void __cdecl CloseVfsStream(void *stream);
/* ADDRESS: GOLD 0x004ebd60 */
int __cdecl ahm_SaveAlchemyData(void)
{
    unsigned int magic;
    void *file;
    int i;

    magic = 0x61486d52;
    file = vfs_Tfopen("/gamedata/ai/alchemy.dfn", 0x5f8324, g_6333fc);
    if (file != 0)
    {
        if (vfs_fwrite(&magic, 4, 1, file) <= 0)
            goto fail;
        if (vfs_fwrite(&g_6f0e28, 4, 1, file) <= 0)
            goto fail;

        for (i = 0; i < g_6f0e28; i++)
        {
            if (vfs_fwrite(g_6f0e2c + i * 12, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(g_6f0e2c + i * 12 + 1, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(g_6f0e2c + i * 12 + 2, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(g_6f0e2c + i * 12 + 3, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(g_6f0e2c + i * 12 + 4, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(g_6f0e2c + i * 12 + 8, 4, 1, file) <= 0)
                goto fail;
        }

        if (vfs_fwrite(&g_6f0e30, 4, 1, file) <= 0)
            goto fail;

        for (i = 0; i < g_6f0e30; i++)
        {
            if (vfs_fwrite(g_6f0e34 + i * 12, 4, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(g_6f0e34 + i * 12 + 4, 4, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(g_6f0e34 + i * 12 + 8, 4, 1, file) <= 0)
                goto fail;
        }

        CloseVfsStream(file);
        return 1;

    fail:
        CloseVfsStream(file);
    }
    return 0;
}
