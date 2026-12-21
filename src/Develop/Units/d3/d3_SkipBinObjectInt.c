int vfs_ReadDwordTL(void* a, void* b);

/* ADDRESS: GOLD 0x0044f760 */
/* ADDRESS: GOLDTL 0x0044e090 */
/* ADDRESS: GOLDDETL 0x00443da0 */
/* ADDRESS: GOLDDE 0x0044f790 */
void d3_SkipBinObjectInt(void* stream, void* unused)
{
	vfs_ReadDwordTL(stream, &stream);
}
