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

extern int g_14ab080;
extern __int64 gm_TargetPersonTypeMask;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d2_OpenTargetPicker(Desc*, int, int, void*);
void d2_RunStraftatAccuseDialog(void);

/* ADDRESS: GOLDDETL 0x005a2e70 */
void d2_OpenStraftatAccusePicker(void)
{
	Desc d;

	memset(&d, 0, sizeof(d));
	d.flags = 0x400;
	d.w = (*(int*) &gm_TargetPersonTypeMask);
	d.caps = 6;
	d.h = gm_TargetPersonFilter;
	d2_OpenTargetPicker(&d, g_14ab080, 0, d2_RunStraftatAccuseDialog);
}
