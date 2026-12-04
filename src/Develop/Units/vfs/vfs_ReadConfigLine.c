


#include <string.h>

extern char vfs_ConfigLineBuffer[];
char* __cdecl vfs_fgets(char* buf, int size, void* f);

/* ADDRESS: GOLDDE 0x004010b0 */
char* __cdecl vfs_ReadConfigLine(void* stream)
{
	int i;
	char* p;

	while (vfs_fgets(vfs_ConfigLineBuffer, 0x100, stream)) {
		i = strlen(vfs_ConfigLineBuffer) - 1;
		while (i > -1 && (vfs_ConfigLineBuffer[i] == '\n' || vfs_ConfigLineBuffer[i] == '\r' ||
				  vfs_ConfigLineBuffer[i] == '\t' || vfs_ConfigLineBuffer[i] == ' ')) {
			i--;
		}
		if (i < 0) {
			continue;
		}
		vfs_ConfigLineBuffer[i + 1] = 0;
		p = vfs_ConfigLineBuffer;
		while (*p != 0 && (*p == '\n' || *p == '\r' || *p == '\t' || *p == ' ')) {
			p++;
		}
		if (*p != 0 && *p != ';') {
			_strupr(p);
			return p;
		}
	}
	return 0;
}
