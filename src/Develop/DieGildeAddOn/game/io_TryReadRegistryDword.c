__declspec(dllimport) long __stdcall RegQueryValueExA(int, int, int, int, int*, int*);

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
