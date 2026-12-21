/* clang-format off */
#include <string.h>


#include "Develop/Units/d2.v1/shp_shape_header.h"
/* clang-format on */
/* ADDRESS: GOLD 0x00479f00 */
/* ADDRESS: GOLDTL 0x00477560 */
/* ADDRESS: GOLDDE 0x00479f10 */
void shp_WriteFrameOffsets(const void* src, char* hdr)
{
	memcpy(hdr + ((SHP_SHAPE_HEADER*) hdr)->f_2a.s32, src, ((SHP_SHAPE_HEADER*) hdr)->f_a.u16 * 4);
}
