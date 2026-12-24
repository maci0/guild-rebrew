char* vfs_ReadCString(void* stream, char* text);

/* ADDRESS: GOLDDETL 0x00443d80 */
/* ADDRESS: GOLDDE 0x0044f770 */
void vfs_SkipCString(void* inputStream)
{
	char buf[0x100];

	vfs_ReadCString(inputStream, buf);
}
