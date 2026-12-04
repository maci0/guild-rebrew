/* Inferred pointer-slot name; native storage owner remains unknown. */
#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLD 0x004364f0 */
int __cdecl d3d_GetVertexBufferStorage(void** out_ptr, int* out_count)
{
    *out_ptr = d3d_VertexBuffer;
    *out_count = 0x800;
    return 0;
}
