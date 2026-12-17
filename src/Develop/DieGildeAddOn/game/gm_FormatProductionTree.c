/* clang-format off */
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

extern char str_s_li[];

int sprintf(char*, const char*, ...);

void gm_FormatProductionTree(char* node, int depth)
{
	char buf[0x200];
	char* c;

	if (node != 0) {
		memset(buf, ' ', sizeof(buf));
		sprintf(
			buf + depth * 2,
			str_s_li,
			((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) node]) + 1,
			*(int*) (node + 0xe)
		);
		for (c = *(char**) (node + 0x14); c != 0; c = *(char**) (c + 0x3f)) {
			gm_FormatProductionTree(c, depth + 1);
		}
	}
}
