int __cdecl vfs_ReadData(char* buf, int size, int count, char* stream);

/* ADDRESS: GOLD 0x004011d0 */
/* ADDRESS: GOLDTL 0x004011d0 */
/* ADDRESS: GOLDDE 0x004011d0 */
int __cdecl vfs_ReadDword(void* a, void* b)
{
	return vfs_ReadData((char*) b, 4, 1, (char*) a);
}
