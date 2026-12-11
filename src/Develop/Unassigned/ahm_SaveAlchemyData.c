extern void *vfs_RootDir;
extern int ahm_PlayerPrototypeCount;
extern char *ahm_PlayerPrototypes;
extern int ahm_RecipePrototypeCount;
extern char *ahm_RecipePrototypes;

void * vfs_Tfopen(const char *name, int mode, int arg);
unsigned int vfs_fwrite(void *ptr, unsigned int size, unsigned int count, void *stream);
void CloseVfsStream(void *stream);
/* ADDRESS: GOLD 0x004ebd60 */
int ahm_SaveAlchemyData(void)
{
    unsigned int magic;
    void *file;
    int i;

    magic = 0x61486d52;
    file = vfs_Tfopen("/gamedata/ai/alchemy.dfn", 0x5f8324, vfs_RootDir);
    if (file != 0)
    {
        if (vfs_fwrite(&magic, 4, 1, file) <= 0)
            goto fail;
        if (vfs_fwrite(&ahm_PlayerPrototypeCount, 4, 1, file) <= 0)
            goto fail;

        for (i = 0; i < ahm_PlayerPrototypeCount; i++)
        {
            if (vfs_fwrite(ahm_PlayerPrototypes + i * 12, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(ahm_PlayerPrototypes + i * 12 + 1, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(ahm_PlayerPrototypes + i * 12 + 2, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(ahm_PlayerPrototypes + i * 12 + 3, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(ahm_PlayerPrototypes + i * 12 + 4, 1, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(ahm_PlayerPrototypes + i * 12 + 8, 4, 1, file) <= 0)
                goto fail;
        }

        if (vfs_fwrite(&ahm_RecipePrototypeCount, 4, 1, file) <= 0)
            goto fail;

        for (i = 0; i < ahm_RecipePrototypeCount; i++)
        {
            if (vfs_fwrite(ahm_RecipePrototypes + i * 12, 4, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(ahm_RecipePrototypes + i * 12 + 4, 4, 1, file) <= 0)
                goto fail;
            if (vfs_fwrite(ahm_RecipePrototypes + i * 12 + 8, 4, 1, file) <= 0)
                goto fail;
        }

        CloseVfsStream(file);
        return 1;

    fail:
        CloseVfsStream(file);
    }
    return 0;
}
