/* clang-format off */
#include "Develop/Units/m_alloc/m_alloc.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00479620 */
/* ADDRESS: GOLDDE 0x0047c3d0 */
int shp_ConvertTo16(char* p, int mode)
{
	if (p[0xc] == 2 && mode == 1) {
		return shp_Convert24To16(p);
	}
	if (p[0xc] == 0 && mode == 1) {
		return shp_Convert8To16(p);
	}
	return 0;
}
