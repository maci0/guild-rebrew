int vfs_ReadDwordTL(void* a, void* b);

/* ADDRESS: GOLDTL 0x0044e090 */
/* ADDRESS: GOLDDE 0x00443da0 */
void d3_SkipBinObjectInt(void* stream, void* unused)
{
	vfs_ReadDwordTL(stream, &stream);
}
