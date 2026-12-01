

#include <string.h>

#if defined(REBREW_GOLDDE)
#define CLEARED_BLOCK 0x722120
#else
#define CLEARED_BLOCK 0x779da0
#endif

/* ADDRESS: GOLDDE 0x00576300 */
void __cdecl main_ClearStartupBuffer(void)
{
	memset((void*) CLEARED_BLOCK, 0, 0x4000);
}
