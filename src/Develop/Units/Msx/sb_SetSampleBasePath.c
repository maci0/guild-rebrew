


#include <string.h>

extern char sb_SampleBasePath[];

/* ADDRESS: GOLDDE 0x0041f530 */
void __cdecl sb_SetSampleBasePath(char* path)
{
	if (path != 0) {
		strcpy(sb_SampleBasePath, path);
		if (path[strlen(path) - 1] != '\\') {
			strcat(sb_SampleBasePath, "\\");
		}
	}
}
