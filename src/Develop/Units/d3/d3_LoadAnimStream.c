extern char d3_AnimListSentinel[];


#include <stdio.h>
#include <string.h>

extern char d3_AnimationBaseDir[];
extern char str_d3_LoadAnimStream_already_in_stock[];
extern char* d3_AnimListTail;
#include "Develop/DieGildeAddOn/game/game_data.h"

#include "Develop/Units/d3/d3_animation.h"

/* ADDRESS: GOLD 0x0044e4a0 */
/* ADDRESS: GOLDTL 0x0044c620 */
/* ADDRESS: GOLDDE 0x00442ac0 */
char* d3_LoadAnimStream(char* name, char* a, int b)
{
	char buf[0x100];
	char* o;

	strcpy(buf, d3_AnimationBaseDir);
	strcat(buf, name);
	o = d3_FindAnimByName(a);
	if (o != 0) {
		sprintf(buf, str_d3_LoadAnimStream_already_in_stock, name);
		return o;
	}
	o = d3_LoadBinaryAnimStream(buf, a, b);
	if (o != 0) {
		*(char**) (o + 0x164) = *&d3_AnimListTail;
		*&d3_AnimListTail = o;
		*(char**) (o + 0x160) = (char*) &d3_AnimListSentinel;
		*(char**) (*(char**) (o + 0x164) + 0x160) = o;
	}
	return o;
}
