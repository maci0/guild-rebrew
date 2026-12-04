


#include <string.h>

void vfs_fwrite(char*, int, int, int);

/* ADDRESS: GOLDDE 0x00401210 */
void vfs_WriteCString(int stream, char* text)
{
	vfs_fwrite(text, strlen(text) + 1, 1, stream);
}
