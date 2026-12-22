#include "Develop/client_types.h"
extern s_7e46c0 d2_StatusTextObjectCache[32];
#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_object_view_gold.h"
typedef D3_OBJECT_VIEW_GOLD STATUS_TEXT_VIEW;
#define STATUS_TEXT_PICK_MASK pick_mask
#else
#include "Develop/Units/d3/d3_object_view_tl.h"
typedef D3_OBJECT_VIEW_TL STATUS_TEXT_VIEW;
#define STATUS_TEXT_PICK_MASK pick_mask.s32
#endif

#if defined(REBREW_GOLDDETL)
#define STATUS_TEXT_TABLE_VA ((int) d2_StatusTextObjectCache)
#elif defined(REBREW_GOLD)
#define STATUS_TEXT_TABLE_VA ((int) d2_StatusTextObjectCache)
#else
#define STATUS_TEXT_TABLE_VA ((int) d2_StatusTextObjectCache)
#endif

/* ADDRESS: GOLDTL 0x005338a0 */
/* ADDRESS: GOLDDETL 0x0051c190 */
/* ADDRESS: GOLDDE 0x0052e190 */
void d2_ClearStatusTextSlots(void)
{
	int a;

	for (a = STATUS_TEXT_TABLE_VA; a < STATUS_TEXT_TABLE_VA + 0x1900; a += 0xc8) {
		if (*(int*) a != 0) {
			(*(STATUS_TEXT_VIEW**) a)->STATUS_TEXT_PICK_MASK = 0;
		}
		*(int*) a = 0;
	}
}
