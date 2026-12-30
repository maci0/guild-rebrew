/* clang-format off */
#include <stdio.h>
#include <string.h>
#include <windows.h>

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#include <errno.h>
#include <stdlib.h>
#endif
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004100b0 */
/* ADDRESS: GOLDDE 0x004103a0 */
int cfg_OpenConfig(const char* subkey, int mode)
{
	HKEY key;
	DWORD disposition;
	char path[0x100];
	LONG result;

	sprintf(path, "%s%s", "Software\\Ahead Entertainment\\", subkey);
	switch (mode) {
	case 1:
		result = RegOpenKeyExA(HKEY_CURRENT_USER, path, 0, KEY_READ, &key);
		break;
	case 2:
		result = RegCreateKeyExA(HKEY_CURRENT_USER, path, 0, 0, 0, KEY_WRITE, 0, &key, &disposition);
		break;
	default:
		result = -1;
		break;
	}
	if (result == 0) {
		return (int) key;
	}
	return -1;
}

/* ADDRESS: GOLD 0x00410430 */
/* ADDRESS: GOLDDE 0x00410430 */
/* ADDRESS: GOLDTL 0x00411340 */
/* ADDRESS: GOLDDETL 0x00410140 */
void cfg_CloseConfig(int value)
{
	RegCloseKey((HKEY) value);
}

int cfg_GetInt(int key, int value_name)
{
	DWORD size_bytes;

	size_bytes = 4;
	return RegQueryValueExA((HKEY) key, (LPCSTR) value_name, 0, 0, (LPBYTE) &value_name, &size_bytes) == 0 ? value_name
																										   : 0;
}

int cfg_GetIntSafe(int key, int value_name, int* out)
{
	DWORD size_bytes;

	size_bytes = 4;
	if (RegQueryValueExA((HKEY) key, (LPCSTR) value_name, 0, 0, (LPBYTE) &value_name, &size_bytes) == 0) {
		*out = value_name;
		return 1;
	}
	return 0;
}
/* ADDRESS: GOLDDETL 0x00410150 */
/* ADDRESS: GOLDDE 0x00410440 */
int cfg_GetString(HKEY key, const char* name, char* out)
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

float io_ReadRegistryFloat(int key, int name)
{
	char buf[0x80];

	if (cfg_GetString((HKEY) key, (const char*) name, buf) != 0) {
		return atof(buf);
	}
	return 0.0f;
}

int cfg_GetFloatSafe(void* key, const char* name, float* out)
{
	float f;
	char buf[0x80];

	if (cfg_GetString(key, name, buf)) {
		f = atof(buf);
		if (f != 0.0f || errno == 0) {
			*out = f;
			return 1;
		}
	}
	return 0;
}

int cfg_SetInt(int key, int value_name, int data)
{
	return RegSetValueExA((HKEY) key, (LPCSTR) value_name, 0, REG_DWORD, (const BYTE*) &data, sizeof(data));
}
/* ADDRESS: GOLD 0x004104b0 */
/* ADDRESS: GOLDTL 0x00411520 */
/* ADDRESS: GOLDDETL 0x004101c0 */
/* ADDRESS: GOLDDE 0x004104b0 */
void cfg_SetString(int key, int name, char* text)
{
	RegSetValueExA((HKEY) key, (LPCSTR) name, 0, REG_SZ, (const BYTE*) text, strlen(text) + 1);
}

#if !defined(REBREW_GOLD)
void cfg_SetFloat(int key, int name, float value)
{
	char buf[0x80];

	sprintf(buf, "%f", value);
	cfg_SetString(key, name, buf);
}

#endif
