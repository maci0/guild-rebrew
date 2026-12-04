#include "Develop/Units/d3/d3_object.h"
extern int d3_DefaultMipLevels;


/* ADDRESS: GOLDTL 0x0045bda0 */
/* ADDRESS: GOLDDE 0x00450e60 */
void __cdecl d3_CreateTextureSurface(char* obj, int b, int c)
{
	unsigned char levels;

	levels = (obj[0x54] & 4) ? 0 : d3_DefaultMipLevels;
	*(int*) (obj + 0x60) = b;
	d3_CreateDeviceTexture(*(int*) (obj + 0x64), b, c, (void**) (obj + 0x50), levels);
}
