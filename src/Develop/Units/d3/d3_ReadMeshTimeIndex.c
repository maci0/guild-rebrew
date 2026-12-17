int vfs_ReadDwordTL(void* a, void* b);

/* ADDRESS: GOLDTL 0x0044df50 */
/* ADDRESS: GOLDDETL 0x00443c60 */
void d3_ReadMeshTimeIndex(void* stream, char* out)
{
	vfs_ReadDwordTL(stream, out + 4);
}
