#include "Develop/Units/vfs/vfs.h"
typedef struct VfsStream VfsStream;


struct VfsStream {
    int f0;
    int f4;
    int n8;
    int f12;
    char *p16;
};

/* ADDRESS: GOLD 0x0044f300 */
/* ADDRESS: GOLDTL 0x0044dc30 */
/* ADDRESS: GOLDDE 0x00443970 */
int d3_ReadMatVTile(void *stream, VfsStream *ctx)
{
    return vfs_ReadDword(stream, ctx->p16 + ctx->n8 * 224 + 0xd0);
}
