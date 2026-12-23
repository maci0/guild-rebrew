typedef struct {
	char pad00[8];
	int materialIndex;
	char pad0c[4];
	int materialTableBase;
} D3_BIN_MAT_ENV_CTX;

char* vfs_ReadCString(void* stream, char* text);
char* strrchr(const char* s, int c);

/* ADDRESS: GOLD 0x0044f090 */
/* ADDRESS: GOLDTL 0x0044d9c0 */
/* ADDRESS: GOLDDETL 0x00443700 */
/* ADDRESS: GOLDDE 0x0044f0f0 */
void d3_ReadMatEnvMap(void* stream, D3_BIN_MAT_ENV_CTX* c)
{
	char buf[0x100];
	char* dot;
	char* s;
	char* d;
	char ch;

	vfs_ReadCString(stream, buf);
	dot = strrchr(buf, '.');
	if (dot != 0) {
		*dot = 0;
	}
	s = buf;
	d = (char*) (c->materialTableBase + c->materialIndex * 0xe0 + 0x80);
	do {
		ch = *s++;
		*d++ = ch;
	} while (ch != 0);
}
