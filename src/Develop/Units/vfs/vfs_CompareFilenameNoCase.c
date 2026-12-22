#include <string.h>

/* Inferred name: compares a search key with a file entry's name. */
/* ADDRESS: GOLD 0x0042ee50 */
/* ADDRESS: GOLDDE 0x0042ee50 */
int vfs_CompareFilenameNoCase(const char* key, const char** entry)
{
	return _strcmpi(key, *entry);
}
