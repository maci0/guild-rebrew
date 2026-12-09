#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x0044f330 */
/* ADDRESS: GOLDTL 0x0044dc60 */
/* ADDRESS: GOLDDE 0x004439a0 */
int d3_ReadMatUOffset(int a1, char* p)
{
    return vfs_ReadDword((void*) a1,
        (void*) (*(int*) (p + 8) * 224 + *(int*) (p + 0x10) + 0xd4));
}
