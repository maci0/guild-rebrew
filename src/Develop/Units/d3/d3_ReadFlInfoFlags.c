#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLD 0x0044f770 */
/* ADDRESS: GOLDTL 0x0044e0a0 */
/* ADDRESS: GOLDDETL 0x00443db0 */
/* ADDRESS: GOLDDE 0x0044f7a0 */
void d3_ReadFlInfoFlags(void* stream, char* out)
{
	unsigned char b;

	vfs_ReadByte(stream, &b);
	out[0] = b & 1;
	out[1] = (b >> 1) & 1;
}
