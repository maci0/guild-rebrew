typedef struct VfsStream VfsStream;

int __cdecl vfs_ReadDword(void *a, void *b);

struct VfsStream {
    int f0;
    int f4;
    int n8;
    int f12;
    char *p16;
};

/* ADDRESS: GOLDTL 0x0044dc30 */
/* ADDRESS: GOLDDE 0x00443970 */
int __cdecl d3_ReadMatVTile(void *stream, VfsStream *ctx)
{
    return vfs_ReadDword(stream, ctx->p16 + ctx->n8 * 224 + 0xd0);
}
