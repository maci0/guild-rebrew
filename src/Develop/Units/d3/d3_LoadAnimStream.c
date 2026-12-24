extern char g_1052a40[];

/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

extern char d3_AnimationBaseDir[];
extern char* g_1052ba4;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d3/d3_animation.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0044e4a0 */
/* ADDRESS: GOLDDE 0x0044e4a0 */
char* d3_LoadAnimStream(char* name, char* a, int b)
{
	char buf[0x100];
	char* o;

	strcpy(buf, d3_AnimationBaseDir);
	strcat(buf, name);
	o = d3_FindAnimByName(a);
	if (o != 0) {
		sprintf(buf, "d3_LoadAnimStream(): animation already in stock: %s", name);
		return o;
	}
	o = d3_LoadBinaryAnimStream(buf, a, b);
	if (o != 0) {
		*(char**) (o + 0x164) = *&g_1052ba4;
		*&g_1052ba4 = o;
		*(char**) (o + 0x160) = (char*) &g_1052a40;
		*(char**) (*(char**) (o + 0x164) + 0x160) = o;
	}
	return o;
}

#else
/* ADDRESS: GOLDTL 0x0044c620 */
/* ADDRESS: GOLDDETL 0x00442ac0 */
char* d3_LoadAnimStream(char* name, char* a, int b)
{
	char buf[0x100];
	char* o;

	strcpy(buf, d3_AnimationBaseDir);
	strcat(buf, name);
	o = d3_FindAnimByName(a);
	if (o != 0) {
		sprintf(buf, "d3_LoadAnimStream(): animation already in stock: %s", name);
		return o;
	}
	o = d3_LoadBinaryAnimStream(buf, a, b);
	if (o != 0) {
		*(char**) (o + 0x164) = *&g_1052ba4;
		*&g_1052ba4 = o;
		*(char**) (o + 0x160) = (char*) &g_1052a40;
		*(char**) (*(char**) (o + 0x164) + 0x160) = o;
	}
	return o;
}

#endif
