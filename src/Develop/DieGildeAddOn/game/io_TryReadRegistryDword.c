

typedef int (__stdcall* IO_REG_READ2_FN)(int, int, int, int, int*, int*);

int io_TryReadRegistryDword(int a1, int value, int* out)
{
	int local;

	local = 4;
	if ((*(IO_REG_READ2_FN*) 0x662004)(a1, value, 0, 0, &value, &local) == 0) {
		*out = value;
		return 1;
	}
	return 0;
}
