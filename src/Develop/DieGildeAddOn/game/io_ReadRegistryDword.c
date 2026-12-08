

typedef int (__stdcall* IO_REG_READ_FN)(int, int, int, int, int*, int*);

int io_ReadRegistryDword(int a1, int a2)
{
	int local;

	local = 4;
	return (*(IO_REG_READ_FN*) 0x662004)(a1, a2, 0, 0, &a2, &local) == 0 ? a2 : 0;
}
