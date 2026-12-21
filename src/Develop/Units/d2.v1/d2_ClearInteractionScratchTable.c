/* d2_ClearInteractionScratchTable -- zeroes the 0x4000-byte table at 0x6f5f60. */

#include <string.h>

/* ADDRESS: GOLDDE 0x00587de0 */
void d2_ClearInteractionScratchTable(void)
{
	memset((void*) 0x6f5f60, 0, 0x4000);
}
