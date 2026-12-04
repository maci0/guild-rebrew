

int vfs_fwrite(int*, int, int, int);

void vfs_WriteInt32(int a, int b)
{
	vfs_fwrite(&b, 4, 1, a);
}
