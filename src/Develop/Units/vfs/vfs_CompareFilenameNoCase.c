#include <string.h>

/* Inferred name: compares a search key with a file entry's name. */
int __cdecl vfs_CompareFilenameNoCase(const char* key, const char** entry)
{
    return _strcmpi(key, *entry);
}
