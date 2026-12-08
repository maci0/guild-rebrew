

int vfs_fwrite(int*, int, int, int);

/* ADDRESS: GOLD 0x004011f0 */
/* ADDRESS: GOLDDE 0x004011f0 */
void vfs_WriteByte(int a, int b)
{
	vfs_fwrite(&b, 1, 1, a);
}
