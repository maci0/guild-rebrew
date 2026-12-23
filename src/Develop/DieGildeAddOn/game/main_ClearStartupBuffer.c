#include <string.h>
extern char d2_InteractionScratchTable[16384];

#define CLEARED_BLOCK ((int) d2_InteractionScratchTable)

/* ADDRESS: GOLDDETL 0x00576300 */
void main_ClearStartupBuffer(void)
{
	memset((void*) CLEARED_BLOCK, 0, 0x4000);
}
