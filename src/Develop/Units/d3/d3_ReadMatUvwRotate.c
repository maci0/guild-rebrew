int vfs_ReadDword(int, void*);

/* ADDRESS: GOLD 0x0044f390 */
/* ADDRESS: GOLDTL 0x0044dcc0 */
/* ADDRESS: GOLDDETL 0x00443a00 */
/* ADDRESS: GOLDDE 0x0044f3f0 */
int d3_ReadMatUvwRotate(int stream, int* material_context)
{
	return vfs_ReadDword(stream, ((char*) material_context[4] + material_context[2] * 0xe0 + 0xdc));
}
