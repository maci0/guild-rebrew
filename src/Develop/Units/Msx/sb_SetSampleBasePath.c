#include "Develop/Units/Msx/msx.h"
#include <string.h>


/* ADDRESS: GOLDDE 0x0041f530 */
void sb_SetSampleBasePath(char* path)
{
	if (path != 0) {
		strcpy(sb_SampleBasePath, path);
		if (path[strlen(path) - 1] != '\\') {
			strcat(sb_SampleBasePath, "\\");
		}
	}
}
