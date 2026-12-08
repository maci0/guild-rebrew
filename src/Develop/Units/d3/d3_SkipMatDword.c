

int vfs_ReadDwordTL(void* stream, void* dst);

/* ADDRESS: GOLDDE 0x00443620 */
void d3_SkipMatDword(void* stream)
{
	int x;

	x = 0;
	vfs_ReadDwordTL(stream, &x);
}
