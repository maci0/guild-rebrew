#include "Develop/Units/Msx/msx.h"

#include <string.h>

/* ADDRESS: GOLDDETL 0x0041f530 */
/* ADDRESS: GOLD 0x00426240 */
/* ADDRESS: GOLDTL 0x004226b0 */
/* ADDRESS: GOLDDE 0x00426240 */
void sb_SetSampleBasePath(char* path)
{
	if (path != 0) {
		strcpy(sb_SampleBasePath, path);
		if (path[strlen(path) - 1] != '\\') {
			strcat(sb_SampleBasePath, "\\");
		}
	}
}
