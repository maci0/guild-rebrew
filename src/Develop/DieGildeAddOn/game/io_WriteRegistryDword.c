__declspec(dllimport) int __stdcall RegSetValueExA(int, int, int, int, int*, int);

int io_WriteRegistryDword(int key, int value_name, int data)
{
	return RegSetValueExA(key, value_name, 0, 4, &data, 4);
}
