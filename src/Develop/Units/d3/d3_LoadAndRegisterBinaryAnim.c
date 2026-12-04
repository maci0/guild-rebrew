

#include <string.h>

extern char* d3_AnimListTail;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_animation.h"

char* __cdecl d3_LoadAndRegisterBinaryAnim(const char* name, char* a, int b)
{
	char buf[0x100];
	char* o;

	strcpy(buf, name);
	o = d3_LoadBinaryAnimStream(buf, a, b);
	if (o != 0) {
		*(char**) (o + 0x164) = d3_AnimListTail;
		d3_AnimListTail = o;
		*(char**) (o + 0x160) = d3_AnimListSentinel;
		*(char**) (*(char**) (o + 0x164) + 0x160) = o;
	}
	return o;
}
