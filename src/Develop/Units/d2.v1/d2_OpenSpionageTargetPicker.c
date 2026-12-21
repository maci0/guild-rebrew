/* clang-format off */
#include <string.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

typedef struct {
	int x0;
	int x4;
	__int64 mask;
	int x10;
	char pad14[0x3c];
} Query;
/* SIZE 0x50 */

void io_FormatTextBuffer(void*, int, ...);
void d2_OpenTargetPicker(Query*, char*, int, void*);

/* ADDRESS: GOLDDETL 0x005854b0 */
/* ADDRESS: GOLD 0x00597460 */
/* ADDRESS: GOLDDE 0x00597380 */
void d2_OpenSpionageTargetPicker(void)
{
	Query q;
	char buf[0x80];

	memset(&q, 0, sizeof(q));
	q.x4 = 0x400;
	q.x10 = 6;
	q.mask = gm_TargetPersonTypeMask;
	io_FormatTextBuffer(buf, 0x16f9);
	d2_OpenTargetPicker(&q, buf, 0, (void*) d2_RunSpionageDialog);
	d3_EndCameraAndUiMode();
}
