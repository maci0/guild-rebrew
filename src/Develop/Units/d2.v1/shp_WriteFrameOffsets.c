#include <string.h>


/* ADDRESS: GOLD 0x00479f00 */
/* ADDRESS: GOLDTL 0x00477560 */
void __cdecl shp_WriteFrameOffsets(const void* src, char* hdr)
{
	memcpy(hdr + *(int*) (hdr + 0x2a), src, *(unsigned short*) (hdr + 0xa) * 4);
}
