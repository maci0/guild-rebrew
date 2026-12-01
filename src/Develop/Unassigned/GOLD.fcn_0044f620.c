int __cdecl vfs_ReadDword(void* a, void* b);

/* ADDRESS: GOLD 0x0044f620 */
void __cdecl fcn_0044f620(void* a, char* b)
{
	vfs_ReadDword(a, b + 4);
}
