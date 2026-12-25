/* clang-format off */
#define RegCloseKey RegCloseKey_in_header

#if !defined(REBREW_GOLD)
#define RegQueryValueExA RegQueryValueExA_in_header
#endif
#define RegSetValueExA RegSetValueExA_in_header
#include <stdio.h>
#include <string.h>
#include <windows.h>

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include <errno.h>
#include <stdlib.h>
#endif
#undef RegCloseKey

#if !defined(REBREW_GOLD)
#undef RegQueryValueExA
#endif
#undef RegSetValueExA
/* clang-format on */

/* Import-thunk forwarder. */
__declspec(dllimport) long __stdcall RegCloseKey(int);

#if !defined(REBREW_GOLD)
__declspec(dllimport) long __stdcall RegQueryValueExA(int, int, int, int, int*, int*);
__declspec(dllimport) int __stdcall RegSetValueExA(int, int, int, int, int*, int);
#endif

#if defined(REBREW_GOLD)
__declspec(dllimport) int __stdcall RegSetValueExA(int, int, int, int, char*, int);
#endif

/* ADDRESS: GOLDDETL 0x004100b0 */
/* ADDRESS: GOLDDE 0x004103a0 */
int io_OpenRegistryKey(const char* sub, int mode)
{
	HKEY key;
	DWORD disp;
	char path[0x100];
	LONG r;

	sprintf(path, "%s%s", "Software\\Ahead Entertainment\\", sub);
	switch (mode) {
	case 1:
		r = RegOpenKeyExA(HKEY_CURRENT_USER, path, 0, KEY_READ, &key);
		break;
	case 2:
		r = RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, 0, 0, KEY_WRITE, 0, &key, &disp);
		break;
	default:
		r = -1;
		break;
	}
	if (r == 0) {
		return (int) key;
	}
	return -1;
}

/* ADDRESS: GOLD 0x00410430 */
/* ADDRESS: GOLDDE 0x00410430 */
/* ADDRESS: GOLDTL 0x00411340 */
/* ADDRESS: GOLDDETL 0x00410140 */
void io_CloseRegistryKey(int value)
{
	RegCloseKey(value);
}

#if !defined(REBREW_GOLD)
int io_ReadRegistryDword(int key, int value_name)
{
	int size_bytes;

	size_bytes = 4;
	return RegQueryValueExA(key, value_name, 0, 0, &value_name, &size_bytes) == 0 ? value_name : 0;
}

int io_TryReadRegistryDword(int key, int value_name, int* out)
{
	int size_bytes;

	size_bytes = 4;
	if (RegQueryValueExA(key, value_name, 0, 0, &value_name, &size_bytes) == 0) {
		*out = value_name;
		return 1;
	}
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x00410150 */
/* ADDRESS: GOLDDE 0x00410440 */
int io_ReadRegistryString(HKEY key, const char* name, char* out)
{
	DWORD size;
	char buf[0x80];

	size = 0x80;
	if (RegQueryValueExA(key, name, 0, 0, (LPBYTE) buf, &size) == 0) {
		strcpy(out, buf);
		return 1;
	}
	return 0;
}

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
float io_ReadRegistryFloat(int key, int name)
{
	char buf[0x80];

	if (((int (*)(int, int, char*)) io_ReadRegistryString)(key, name, buf) != 0) {
		return atof(buf);
	}
	return 0.0f;
}

int io_TryReadRegistryFloat(void* key, const char* name, float* out)
{
	float f;
	char buf[0x80];

	if (((int (*)(void*, char*, char*)) io_ReadRegistryString)(key, name, buf)) {
		f = atof(buf);
		if (f != 0.0f || errno == 0) {
			*out = f;
			return 1;
		}
	}
	return 0;
}

#endif

#if !defined(REBREW_GOLD)
int io_WriteRegistryDword(int key, int value_name, int data)
{
	return RegSetValueExA(key, value_name, 0, 4, &data, 4);
}

#endif
#if !defined(REBREW_GOLD)
#define RegSetValueExA ((int(__stdcall*)(int, int, int, int, char*, int)) RegSetValueExA)
#endif
/* ADDRESS: GOLD 0x004104b0 */
/* ADDRESS: GOLDTL 0x00411520 */
/* ADDRESS: GOLDDETL 0x004101c0 */
/* ADDRESS: GOLDDE 0x004104b0 */
void io_WriteRegistryString(int key, int name, char* text)
{
	RegSetValueExA(key, name, 0, 1, text, strlen(text) + 1);
}
#if !defined(REBREW_GOLD)
#undef RegSetValueExA
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
void io_WriteRegistryFloat(int key, int name, float value)
{
	char buf[0x80];

	sprintf(buf, "%f", value);
	io_WriteRegistryString(key, name, buf);
}

#endif
