#include <string.h>

/* Inferred name: compares a search key with a file entry's name. */
int vfs_CompareFilenameNoCase(const char* key, const char** entry)
{
	typedef int(__cdecl * HelperFn)(const char*, void*, int, int, int);
	typedef int(__cdecl * RecFn)(const char*, const char**, char**, int);
	extern unsigned char vfs_CaseSensitive;
	extern int _vfs_CompareFileKey();
	char* e;
	char* cur;
	char* outVal;
	int r;
	int cmp;

	e = (char*) entry;
	if (key == 0 || *key == 0 || e == 0) {
		return 0;
	}

	r = *(int*) (e + 0x100);
	if (r > 0 && *(unsigned char*) (e + 0x118) != 0) {
		if (vfs_CaseSensitive != 0) {
			cmp = (int) vfs_CompareFilenameNoCase;
		}
		else {
			cmp = (int) _vfs_CompareFileKey;
		}
		r = ((HelperFn) _strcmpi)(key, *(void**) (e + 0x104), r, 0x18, cmp);
		if (r != 0) {
			cmp = (int) *(char***) ((char*) &entry + sizeof(entry));
			*(int*) cmp = (int) e;
			return r;
		}
	}

	if (*((char*) &entry + sizeof(entry) * 2) == 0) {
		return 0;
	}

	cur = *(char**) (e + 0x10c);
	if (cur == 0) {
		return 0;
	}

	outVal = *(char***) ((char*) &entry + sizeof(entry));

	do {
		r = ((RecFn) vfs_CompareFilenameNoCase)(key, (const char**) cur, (char**) outVal, 1);
		if (r != 0) {
			return r;
		}
		cur = *(char**) (cur + 0x108);
	} while (cur != 0);
	return 0;
}
