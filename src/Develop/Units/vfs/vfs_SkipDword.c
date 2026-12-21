int vfs_ReadData(char* buf, int size, int count, char* stream);

/* ADDRESS: GOLDDETL 0x00443de0 */
/* ADDRESS: GOLDDE 0x0044f7d0 */
int vfs_SkipDword(void* stream)
{
	return vfs_ReadData((char*) &stream, 4, 1, stream);
}
