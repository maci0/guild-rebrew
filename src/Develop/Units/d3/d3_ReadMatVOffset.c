int vfs_ReadDword(int, int);

/* ADDRESS: GOLD 0x0044f360 */
/* ADDRESS: GOLDTL 0x0044dc90 */
/* ADDRESS: GOLDDETL 0x004439d0 */
/* ADDRESS: GOLDDE 0x0044f3c0 */
int d3_ReadMatVOffset(int stream, int* material_context)
{
	return vfs_ReadDword(stream, material_context[2] * 224 + material_context[4] + 0xd8);
}
