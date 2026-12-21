/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

int sprintf(char*, char*, ...);
/* clang-format off */
#include "Develop/Units/d3/d3_animation.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00403a90 */
/* ADDRESS: GOLDDE 0x00403d60 */
void ch_ReleaseMorphAnimation(char* p)
{
	char buf[0x60];
	char* x;

	if (*(int*) (p + 0x7c) != 0) {
		sprintf(buf, ch_MorphAnimFmt, p);
		d3_RemoveObjectAnimation(*(char**) (*(char**) (p + 0x34) + 0x1ec) + 0xf4, buf);
		x = d3_FindAnimByName(buf);
		d3_ReleaseAnim(x, 1);
		*(int*) (p + 0x7c) = 0;
	}
}
