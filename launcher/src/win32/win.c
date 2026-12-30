#include "win.h"

#include <string.h>

char* to_utf8(char* out, int size, const char* in, unsigned int page)
{
	WCHAR wide[1024];

	out[0] = 0;
	if (!MultiByteToWideChar(page, 0, in, -1, wide, 1024) ||
		!WideCharToMultiByte(CP_UTF8, 0, wide, -1, out, size, 0, 0)) {
		out[0] = 0;
	}
	return out;
}

char* from_utf8(char* out, int size, const char* in, unsigned int page)
{
	WCHAR wide[1024];

	out[0] = 0;
	if (!MultiByteToWideChar(CP_UTF8, 0, in, -1, wide, 1024) ||
		!WideCharToMultiByte(page, 0, wide, -1, out, size, 0, 0)) {
		out[0] = 0;
	}
	return out;
}

int path_join(char* out, const char* folder, const char* name)
{
	size_t n = strlen(folder);

	if (n + strlen(name) + 2 > MAX_PATH) {
		out[0] = 0;
		return 0;
	}
	strcpy(out, folder);
	if (n && out[n - 1] != '\\') {
		strcat(out, "\\");
	}
	strcat(out, name);
	return 1;
}

int is_folder(const char* path)
{
	DWORD a = GetFileAttributesA(path);

	return a != 0xffffffff && (a & FILE_ATTRIBUTE_DIRECTORY);
}

int is_file(const char* path)
{
	DWORD a = GetFileAttributesA(path);

	return a != 0xffffffff && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
