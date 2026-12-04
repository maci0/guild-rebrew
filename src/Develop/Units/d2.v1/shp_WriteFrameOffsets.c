#include <string.h>


#include "Develop/Units/m_alloc/shp_shape_header.h"
/* ADDRESS: GOLD 0x00479f00 */
/* ADDRESS: GOLDTL 0x00477560 */
void __cdecl shp_WriteFrameOffsets(const void* src, SHP_SHAPE_HEADER* hdr)
{
	memcpy(((char *) hdr) + hdr->f_2a.s32, src, hdr->f_a.u16 * 4);
}
