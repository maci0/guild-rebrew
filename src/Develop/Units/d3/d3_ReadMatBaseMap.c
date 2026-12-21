char* vfs_ReadCString(void* a, char* buf);
char* strrchr(char* s, int c);

/* ADDRESS: GOLD 0x0044efd0 */
/* ADDRESS: GOLDTL 0x0044d900 */
/* ADDRESS: GOLDDETL 0x00443640 */
/* ADDRESS: GOLDDE 0x0044f030 */
void d3_ReadMatBaseMap(void* stream, char* ctx)
{
	char buf[0x100];
	char* p;
	char* d;
	char c;

	vfs_ReadCString(stream, buf);
	p = strrchr(buf, '.');
	if (p != 0) {
		*p = 0;
	}
	p = buf;
	d = *(char**) (ctx + 0x10) + *(int*) (ctx + 8) * 0xe0;
	do {
		c = *p++;
		*d++ = c;
	} while (c != 0);
}
