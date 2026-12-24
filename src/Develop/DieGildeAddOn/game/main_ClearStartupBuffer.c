#include <string.h>
extern char d2_InteractionScratchTable[16384];

#define CLEARED_BLOCK ((int) d2_InteractionScratchTable)

/* ADDRESS: GOLDTL 0x00590650 */
/* ADDRESS: GOLDDETL 0x00576300 */
/* ADDRESS: GOLD 0x005880b0 */
/* ADDRESS: GOLDDE 0x00587de0 */
void main_ClearStartupBuffer(void)
{
	memset((void*) CLEARED_BLOCK, 0, 0x4000);
}
