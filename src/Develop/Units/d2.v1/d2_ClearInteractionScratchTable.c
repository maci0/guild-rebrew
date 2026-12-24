/* main_ClearStartupBuffer -- zeroes the 0x4000-byte table at 0x6f5f60. */

#include <string.h>
extern char d2_InteractionScratchTable[16384];

/* ADDRESS: GOLDDE 0x00587de0 */
void main_ClearStartupBuffer(void)
{
	memset((void*) d2_InteractionScratchTable, 0, 0x4000);
}
