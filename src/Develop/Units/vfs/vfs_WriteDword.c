
/* vfs_WriteDword -- vfs_fwrite(&x, 4, 1, a). */

unsigned int vfs_fwrite(void* buf, int size, int count, char* stream);

void vfs_WriteDword(int a, void* x)
{
	vfs_fwrite(&x, 4, 1, (char*) a);
}
