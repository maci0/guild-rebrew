#include <string.h>
extern char str_vg_LBAUM01[];
extern char str_vg_TANNE_STAMM[];

int __cdecl d3_CollectTreeSceneObjects(char* name, int* o)
{
	if (strstr(name, str_vg_LBAUM01) != 0) {
		o[o[98]] = (int) name;
		o[o[98] + 48] = 0x17;
		o[98]++;
	}
	else if (strstr(name, str_vg_TANNE_STAMM) != 0) {
		o[o[98]] = (int) name;
		o[o[98] + 48] = 0x18;
		o[98]++;
	}
	return o[98] < 0x30;
}
