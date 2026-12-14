#include <stdio.h>
#include <string.h>

extern char str_rb[3];

char* m_alloc(int size, const char* tag);

/* ADDRESS: GOLDTL 0x00479f70 */
char* d2_LoadShapeBank(const char* name)
{
	FILE* f;
	int len;
	char* buf;

	f = fopen(name, str_rb);
	if (!f) {
		return 0;
	}
	fseek(f, 0, SEEK_END);
	len = ftell(f);
	fseek(f, 0, SEEK_SET);
	buf = m_alloc(len, "d2:shp:GrabShape:Bank");
	memset(buf, 0, len);
	fread(buf, len, 1, f);
	fclose(f);
	return buf;
}
