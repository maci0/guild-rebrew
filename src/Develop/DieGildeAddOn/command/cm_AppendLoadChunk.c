#include "Develop/DieGildeAddOn/command/command.h"

#include <string.h>

/* ADDRESS: GOLDTL 0x004c7670 */
/* ADDRESS: GOLD 0x004c6ad0 */
/* ADDRESS: GOLDDETL 0x004b4e50 */
/* ADDRESS: GOLDDE 0x004c6ad0 */
int cm_AppendLoadChunk(char* src, char* out)
{
	memcpy(cm_LoadBuf + cm_LoadBufOffset, src + 0x10, 0x80);
	cm_LoadBufOffset += 0x80;
	if (out != 0) {
		*out = 1;
	}
	return 0;
}
