#include "Develop/Units/vfs/vfs.h"

/* ADDRESS: GOLDDETL 0x00443b90 */
/* ADDRESS: GOLDDE 0x0044f580 */
void d3_SkipVector3(void* r)
{
	float t;
	int i;

	for (i = 0; i < 3; i++) {
		vfs_ReadDword(r, &t);
	}
}
