#include "Develop/Units/d3/d3_object.h"
extern int d3_DefaultMipLevels;

/* ADDRESS: GOLDTL 0x0045bda0 */
/* ADDRESS: GOLDDE 0x00450e60 */
void d3_CreateTextureSurface(char* texture, int format, int usage)
{
	unsigned char additional_mip_levels;

	additional_mip_levels = (texture[0x54] & 4) ? 0 : d3_DefaultMipLevels;
	*(int*) (texture + 0x60) = format;
	d3_CreateDeviceTexture(*(int*) (texture + 0x64), format, usage, (void**) (texture + 0x50), additional_mip_levels);
}
