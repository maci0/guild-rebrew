/* clang-format off */
#include <string.h>


#include "Develop/Units/m_alloc/shp_shape_header.h"
/* clang-format on */
/* ADDRESS: GOLD 0x00479f00 */
/* ADDRESS: GOLDTL 0x00477560 */
void shp_WriteFrameOffsets(const void* src, char* hdr)
{
	memcpy(hdr + ((SHP_SHAPE_HEADER*) hdr)->f_2a.s32, src, ((SHP_SHAPE_HEADER*) hdr)->f_a.u16 * 4);
}
