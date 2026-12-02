int __cdecl vfs_ReadDword(void* a, void* b);

/* ADDRESS: GOLD 0x0044f620 */
void __cdecl d3_ReadBgiHeaderValue(void* a, char* b)
{
	vfs_ReadDword(a, b + 4);
}
