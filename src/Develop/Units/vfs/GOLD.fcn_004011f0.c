
// fcn_004011f0 — vfs_fwrite(&x, 1, 1, a).

unsigned int __cdecl vfs_fwrite(void* buf, int size, int count, char* stream);

void __cdecl fcn_004011f0(void* a, int x)
{
	vfs_fwrite(&x, 1, 1, (char*) a);
}
