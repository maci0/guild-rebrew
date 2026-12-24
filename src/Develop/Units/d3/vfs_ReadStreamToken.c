int vfs_ReadData(char* buf, int size, int count, char* stream);

/* ADDRESS: GOLDTL 0x0044d770 */
/* ADDRESS: GOLDDETL 0x004434c0 */
/* ADDRESS: GOLDDE 0x0044eea0 */
int vfs_ReadStreamToken(void* h)
{
	int c;

	if (vfs_ReadData((char*) &h, 1, 1, h) == 0) {
		return 0x2b;
	}
	c = *(signed char*) &h;
	if (c < 0 || c >= 0x3b) {
		c = 0x27;
	}
	return c;
}
