
// vfs_SkipInt — vfs_ReadDword(arg, &x) with x=0.

int vfs_ReadDword(void* stream, void* dst);

void vfs_SkipInt(void* a)
{
	int x;
	x = 0;
	vfs_ReadDword(a, &x);
}
