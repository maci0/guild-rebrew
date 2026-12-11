#include <string.h>

/* Inferred name: compares a search key with a file entry's name. */
int vfs_CompareFilenameNoCase(const char* key, const char** entry)
{
	const char* e;
	int r;

	e = *entry;
	if (key == 0 || *key == 0 || e == 0) {
		return 0;
	}

	r = _strcmpi(key, e);
	if (r != 0) {
		return r;
	}

	return 0;
}
