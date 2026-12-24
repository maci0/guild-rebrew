/* clang-format off */
#include <string.h>
/* clang-format on */

/* SIZE 0x50 */
typedef struct {
	int size;
	int flags;
	int w;
	int h;
	int caps;
	int rest[15];
} Desc;

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int d2_ShowTabbedSelectionDialog();

/* ADDRESS: GOLDDETL 0x005ac800 */
/* ADDRESS: GOLDDE 0x005bea00 */
void d2_OpenEntityPicker(int unused, int title)
{
	Desc d;

	memset(&d, 0, sizeof(d));
	d.flags = 0x204;
	d.w = (*(int*) &gm_TargetPersonTypeMask);
	d.caps = 6;
	d.h = ((int*) &gm_TargetPersonTypeMask)[1];
	d2_ShowTabbedSelectionDialog(&d, title, 0, 0);
}
