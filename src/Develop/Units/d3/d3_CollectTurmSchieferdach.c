#include <string.h>
char d3_CollectTurmSchieferdach(char* obj, char* list)
{
	if (strstr(obj, (void*) "gb_TURM_SCHIEFERDACH") != 0) {
		((char**) list)[*(int*) (list + 0x400)] = obj;
		((int*) list)[*(int*) (list + 0x400) + 0x80] = 0x16;
		*(int*) (list + 0x400) = *(int*) (list + 0x400) + 1;
	}
	return *(int*) (list + 0x400) < 0x80;
}
