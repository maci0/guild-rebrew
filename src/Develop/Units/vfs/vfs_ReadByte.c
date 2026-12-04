int vfs_ReadData(char* buf, int size, int count, char* stream);

/* ADDRESS: GOLDTL 0x00401180 */
/* ADDRESS: GOLDDE 0x00401180 */
int vfs_ReadByte(void* a, void* b)
{
	return vfs_ReadData(b, 1, 1, a);
}
