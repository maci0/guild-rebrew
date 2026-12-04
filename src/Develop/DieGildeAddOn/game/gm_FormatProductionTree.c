#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

extern char g_6aa380[];

int __cdecl sprintf(char*, const char*, ...);

void __cdecl gm_FormatProductionTree(char* node, int depth)
{
	char buf[0x200];
	char* c;

	if (node != 0) {
		memset(buf, ' ', sizeof(buf));
		sprintf(buf + depth * 2, g_6aa380, ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[*(unsigned short*) node]) + 1,
		    *(int*) (node + 0xe));
		for (c = *(char**) (node + 0x14); c != 0; c = *(char**) (c + 0x3f)) {
			gm_FormatProductionTree(c, depth + 1);
		}
	}
}
