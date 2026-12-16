typedef int(__stdcall* IO_REG_READ_FN)(int, int, int, int, int*, int*);

int io_ReadRegistryDword(int key, int value_name)
{
	int size_bytes;

	size_bytes = 4;
	return (*(IO_REG_READ_FN*) 0x662004)(key, value_name, 0, 0, &value_name, &size_bytes) == 0 ? value_name : 0;
}
