#include "Develop/Units/d3/d3_object.h"
extern const char str_space[];
char* strtok(char* s, const char* delim);
int atoi(const char* s);

/* ADDRESS: GOLD 0x0044e9a0 */
/* ADDRESS: GOLDDE 0x0044e990 */
void d3_ParseMeshRecordByte(int unused, int obj)
{
	char v;
	int idx;
	int base;

	(void) unused;
	v = atoi(strtok(0, str_space));
	idx = *(int*) (obj + 8);
	base = *(int*) (obj + 0x10);
	*(unsigned char*) (base + idx * 224 + 0xc8) = v;
}
