/* clang-format off */
#include <string.h>

#include "Develop/Units/d3/client_lighting.h"

#include "Develop/Units/d3/object_kinds.h"
/* clang-format on */
/* ADDRESS: GOLDDETL 0x0043b100 */
/* ADDRESS: GOLDDE 0x00447260 */
char d3_SetSubObjectVisibleCallback(char* o, char on)
{
	char buf[0x40];

	if (on != 0) {
		if (*(int*) (o + 0x218) == d3_OBJECT_HIDDEN) {
			if (o[0] == '!') {
				strcpy(buf, o + 1);
				strcpy(o, buf);
			}
			if (*(int*) (o + 0x21c) == 5) {
				UpdateSceneLighting(0);
			}
			*(int*) (o + 0x218) = *(int*) (o + 0x21c);
		}
	}
	else if (*(int*) (o + 0x218) != d3_OBJECT_HIDDEN) {
		*(int*) (o + 0x21c) = *(int*) (o + 0x218);
		*(int*) (o + 0x218) = d3_OBJECT_HIDDEN;
	}
	return 1;
}
