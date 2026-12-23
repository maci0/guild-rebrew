/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* ADDRESS: GOLDDETL 0x0051fd50 */
/* ADDRESS: GOLDDE 0x00531a00 */
void main_FormatGameVersion(char* out)
{
	char sep[2] = " ";
	char months[12][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	char tok[3][0x10];
	char date[0x100];
	char* p;
	int i;

#if defined(REBREW_GOLDDETL) || defined(REBREW_GOLDDE)
	strcpy(date, "Oct  1 2003");
#elif defined(REBREW_GOLD)
	strcpy(date, "Jan  8 2004");
#else
	strcpy(date, "Jan  9 2004");
#endif
	i = 0;
	p = strtok(date, sep);
	while (p != 0) {
		strcpy(tok[i++], p);
		p = strtok(0, sep);
	}
	for (i = 0; i < 12; i++) {
		if (strcmp(tok[0], months[i]) == 0) {
			break;
		}
	}
	/* The German builds have no language switch here. */
#ifdef REBREW_GOLDDE
	sprintf(out, "Europa 1400 - Gold Edition - 2.06");
#elif defined(REBREW_GOLDDETL)
	sprintf(out, "Die Gilde - Gold Edition - 2.06");
#else
	if (main_GetLanguage() == 1) {
		sprintf(out, "Europa 1400 - Gold Edition - 2.06");
	}
	else {
		sprintf(out, "Die Gilde - Gold Edition - 2.06");
	}
#endif
}
