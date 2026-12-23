__declspec(dllimport) long __stdcall RegQueryValueExA(int, int, int, int, int*, int*);

int io_ReadRegistryDword(int key, int value_name)
{
	int size_bytes;

	size_bytes = 4;
	return RegQueryValueExA(key, value_name, 0, 0, &value_name, &size_bytes) == 0 ? value_name : 0;
}
