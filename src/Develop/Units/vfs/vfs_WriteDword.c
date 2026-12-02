
// fcn_00401320 — vfs_fwrite(&x, 4, 1, a).

unsigned int __cdecl vfs_fwrite(void* buf, int size, int count, char* stream);

void __cdecl vfs_WriteDword(int a, void* x)
{
	vfs_fwrite(&x, 4, 1, (char*) a);
}
